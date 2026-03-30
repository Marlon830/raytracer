/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Plane.cpp
*/

#include "Plane.hpp"
#include "PluginLoader.hpp"
#include <cmath>
#include <iostream>


RayTracer::Plane::Plane(Math::Vector3D normal, Math::Point3D point, Math::Color color)
    : _normal(normal), _point(point), _color(color)
{
}

Math::Vector3D RayTracer::Plane::getNormal([[maybe_unused]]Math::Point3D point) const
{
    return this->_normal;
}

void RayTracer::Plane::parse(libconfig::Setting &planeSetting)
{
    libconfig::Setting &normalData = planeSetting["normal"];
    libconfig::Setting &pointData = planeSetting["point"];
    libconfig::Setting &colorData = planeSetting["color"];
    Math::Vector3D normal(0, 0, 0);
    Math::Point3D point;


    if (normalData["x"].getType() == libconfig::Setting::Type::TypeInt)
        normal.x = (int) normalData["x"];
    else if (normalData["x"].getType() == libconfig::Setting::Type::TypeFloat)
        normal.x = (double) normalData["x"];
    if (normalData["y"].getType() == libconfig::Setting::Type::TypeInt)
        normal.y = (int) normalData["y"];
    else if (normalData["y"].getType() == libconfig::Setting::Type::TypeFloat)
        normal.y = (double) normalData["y"];
    if (normalData["z"].getType() == libconfig::Setting::Type::TypeInt)
        normal.z = (int) normalData["z"];
    else if (normalData["z"].getType() == libconfig::Setting::Type::TypeFloat)
        normal.z = (double) normalData["z"];
    
    if (pointData["x"].getType() == libconfig::Setting::Type::TypeInt)
        point.x = (int) pointData["x"];
    else if (pointData["x"].getType() == libconfig::Setting::Type::TypeFloat)
        point.x = (double) pointData["x"];
    if (pointData["y"].getType() == libconfig::Setting::Type::TypeInt)
        point.y = (int) pointData["y"];
    else if (pointData["y"].getType() == libconfig::Setting::Type::TypeFloat)
        point.y = (double) pointData["y"];
    if (pointData["z"].getType() == libconfig::Setting::Type::TypeInt)
        point.z = (int) pointData["z"];
    else if (pointData["z"].getType() == libconfig::Setting::Type::TypeFloat)
        point.z = (double) pointData["z"];

    Math::Color color((int) colorData["r"], (int) colorData["g"], (int) colorData["b"], (double) colorData["a"]);

    if (planeSetting.exists("transformations")) {
        libconfig::Setting &transformations = planeSetting["transformations"];
        for (int i = 0; i < transformations.getLength(); i++) {
            libconfig::Setting &transformation = transformations[i];
            if (transformation.exists("translation")) {
                libconfig::Setting &translation = transformation["translation"];
                Math::Point3D translationPoint(0, 0, 0);
                if (translation.exists("x")) {
                    if (translation["x"].getType() == libconfig::Setting::Type::TypeInt)
                        translationPoint.x = (int) translation["x"];
                    else if (translation["x"].getType() == libconfig::Setting::Type::TypeFloat)
                        translationPoint.x = (double) translation["x"];
                }
                if (translation.exists("y")) {
                    if (translation["y"].getType() == libconfig::Setting::Type::TypeInt)
                        translationPoint.y = (int) translation["y"];
                    else if (translation["y"].getType() == libconfig::Setting::Type::TypeFloat)
                        translationPoint.y = (double) translation["y"];
                }
                if (translation.exists("z")) {
                    if (translation["z"].getType() == libconfig::Setting::Type::TypeInt)
                        translationPoint.z = (int) translation["z"];
                    else if (translation["z"].getType() == libconfig::Setting::Type::TypeFloat)
                        translationPoint.z = (double) translation["z"];
                }
                point += translationPoint;
            }
        }
    }

    this->_normal = normal;
    this->_point = point;
    this->_color = color;
}

bool RayTracer::Plane::hits(RayTracer::Ray ray, bool isCam)
{
    double denominator = this->_normal.dot(ray.direction);
    Math::Point3D lightPos = ray.origin - (ray.direction * -1);

    if (std::abs(denominator) > 0.0001) {
        double t = (this->_normal.x * (this->_point.x - ray.origin.x) + this->_normal.y * (this->_point.y - ray.origin.y) + this->_normal.z * (this->_point.z - ray.origin.z)) / denominator;
        if (t >= 0) {
            this->_intersection = ray.origin + ray.direction * t;
            if (!isCam) {
                Math::Vector3D direction = this->_intersection - lightPos;
                if (direction != ray.direction)
                    return false;
            }
            if (this->_intersection == ray.origin)
                return false;
            return true;
        }
    }
    return false;
}

Math::Point3D RayTracer::Plane::getIntersection() const
{
    return this->_intersection;
}

Math::Color RayTracer::Plane::getColor() const
{
    return this->_color;
}

RayTracer::IPrimitive *RayTracer::Plane::clone() const
{
    return new Plane(this->_normal, this->_point, this->_color);
}

extern "C"
{
    std::string getName()
    {
        return "plane";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::PRIMITIVE;
    }

    RayTracer::IPrimitive *createInstance()
    {
        return new RayTracer::Plane();
    }

    void deleteInstance(RayTracer::IPrimitive *primitive)
    {
        delete primitive;
    }
}
