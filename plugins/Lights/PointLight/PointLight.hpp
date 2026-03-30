/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** PointLight.hpp
*/

#pragma once

#include "ILight.hpp"

namespace RayTracer
{
    class PointLight : public ILight
    {
    public:
        PointLight();
        PointLight(Math::Point3D position, Math::Color color, double intensity);
        ~PointLight() = default;

        double getIntensity() const;
        void parse(libconfig::Setting &lightSetting) override;

        Math::Color getColor(Math::Vector3D normal, Math::Color actualColor, Math::Point3D intersection, Math::Point3D camCoord, std::vector<IPrimitive *> primitives) override;

    private:
        Math::Point3D _position;
        Math::Color _color;
        double _intensity;
    };
}
