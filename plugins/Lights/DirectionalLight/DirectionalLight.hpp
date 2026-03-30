/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** DirectionalLight.hpp
*/

#pragma once

#include "ILight.hpp"

namespace RayTracer
{
    class DirectionalLight : public ILight
    {
    public:
        DirectionalLight();
        DirectionalLight(Math::Vector3D direction, Math::Color color);
        ~DirectionalLight() = default;

        double getIntensity() const;
        void parse(libconfig::Setting &directionalSetting) override;

        Math::Color getColor(Math::Vector3D normal, Math::Color actualColor, Math::Point3D intersection, Math::Point3D camCoord, std::vector<IPrimitive *> primitives) override;

    private:
        Math::Vector3D _direction;
        Math::Color _color;
        double _intensity = 1;
    };
}
