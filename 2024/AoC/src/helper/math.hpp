#pragma once
#include <cstdint>

struct Vector {
    int64_t x;
    int64_t y;

    Vector invert() const;

    Vector operator+(Vector a) const;
    Vector operator-(Vector a) const;
    Vector operator*(int64_t scalar) const;
    Vector operator/(int64_t scalar) const;

    bool operator==(const Vector& a) const;
};

template<>
struct std::hash<Vector> {
    auto operator()(const Vector &v) const -> size_t {
        return hash<string>()(std::to_string(v.x) + ":" + std::to_string(v.y));
    }
};

inline Vector Vector::invert() const {
    return Vector(-x, -y);
}

inline Vector Vector::operator+(Vector a) const {
    return Vector(x+a.x, y+a.y);
}

inline Vector Vector::operator-(Vector a) const {
    return Vector(x-a.x, y-a.y);
}

inline Vector Vector::operator*(int64_t scalar) const {
    return Vector(x*scalar, y*scalar);
}

inline Vector Vector::operator/(int64_t scalar) const {
    return Vector(x/scalar, y/scalar);
}

inline bool Vector::operator==(const Vector& a) const {
    return x==a.x && y == a.y;
}
