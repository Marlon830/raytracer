/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Ray.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace RayTracer
{
    struct Ray
    {
        Math::Point3D origin;
        Math::Vector3D direction;

        // Constructors
        Ray() = default;
        Ray(const Math::Point3D &origin, const Math::Vector3D &direction): origin(origin), direction(direction) {};

        // Copy constructor
        Ray(const Ray &other) = default;

        // Move constructor
        Ray(Ray &&other) = default;

        // Copy operator
        Ray &operator=(const Ray &other) = default;

        // Move operator
        Ray &operator=(Ray &&other) = default;

        // Destructor
        ~Ray() = default;

    };
}
