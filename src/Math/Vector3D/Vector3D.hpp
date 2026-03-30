/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Vector3D.hpp
*/

#pragma once

#include <iostream>

namespace Math
{
    struct Vector3D
    {
        double x;
        double y;
        double z;

        // Constructors
        Vector3D(): x(0), y(0), z(0) {};
        Vector3D(double x, double y, double z): x(x), y(y), z(z) {};

        // Destructor
        ~Vector3D() = default;

        // Copy constructor
        Vector3D(const Vector3D &v) = default;

        // Move constructor
        Vector3D(Vector3D &&v) = default;

        // Copy operator
        Vector3D& operator=(const Vector3D& other) = default;

        // Move operator
        Vector3D& operator=(Vector3D&& other) = default;

        // Operators
        Vector3D operator+(const Vector3D &v) const;
        Vector3D operator+=(const Vector3D &v);
        Vector3D operator-(const Vector3D &v) const;
        Vector3D operator-=(const Vector3D &v);
        Vector3D operator*(const Vector3D &v) const;
        Vector3D operator*=(const Vector3D &v);
        Vector3D operator/(const Vector3D &v) const;
        Vector3D operator/=(const Vector3D &v);

        Vector3D operator*(const double &v) const;
        Vector3D operator*=(const double &v);
        Vector3D operator/(const double &v) const;
        Vector3D operator/=(const double &v);

        bool operator==(const Vector3D &v) const;
        bool operator!=(const Vector3D &v) const;

        Vector3D &operator=(const double& other);

        // Normalize method
        Vector3D normalize() const;

        // Cross method
        Vector3D cross(const Vector3D &v) const;

        // Length method
        double length() const;

        // Dot method
        double dot(const Vector3D &v) const;

        // Clamp method
        void clamp(double min, double max);
    };
}

std::ostream &operator<<(std::ostream &os, const Math::Vector3D &vector);
