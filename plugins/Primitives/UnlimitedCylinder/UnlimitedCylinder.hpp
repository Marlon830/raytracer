/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** UnlimitedCylinder.hpp
*/

#pragma once

#include "IPrimitive.hpp"

namespace RayTracer
{
    class UnlimitedCylinder : public IPrimitive
    {
    public:
        UnlimitedCylinder(const Math::Point3D &center = Math::Point3D(0, 0, 0), double radius = 1.0);
        UnlimitedCylinder(const Math::Point3D &center, double radius, Math::Color color);
        ~UnlimitedCylinder() = default;

        bool hits(Ray ray, bool isCam) override;
        Math::Vector3D getNormal(Math::Point3D point) const override;
        void parse(libconfig::Setting &cylinderSetting) override;

        Math::Point3D getIntersection() const override;
        Math::Color getColor() const override;
        IPrimitive *clone() const override;
    private:
        Math::Point3D _center;
        Math::Color _color;
        double _radius;
        Math::Point3D _intersection;
    };
}
