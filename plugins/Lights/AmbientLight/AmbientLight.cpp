/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** AmbientLight.cpp
*/

#include "AmbientLight.hpp"
#include "PluginLoader.hpp"

RayTracer::AmbientLight::AmbientLight()
{
}

double RayTracer::AmbientLight::getIntensity() const
{
    return this->_intensity;
}

void RayTracer::AmbientLight::parse([[maybe_unused]]libconfig::Setting &ambientSetting)
{
    double intensity = 0;

    if (ambientSetting["intensity"].getType() == libconfig::Setting::Type::TypeInt)
        intensity = (int) ambientSetting["intensity"];
    else if (ambientSetting["intensity"].getType() == libconfig::Setting::Type::TypeFloat)
        intensity = (double) ambientSetting["intensity"];

    this->_intensity = intensity;
}

Math::Color RayTracer::AmbientLight::getColor([[maybe_unused]]Math::Vector3D normal, Math::Color actualColor, [[maybe_unused]]Math::Point3D intersection, [[maybe_unused]]Math::Point3D camCoord, [[maybe_unused]]std::vector<IPrimitive *> primitives)
{
    Math::Color color(0.15 * actualColor.r, 0.15 * actualColor.g, 0.15 * actualColor.b, actualColor.a);

    color = color * this->_intensity;
    color.clamp(0, 255);
    color.r = (int) color.r;
    color.g = (int) color.g;
    color.b = (int) color.b;
    return color;
}

extern "C"
{
    std::string getName()
    {
        return "ambient";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::LIGHT;
    }

    RayTracer::ILight *createInstance()
    {
        return new RayTracer::AmbientLight();
    }

    void deleteInstance(RayTracer::ILight *light)
    {
        delete light;
    }
}
