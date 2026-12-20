/**
 * 2D point with vector operations
 *
 * Use:   base for geometry problems: +, -, scalar * and /, dot product,
 *        squared norm, length, projection of b on a, angle between vectors.
 * Note:  `tipo` is int; switch to long long or long double as needed.
 *        proj/angle divide by abs(a): undefined for the zero vector.
 * Time:  O(1) per operation
 * Seen:  -
 */
#include <bits/stdc++.h>
using namespace std;

typedef int tipo;

struct Ponto {
    tipo x, y;
    Ponto() {}
    Ponto(tipo x, tipo y): x(x), y(y) {}
    Ponto& operator+=(const Ponto &other){
        x += other.x;
        y += other.y;
        return *this;
    }
    Ponto& operator-=(const Ponto &other){
        x -= other.x;
        y -= other.y;
        return *this;
    }
    Ponto& operator*=(tipo val){
        x *= val;
        y *= val;
        return *this;
    }
    Ponto& operator/=(tipo val){
        x /= val;
        y /= val;
        return *this;
    }
    Ponto operator+(const Ponto &other) const {
        return Ponto(*this) += other;
    }
    Ponto operator-(const Ponto &other) const {
        return Ponto(*this) -= other;
    }
    Ponto operator*(tipo val) const {
        return Ponto(*this) *= val;
    }
    Ponto operator/(tipo val) const {
        return Ponto(*this) /= val;
    }
};

tipo dot(Ponto a, Ponto b){
    return a.x * b.x + a.y * b.y;
}

tipo norm(Ponto a){
    return dot(a, a);
}

double abs(Ponto a){
    return sqrt(norm(a));
}

double proj(Ponto a, Ponto b){
    return dot(a, b) / abs(a);
}

double angle(Ponto a, Ponto b){
    return acos(dot(a,b) / abs(a) / abs(b));
}
