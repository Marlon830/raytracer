/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** PhongReflection.cpp
*/

#include "PhongReflection.hpp"
#include "PluginLoader.hpp"
#include <cmath>

RayTracer::PhongReflection::PhongReflection()
{
    this->_direction = Math::Vector3D(0, 0, 0);
    this->_color = Math::Color(255, 255, 255, 1);
}

RayTracer::PhongReflection::PhongReflection(Math::Vector3D direction, Math::Color color)
    : _direction(direction), _color(color)
{
}

double RayTracer::PhongReflection::getIntensity() const
{
    return this->_intensity;
}

void RayTracer::PhongReflection::parse([[maybe_unused]]libconfig::Setting &lightSetting)
{
    libconfig::Setting &directionData = lightSetting["direction"];
    libconfig::Setting &colorData = lightSetting["color"];
    Math::Vector3D direction(0, 0, 0);
    double shininess = 0.0;
    double specDot = 0.0;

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
    
    if (lightSetting["shininess"].getType() == libconfig::Setting::Type::TypeInt)
        shininess = (int) lightSetting["shininess"];
    else if (lightSetting["shininess"].getType() == libconfig::Setting::Type::TypeFloat)
        shininess = (double) lightSetting["shininess"];

    if (lightSetting["specDot"].getType() == libconfig::Setting::Type::TypeInt)
        specDot = (int) lightSetting["specDot"];
    else if (lightSetting["specDot"].getType() == libconfig::Setting::Type::TypeFloat)
        specDot = (double) lightSetting["specDot"];

    Math::Color color((int) colorData["r"], (int) colorData["g"], (int) colorData["b"], (double) colorData["a"]);

    this->_direction = direction * -1;
    this->_color = color;
    this->_shininess = shininess;
    this->_specDot = specDot;
}

Math::Vector3D operator*(double scalar, Math::Vector3D vector)
{
    return Math::Vector3D(scalar * vector.x, scalar * vector.y, scalar * vector.z);
}

Math::Color operator*(double scalar, Math::Color color)
{
    return Math::Color(scalar * color.r, scalar * color.g, scalar * color.b, scalar * color.a);
}

Math::Color RayTracer::PhongReflection::getColor(Math::Vector3D normal, Math::Color actualColor, Math::Point3D intersection, Math::Point3D camCoord, std::vector<IPrimitive *> primitives)
{
    Math::Color color(0, 0, 0, actualColor.a);
    double dotProduct = normal.normalize().dot(this->_direction.normalize());
    double shininess = this->_shininess;
    Math::Vector3D viewDir(camCoord.x - intersection.x, camCoord.y - intersection.y, camCoord.z - intersection.z);
    viewDir = viewDir.normalize();

    for (auto prim : primitives) {
        if (prim->hits(RayTracer::Ray(intersection, this->_direction), false)) {
            return color;
        }
    }
    if (dotProduct > 0) {
        color = dotProduct * this->_intensity;
        color *= actualColor;
        Math::Vector3D reflection = normal * this->_specDot * dotProduct - this->_direction.normalize();
        double specDot = std::max(reflection.dot(viewDir), 0.0);
        color += this->_color * this->_intensity * std::pow(specDot, shininess);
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
        return "phong";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::LIGHT;
    }

    RayTracer::ILight *createInstance()
    {
        return new RayTracer::PhongReflection();
    }

    void deleteInstance(RayTracer::ILight *light)
    {
        delete light;
    }
}
