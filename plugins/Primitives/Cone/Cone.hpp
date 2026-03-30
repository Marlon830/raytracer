/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Cone.hpp
*/

#pragma once

#include "IPrimitive.hpp"

namespace RayTracer
{
    class Cone : public IPrimitive
    {
    public:
        Cone(const Math::Point3D &top = Math::Point3D(0, 0, 0), double radius = 1.0, double height = 1.0);
        Cone(const Math::Point3D &top, double radius, double height, Math::Color color);
        Cone(const Math::Point3D &top, double radius);
        Cone(const Math::Point3D &top, double radius, Math::Color color);
        ~Cone() = default;

        bool hits(Ray ray, bool isCam) override;
        Math::Vector3D getNormal(Math::Point3D point) const override;
        void parse(libconfig::Setting &coneSetting) override;

        Math::Point3D getIntersection() const override;
        Math::Color getColor() const override;
        IPrimitive *clone() const override;
    private:
        Math::Point3D _top;
        Math::Color _color;
        double _radius;
        double _height;
        Math::Point3D _intersection;
    };
}
