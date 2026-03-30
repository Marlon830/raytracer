/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Vector3D.cpp
*/

#include "Vector3D.hpp"
#include "Point3D.hpp"
#include <cmath>

Math::Vector3D Math::Vector3D::operator+(const Math::Vector3D &v) const
{
    return Math::Vector3D(this->x + v.x, this->y + v.y, this->z + v.z);
}

Math::Vector3D Math::Vector3D::operator+=(const Math::Vector3D &v)
{
    this->x += v.x;
    this->y += v.y;
    this->z += v.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator-(const Math::Vector3D &v) const
{
    return Math::Vector3D(this->x - v.x, this->y - v.y, this->z - v.z);
}

Math::Vector3D Math::Vector3D::operator-=(const Math::Vector3D &v)
{
    this->x -= v.x;
    this->y -= v.y;
    this->z -= v.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator*(const Math::Vector3D &v) const
{
    return Math::Vector3D(this->x * v.x, this->y * v.y, this->z * v.z);
}

Math::Vector3D Math::Vector3D::operator*=(const Math::Vector3D &v)
{
    this->x *= v.x;
    this->y *= v.y;
    this->z *= v.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator/(const Math::Vector3D &v) const
{
    return Math::Vector3D(this->x / v.x, this->y / v.y, this->z / v.z);
}

Math::Vector3D Math::Vector3D::operator/=(const Math::Vector3D &v)
{
    this->x /= v.x;
    this->y /= v.y;
    this->z /= v.z;
    return *this;
}

Math::Vector3D Math::Vector3D::operator*(const double &v) const
{
    return Math::Vector3D(this->x * v, this->y * v, this->z * v);
}

Math::Vector3D Math::Vector3D::operator*=(const double &v)
{
    this->x *= v;
    this->y *= v;
    this->z *= v;
    return *this;
}

Math::Vector3D Math::Vector3D::operator/(const double &v) const
{
    return Math::Vector3D(this->x / v, this->y / v, this->z / v);
}

Math::Vector3D Math::Vector3D::operator/=(const double &v)
{
    this->x /= v;
    this->y /= v;
    this->z /= v;
    return *this;
}

bool Math::Vector3D::operator==(const Math::Vector3D &v) const
{
    double diffX = std::abs(this->x - v.x);
    double diffY = std::abs(this->y - v.y);
    double diffZ = std::abs(this->z - v.z);
    if (diffX < 0.0001 && diffY < 0.0001 && diffZ < 0.0001)
        return true;
    return false;
}

bool Math::Vector3D::operator!=(const Math::Vector3D &v) const
{
    if (*this == v)
        return false;
    return true;
}

Math::Vector3D &Math::Vector3D::operator=(const double& other)
{
    this->x = other;
    this->y = other;
    this->z = other;
    return *this;
}

Math::Vector3D Math::Vector3D::normalize() const
{
    double l = this->length();
    return Math::Vector3D(this->x / l, this->y / l, this->z / l);
}

Math::Vector3D Math::Vector3D::cross(const Math::Vector3D &v) const
{
    return Math::Vector3D(this->y * v.z - this->z * v.y, this->z * v.x - this->x * v.z, this->x * v.y - this->y * v.x);
}

double Math::Vector3D::length() const
{
    return std::sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
}

double Math::Vector3D::dot(const Math::Vector3D &v) const
{
    return this->x * v.x + this->y * v.y + this->z * v.z;
}

void Math::Vector3D::clamp(double min, double max)
{
    if (this->x < min)
        this->x = min;
    if (this->y < min)
        this->y = min;
    if (this->z < min)
        this->z = min;
    if (this->x > max)
        this->x = max;
    if (this->y > max)
        this->y = max;
    if (this->z > max)
        this->z = max;
}

// Non-member functions

Math::Vector3D operator*(double op, Math::Vector3D vec)
{
    return Math::Vector3D(op * vec.x, op * vec.y, op * vec.z);
}

Math::Vector3D operator+(double op, Math::Vector3D vec)
{
    return Math::Vector3D(op + vec.x, op + vec.y, op + vec.z);
}

Math::Vector3D operator-(double op, Math::Vector3D vec)
{
    return Math::Vector3D(op - vec.x, op - vec.y, op - vec.z);
}

std::ostream &operator<<(std::ostream &os, const Math::Vector3D &vector)
{
    os << "(" << vector.x << ", " << vector.y << ", " << vector.z << ")";
    return os;
}