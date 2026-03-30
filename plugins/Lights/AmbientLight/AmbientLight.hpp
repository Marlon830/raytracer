/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** AmbientLight.hpp
*/

#pragma once

#include "ILight.hpp"

namespace RayTracer
{
    class AmbientLight : public ILight
    {
    public:
        AmbientLight();
        ~AmbientLight() = default;

        double getIntensity() const;
        void parse(libconfig::Setting &ambientSetting) override;

        Math::Color getColor(Math::Vector3D normal, Math::Color actualColor, Math::Point3D intersection, Math::Point3D camCoord, std::vector<IPrimitive *> primitives) override;

    private:
        double _intensity = 1;
    };
}
