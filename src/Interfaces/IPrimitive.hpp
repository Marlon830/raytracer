/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** IPrimitive.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Ray.hpp"
#include "IPlugin.hpp"
#include "Color.hpp"
#include <memory>

namespace RayTracer
{
    class IPrimitive : public IPlugin
    {
    public:
        virtual ~IPrimitive() = default;
        virtual bool hits(Ray ray, bool isCam) = 0;
        virtual Math::Vector3D getNormal(Math::Point3D point) const = 0;
        virtual Math::Point3D getIntersection() const = 0;
        virtual Math::Color getColor() const = 0;
        virtual IPrimitive *clone() const = 0;
    };
}
