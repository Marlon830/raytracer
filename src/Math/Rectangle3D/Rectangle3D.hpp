/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Rectangle3D.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace Math
{
    class Rectangle3D
    {
    public:
        Rectangle3D();
        Rectangle3D(Point3D origin, Vector3D bottom_side, Vector3D left_side);

        ~Rectangle3D() = default;

        Point3D pointAt(double u, double v) const;

        Point3D getOrigin() const;
        void setOrigin(const Point3D &origin);

        Vector3D getBottomSide() const;
        void setBottomSide(const Vector3D &bottom_side);

        Vector3D getLeftSide() const;
        void setLeftSide(const Vector3D &left_side);

    private:
        Point3D _origin;
        Vector3D _bottom_side;
        Vector3D _left_side;
    };
}

std::ostream &operator<<(std::ostream &os, const Math::Rectangle3D &rectangle);