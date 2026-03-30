/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** UnlimitedCone.hpp
*/

#pragma once

#include "IPrimitive.hpp"
#include <vector>

namespace RayTracer
{
    class UnlimitedCone : public IPrimitive
    {
    public:
        UnlimitedCone(const Math::Point3D &top = Math::Point3D(0, 0, 0), double radius = 1.0);
        UnlimitedCone(const Math::Point3D &top, double radius, Math::Color color);
        ~UnlimitedCone() = default;

        bool hits(Ray ray, bool isCam) override;
        Math::Vector3D getNormal(Math::Point3D point) const override;
        void parse(libconfig::Setting &unlimitedConeSetting) override;

        Math::Point3D getIntersection() const override;
        Math::Color getColor() const override;
        IPrimitive *clone() const override;
    private:
        Math::Point3D _top;
        Math::Color _color;
        double _radius;
        Math::Point3D _intersection;
    };
}
