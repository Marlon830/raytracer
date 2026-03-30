/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** PointLight.cpp
*/

#include "PointLight.hpp"
#include "PluginLoader.hpp"
#include <cmath>

RayTracer::PointLight::PointLight()
{
    this->_position = Math::Point3D(1, 1, 1);
    this->_color = Math::Color(255, 255, 255, 1);
    this->_intensity = 1.0;
}

RayTracer::PointLight::PointLight(Math::Point3D pos, Math::Color color, double intensity)
{
    this->_position = pos;
    this->_color = color;
    this->_intensity = intensity;
}

double RayTracer::PointLight::getIntensity() const
{
    return this->_intensity;
}

void RayTracer::PointLight::parse(libconfig::Setting &pointSetting)
{
    libconfig::Setting &positionData = pointSetting["position"];
    libconfig::Setting &colorData = pointSetting["color"];

    if (positionData["x"].getType() == libconfig::Setting::Type::TypeInt)
        this->_position.x = (int) positionData["x"];
    else if (positionData["x"].getType() == libconfig::Setting::Type::TypeFloat)
        this->_position.x = (double) positionData["x"];
    if (positionData["y"].getType() == libconfig::Setting::Type::TypeInt)
        this->_position.y = (int) positionData["y"];
    else if (positionData["y"].getType() == libconfig::Setting::Type::TypeFloat)
        this->_position.y = (double) positionData["y"];
    if (positionData["z"].getType() == libconfig::Setting::Type::TypeInt)
        this->_position.z = (int) positionData["z"];
    else if (positionData["z"].getType() == libconfig::Setting::Type::TypeFloat)
        this->_position.z = (double) positionData["z"];

    this->_color.r = (int) colorData["r"];
    this->_color.g = (int) colorData["g"];
    this->_color.b = (int) colorData["b"];
    this->_color.a = (double) colorData["a"];
}

Math::Color RayTracer::PointLight::getColor(Math::Vector3D normal, Math::Color actualColor, Math::Point3D intersection, [[maybe_unused]]Math::Point3D camCoord, [[maybe_unused]]std::vector<IPrimitive *> primitives)
{
    Math::Color color(0, 0, 0, actualColor.a);
    Math::Vector3D lightDirection = (intersection - this->_position);
    lightDirection *= -1;
    double dotProduct = normal.normalize().dot(lightDirection.normalize());

    for (auto prim : primitives) {
        if (prim->hits(RayTracer::Ray(intersection, lightDirection), false)) {
            return color;
        }
    }
    if (dotProduct > 0) {
        double distance = (this->_position - intersection).length();
        double attenuation = 1.0 / (1.0 + 0.1 * distance + 0.01 * (distance * distance));

        color = dotProduct * attenuation * this->_intensity;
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
        return "point_light";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::LIGHT;
    }

    RayTracer::ILight *createInstance()
    {
        return new RayTracer::PointLight();
    }

    void deleteInstance(RayTracer::ILight *light)
    {
        delete light;
    }
}
