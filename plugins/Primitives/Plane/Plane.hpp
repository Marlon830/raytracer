/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Plane.hpp
*/

#pragma once

#include "IPrimitive.hpp"

namespace RayTracer
{
    class Plane : public IPrimitive
    {
    public:
        Plane(Math::Vector3D normal = Math::Vector3D(0, 0, 1), Math::Point3D point = Math::Point3D(0, 0, 0), Math::Color color = Math::Color(0, 0, 255));
        ~Plane() = default;

        bool hits(Ray ray, bool isCam) override;
        Math::Vector3D getNormal(Math::Point3D point) const override;
        void parse(libconfig::Setting &planeSetting) override;

        Math::Point3D getIntersection() const override;
        Math::Color getColor() const override;
        IPrimitive *clone() const override;
    private:
        Math::Vector3D _normal;
        Math::Point3D _point;
        Math::Color _color;
        Math::Point3D _intersection;
    };
}
