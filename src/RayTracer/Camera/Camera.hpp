/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Camera.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Rectangle3D.hpp"
#include "Ray.hpp"

namespace RayTracer
{
    class Camera
    {
    public:
        Camera();
        Camera(Math::Point3D origin, Math::Rectangle3D screen);

        ~Camera() = default;

        Camera(const Camera &camera) = default;

        Camera &operator=(const Camera &camera) = default;

        Math::Point3D getOrigin() const;
        void setOrigin(const Math::Point3D &origin);

        Math::Rectangle3D getScreen() const;
        void setScreen(const Math::Point3D &origin, const Math::Vector3D &bottomSide, const Math::Vector3D &leftSide, double fov);

        Ray ray(double u, double v) const;

    private:
        Math::Point3D _origin;
        Math::Rectangle3D _screen;
    };
}

std::ostream &operator<<(std::ostream &os, const RayTracer::Camera &camera);