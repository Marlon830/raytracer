/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** DirectionalLight.cpp
*/

#include "DirectionalLight.hpp"
#include "PluginLoader.hpp"
#include <cmath>

RayTracer::DirectionalLight::DirectionalLight()
{
    this->_direction = Math::Vector3D(0, 0, 0);
    this->_color = Math::Color(255, 255, 255, 1);
}

RayTracer::DirectionalLight::DirectionalLight(Math::Vector3D direction, Math::Color color)
    : _direction(direction), _color(color)
{
}

double RayTracer::DirectionalLight::getIntensity() const
{
    return this->_intensity;
}

void RayTracer::DirectionalLight::parse([[maybe_unused]]libconfig::Setting &lightSetting)
{
    libconfig::Setting &directionData = lightSetting["direction"];
    libconfig::Setting &colorData = lightSetting["color"];
    Math::Vector3D direction(0, 0, 0);

    if (directionData["x"].getType() == libconfig::Setting::Type::TypeInt)
        direction.x = (int) directionData["x"];
    else if (directionData["x"].getType() == libconfig::Setting::Type::TypeFloat)
        direction.x = (double) directionData["x"];
    if (directionData["y"].getType() == libconfig::Setting::Type::TypeInt)
        direction.y = (int) directionData["y"];
    else if (directionData["y"].getType() == libconfig::Setting::Type::TypeFloat)
        direction.y = (double) directionData["y"];
    if (directionData["z"].getType() == libconfig::Setting::Type::TypeInt)
        direction.z = (int) directionData["z"];
    else if (directionData["z"].getType() == libconfig::Setting::Type::TypeFloat)
        direction.z = (double) directionData["z"];

    Math::Color color((int) colorData["r"], (int) colorData["g"], (int) colorData["b"], (double) colorData["a"]);

    this->_direction = direction * -1;
    this->_color = color;
}

Math::Color RayTracer::DirectionalLight::getColor(Math::Vector3D normal, Math::Color actualColor, Math::Point3D intersection, [[maybe_unused]]Math::Point3D camCoord, std::vector<IPrimitive *> primitives)
{
    Math::Color color(0, 0, 0, actualColor.a);
    double dotProduct = normal.normalize().dot(this->_direction.normalize());

    for (auto prim : primitives) {
        if (prim->hits(RayTracer::Ray(intersection, this->_direction), false)) {
            return color;
        }
    }
    if (dotProduct > 0) {
        color = dotProduct * this->_intensity;
        color *= actualColor;
    } else {
        color = Math::Color(0, 0, 0, 1);
    }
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
        return "directional";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::LIGHT;
    }

    RayTracer::ILight *createInstance()
    {
        return new RayTracer::DirectionalLight();
    }

    void deleteInstance(RayTracer::ILight *light)
    {
        delete light;
    }
}
