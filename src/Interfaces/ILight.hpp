/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** ILight.hpp
*/

#pragma once

#include "Vector3D.hpp"
#include "Ray.hpp"
#include "IPlugin.hpp"
#include "Color.hpp"
#include "IPrimitive.hpp"
#include <vector>

namespace RayTracer
{
    class ILight : public IPlugin
    {
    public:
        virtual ~ILight() = default;
        virtual Math::Color getColor(Math::Vector3D normal, Math::Color actualColor, Math::Point3D intersection, Math::Point3D camCoord, std::vector<IPrimitive *> primitives) = 0;
    };
}
