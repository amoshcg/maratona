#!/usr/bin/env python3
"""
Create a documented problem folder from a Codeforces problem page.

  python tools/cf.py <problem-url> <contest-folder> [--html saved_page.html] [--force]

Example:
  python tools/cf.py https://codeforces.com/gym/106730/problem/I contests/bapc/2026-prelims

creates contests/bapc/2026-prelims/i-irritating-interruption-i/ with
  README.md      statement + samples + sections for solution / mistakes / cleanup
  solution.cpp   your contest submission (starts as a copy of tools/template.cpp)
  clean.cpp      the cleaned-up version
  samples/1.in, 1.ans, ...

Existing files are never overwritten unless you pass --force.
If Codeforces blocks the download (Cloudflare, or a gym that needs login),
save the page from your browser (Ctrl+S, "HTML only") and pass it with --html.

Run the samples with:  tools/test.sh <folder>/solution.cpp

Needs: pip install requests beautifulsoup4
"""
import argparse
import re
import sys
from pathlib import Path

import requests
from bs4 import BeautifulSoup, NavigableString, Tag

TOOLS = Path(__file__).resolve().parent

URL_PATTERNS = [
    (r"codeforces\.com/(contest|gym)/(\d+)/problem/(\w+)", lambda m: (m[1], m[2], m[3])),
    (r"codeforces\.com/problemset/problem/(\d+)/(\w+)", lambda m: ("contest", m[1], m[2])),
]


# ---------------------------------------------------------------- fetching

def parse_url(url):
    for pattern, extract in URL_PATTERNS:
        m = re.search(pattern, url)
        if m:
            return extract(m)
    sys.exit(f"Not a Codeforces problem URL: {url}")


def fetch_html(url):
    headers = {"User-Agent": "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 "
                             "(KHTML, like Gecko) Chrome/120 Safari/537.36"}
    try:
        r = requests.get(url, headers=headers, timeout=20)
    except requests.RequestException as e:
        sys.exit(f"Could not download the page ({e}).\n"
                 "Save it from your browser and rerun with --html page.html")
    if r.status_code != 200 or "problem-statement" not in r.text:
        sys.exit(f"Codeforces did not return the statement (HTTP {r.status_code}, "
                 "probably Cloudflare or a login-only gym).\n"
                 "Save the page from your browser and rerun with --html page.html")
    return r.text


# ---------------------------------------------------------------- HTML -> Markdown

def fix_math(text):
    # Codeforces writes inline math as $$$x$$$ and display math as $$$$$$x$$$$$$
    text = re.sub(r"\${6}(.+?)\${6}", r"$$\1$$", text, flags=re.S)
    return re.sub(r"\${3}(.+?)\${3}", r"$\1$", text, flags=re.S)


def inline(node):
    if isinstance(node, NavigableString):
        return re.sub(r"\s+", " ", str(node))
    if not isinstance(node, Tag):
        return ""
    inner = "".join(inline(c) for c in node.children)
    classes = node.get("class", [])
    if node.name in ("b", "strong") or "tex-font-style-bf" in classes:
        return f"**{inner.strip()}**" if inner.strip() else inner
    if node.name in ("i", "em") or "tex-font-style-it" in classes:
        return f"*{inner.strip()}*" if inner.strip() else inner
    if node.name in ("tt", "code") or "tex-font-style-tt" in classes:
        return f"`{inner.strip()}`"
    if node.name == "br":
        return "  \n"
    if node.name == "img":
        return f"![]({node.get('src', '')})"
    if node.name == "a":
        return f"[{inner.strip()}]({node.get('href', '')})"
    return inner


def blocks(node):
    """Convert a container of block elements to a list of Markdown paragraphs."""
    out = []
    for child in node.children:
        if isinstance(child, NavigableString):
            if child.strip():
                out.append(inline(child).strip())
            continue
        if not isinstance(child, Tag):
            continue
        if child.name in ("ul", "ol"):
            lines = []
            for i, li in enumerate(child.find_all("li", recursive=False), 1):
                bullet = f"{i}." if child.name == "ol" else "*"
                sub = blocks(li)
                first, rest = (sub[0] if sub else ""), sub[1:]
                lines.append(f"{bullet} {first}")
                lines += ["   " + line for r in rest for line in r.split("\n")]
            out.append("\n".join(lines))
        elif child.name == "pre":
            out.append(f"```\n{child.get_text().strip()}\n```")
        elif child.name == "center" or child.name == "div":
            out += blocks(child)
        elif child.name == "table":
            out.append(table(child))
        else:
            text = inline(child).strip()
            if text:
                out.append(text)
    return [fix_math(b) for b in out]


def table(node):
    rows = [[inline(c).strip() for c in tr.find_all(["td", "th"])] for tr in node.find_all("tr")]
    if not rows:
        return ""
    lines = ["| " + " | ".join(rows[0]) + " |", "|" + "---|" * len(rows[0])]
    lines += ["| " + " | ".join(r) + " |" for r in rows[1:]]
    return "\n".join(lines)


def section(statement, cls):
    div = statement.find("div", class_=cls)
    if not div:
        return ""
    title = div.find("div", class_="section-title")
    if title:
        title.decompose()
    return "\n\n".join(blocks(div))


def pre_text(pre):
    lines = pre.find_all("div", class_="test-example-line")
    if lines:
        return "\n".join(l.get_text() for l in lines).strip("\n") + "\n"
    for br in pre.find_all("br"):
        br.replace_with("\n")
    return pre.get_text().strip("\n") + "\n"


def parse_problem(html):
    soup = BeautifulSoup(html, "html.parser")
    st = soup.find("div", class_="problem-statement")
    if not st:
        sys.exit("No problem statement found in the page.")
    header = st.find("div", class_="header")

    def prop(cls):
        div = header.find("div", class_=cls)
        if not div:
            return ""
        t = div.find("div", class_="property-title")
        if t:
            t.decompose()
        return div.get_text(" ", strip=True)

    title = header.find("div", class_="title").get_text(strip=True)
    time_limit, memory_limit = prop("time-limit"), prop("memory-limit")

    # The legend is the first div after the header that has no class.
    legend = next((d for d in st.find_all("div", recursive=False)
                   if d is not header and not d.get("class")), None)

    samples = []
    for test in st.find_all("div", class_="sample-test"):
        ins = [pre_text(d.find("pre")) for d in test.find_all("div", class_="input")]
        outs = [pre_text(d.find("pre")) for d in test.find_all("div", class_="output")]
        samples += list(zip(ins, outs))

    return {
        "title": title,
        "time_limit": time_limit,
        "memory_limit": memory_limit,
        "legend": "\n\n".join(blocks(legend)) if legend else "",
        "input": section(st, "input-specification"),
        "output": section(st, "output-specification"),
        "note": section(st, "note"),
        "samples": samples,
    }


# ---------------------------------------------------------------- files

def slug(title):
    letter, _, name = title.partition(". ")
    name = re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")
    letter = letter.lower()
    return f"{letter}-{name}" if name else letter


def readme(p, url):
    parts = [
        f"# {p['title']}",
        f"**Link:** {url}  \n**Time limit:** {p['time_limit']}  \n**Memory limit:** {p['memory_limit']}",
        "## Statement", p["legend"],
        "### Input", p["input"],
        "### Output", p["output"],
    ]
    for i, (a, b) in enumerate(p["samples"], 1):
        parts += [f"### Sample {i}", f"Input\n```\n{a}```", f"Output\n```\n{b}```"]
    if p["note"]:
        parts += ["### Note", p["note"]]
    parts += [
        "---",
        "## Solution\n\n<!-- Key idea, why it works, complexity. -->",
        "## Mistakes\n\n<!-- What went wrong during the contest: WA/TLE causes, failing tests, lessons. -->",
        "## What to clean\n\n<!-- Differences between solution.cpp and clean.cpp. -->",
    ]
    return "\n\n".join(x for x in parts if x) + "\n"


def write(path, content, force):
    if path.exists() and not force:
        print(f"  kept     {path}")
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content)
    print(f"  wrote    {path}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("url")
    ap.add_argument("contest_folder", help="e.g. contests/bapc/2026-prelims")
    ap.add_argument("--html", help="use a saved copy of the page instead of downloading it")
    ap.add_argument("--force", action="store_true", help="overwrite existing files")
    args = ap.parse_args()

    parse_url(args.url)  # validate early
    html = Path(args.html).read_text(encoding="utf-8") if args.html else fetch_html(args.url)
    p = parse_problem(html)
    folder = Path(args.contest_folder) / slug(p["title"])
    print(folder)

    template = (TOOLS / "template.cpp").read_text()
    write(folder / "README.md", readme(p, args.url), args.force)
    write(folder / "solution.cpp", template, args.force)
    write(folder / "clean.cpp", "", args.force)
    for i, (a, b) in enumerate(p["samples"], 1):
        write(folder / "samples" / f"{i}.in", a, args.force)
        write(folder / "samples" / f"{i}.ans", b, args.force)


if __name__ == "__main__":
    main()
