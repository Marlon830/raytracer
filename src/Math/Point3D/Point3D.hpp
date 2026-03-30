/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Point3D.hpp
*/

#pragma once

#include "Vector3D.hpp"
#include <iostream>

namespace Math
{
    struct Point3D
    {
        double x;
        double y;
        double z;

        // Constructors
        Point3D(): x(0), y(0), z(0) {};
        Point3D(double x, double y, double z): x(x), y(y), z(z) {};

        // Destructor
        ~Point3D() = default;

        // Copy constructor
        Point3D(const Point3D &v) = default;

        // Move constructor
        Point3D(Point3D &&v) = default;

        // Copy operator
        Point3D& operator=(const Point3D& other) = default;

        // Move operator
        Point3D& operator=(Point3D&& other) = default;

        double distance(const Math::Point3D &p) const;

        // Operators
        Point3D operator+(const Vector3D &v) const;
        Point3D operator+(const Point3D &p) const;
        Point3D operator-(const Vector3D &v) const;
        Point3D operator+=(const Point3D &v);
        Point3D operator-=(const Point3D &v);
        Point3D operator/(const double &d) const;
        bool operator==(const Point3D &p) const;
    };
}

std::ostream &operator<<(std::ostream &os, const Math::Point3D &point);
Math::Vector3D operator-(const Math::Point3D &a, const Math::Point3D &b);
