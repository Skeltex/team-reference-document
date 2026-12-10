// Целочисленная геометрия, C++17.
// Исходные точки должны иметь координаты по модулю не больше 10^9.

#define x first
#define y second

struct vec2d {
    li x, y;

    vec2d(li x = 0, li y = 0) : x(x), y(y) {}
};
struct line {
    li A, B, C;

    line(li A = 0, li B = 0, li C = 0) : A(A), B(B), C(C) {}
    // Точки a и b должны быть различны.
    line(const vec2d& a, const vec2d& b) {
        A = b.y - a.y;
        B = a.x - b.x;
        C = -A * a.x - B * a.y;
    }
};
li eval(const line& l, const vec2d& v) {
    return l.A * v.x + l.B * v.y + l.C;
}
bool isOnLine(const line& l, const vec2d& v) {
    return eval(l, v) == 0;
}
vec2d operator+(const vec2d& a, const vec2d& b) {
    return vec2d(a.x + b.x, a.y + b.y);
}
vec2d operator-(const vec2d& a, const vec2d& b) {
    return vec2d(a.x - b.x, a.y - b.y);
}
li operator*(const vec2d& a, const vec2d& b) {
    // Скалярное произведение.
    return a.x * b.x + a.y * b.y;
}
li operator%(const vec2d& a, const vec2d& b) {
    // Псевдоскалярное (косое) произведение.
    return a.x * b.y - a.y * b.x;
}
