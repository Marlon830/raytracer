/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Cylinder.hpp
*/

#pragma once

#include "IPrimitive.hpp"

namespace RayTracer
{
    class Cylinder : public IPrimitive
    {
    public:
        Cylinder(const Math::Point3D &center = Math::Point3D(0, 0, 0), double radius = 1.0, double height = 1.0);
        Cylinder(const Math::Point3D &center, double radius, double height, Math::Color color);
        Cylinder(const Math::Point3D &center, double radius);
        Cylinder(const Math::Point3D &center, double radius, Math::Color color);
        ~Cylinder() = default;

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
        double _height;
        Math::Point3D _intersection;
    };
}
