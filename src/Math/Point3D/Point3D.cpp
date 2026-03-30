/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Point3D.cpp
*/

#include "Point3D.hpp"
#include <cmath>

Math::Point3D Math::Point3D::operator+(const Math::Vector3D &v) const
{
    return Math::Point3D(this->x + v.x, this->y + v.y, this->z + v.z);
}

Math::Point3D Math::Point3D::operator+(const Math::Point3D &p) const
{
    return Math::Point3D(this->x + p.x, this->y + p.y, this->z + p.z);
}

Math::Point3D Math::Point3D::operator-(const Math::Vector3D &v) const
{
    return Math::Point3D(this->x - v.x, this->y - v.y, this->z - v.z);
}

Math::Vector3D operator-(const Math::Point3D &a, const Math::Point3D &b)
{
    return Math::Vector3D(a.x - b.x, a.y - b.y, a.z - b.z);
}

Math::Point3D Math::Point3D::operator+=(const Math::Point3D &v)
{
    this->x += v.x;
    this->y += v.y;
    this->z += v.z;
    return *this;
}

Math::Point3D Math::Point3D::operator-=(const Math::Point3D &v)
{
    this->x -= v.x;
    this->y -= v.y;
    this->z -= v.z;
    return *this;
}

Math::Point3D Math::Point3D::operator/(const double &d) const
{
    return Math::Point3D(this->x / d, this->y / d, this->z / d);
}

bool Math::Point3D::operator==(const Math::Point3D &p) const
{
    double diffX = std::abs(this->x - p.x);
    double diffY = std::abs(this->y - p.y);
    double diffZ = std::abs(this->z - p.z);
    if (diffX < 0.0001 && diffY < 0.0001 && diffZ < 0.0001)
        return true;
    return false;
}

double Math::Point3D::distance(const Math::Point3D &p) const
{
    return std::sqrt(std::pow(p.x - this->x, 2) + std::pow(p.y - this->y, 2) + std::pow(p.z - this->z, 2));
}

std::ostream &operator<<(std::ostream &os, const Math::Point3D &point)
{
    os << "(" << point.x << ", " << point.y << ", " << point.z << ")";
    return os;
}
