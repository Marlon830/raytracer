/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Color.hpp
*/

#pragma once

#include <iostream>
#include "Vector3D.hpp"

namespace Math
{
    class Color
    {
    public:
        double r;
        double g;
        double b;
        double a;

        Color(): r(0), g(0), b(0), a(1) {};
        Color(double r, double g, double b, double a = 1): r(r), g(g), b(b), a(a) {};
        ~Color() = default;

        void clamp(double min, double max);

        Color operator+(const Color &c) const;
        Color operator+=(const Color &c);
        Color operator-(const Color &c) const;
        Color operator-=(const Color &c);
        Color operator*(const Color &c) const;
        Color operator*=(const Color &c);
        Color operator/(const Color &c) const;
        Color operator/=(const Color &c);

        Color operator*(const double &c) const;
        Color operator*=(const double &c);
        Color operator/(const double &c) const;
        Color operator/=(const double &c);

        Color &operator=(const double& other);
    };
}

std::ostream &operator<<(std::ostream &os, const Math::Color &vector);
