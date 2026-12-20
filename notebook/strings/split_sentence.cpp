/**
 * Read a full line and split it into words
 *
 * Use:   input with spaces: read_line() with getline, split_sentence(s)
 *        splits on single spaces.
 * Note:  after cin >> x, call cin.ignore() before getline to skip the '\n'.
 *        Consecutive spaces produce empty words.
 * Time:  O(|s|)
 * Seen:  -
 */
#include <bits/stdc++.h>
using namespace std;

string read_line(){
	string s;
	getline(cin, s);
	return s;
}

vector<string> split_sentence(string s){
	stringstream ss(s);
	string word;
	vector<string> v;
	while(getline(ss, word, ' ')) v.push_back(word);
	return v;
}
