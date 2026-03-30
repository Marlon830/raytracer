/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Cone.cpp
*/

#include "Cone.hpp"
#include "PluginLoader.hpp"
#include <cmath>
#include <vector>

RayTracer::Cone::Cone(const Math::Point3D &top, double radius, double height)
{
    this->_top = top;
    this->_radius = radius;
    this->_height = height;
    this->_color = Math::Color(0, 0, 255);
}

RayTracer::Cone::Cone(const Math::Point3D &top, double radius)
{
    this->_top = top;
    this->_radius = radius;
    this->_height = 1;
    this->_color = Math::Color(0, 0, 255);
}

RayTracer::Cone::Cone(const Math::Point3D &top, double radius, double height, Math::Color color)
{
    this->_top = top;
    this->_radius = radius;
    this->_height = height;
    this->_color = color;
}

RayTracer::Cone::Cone(const Math::Point3D &top, double radius, Math::Color color)
{
    this->_top = top;
    this->_radius = radius;
    this->_height = 1;
    this->_color = color;
}

bool RayTracer::Cone::hits(Ray ray, [[maybe_unused]]bool isCam)
{
    std::vector<Math::Point3D> intersections;
    Math::Vector3D o = ray.origin - this->_top;
    Math::Vector3D d = ray.direction;
    double r = this->_radius;
    double h = this->_height;

    double k = r / h * r / h;
    double a = d.x * d.x + d.z * d.z - k * d.y * d.y;
    double b = 2 * (o.x * d.x + o.z * d.z - k * o.y * d.y);
    double c = o.x * o.x + o.z * o.z - k * o.y * o.y;

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;

    double t0 = (-b - sqrt(discriminant)) / (2 * a);
    double t1 = (-b + sqrt(discriminant)) / (2 * a);

    if (t0 > 0) {
        Math::Point3D intersectionPoint = ray.origin + ray.direction * t0;
        if (intersectionPoint.y >= this->_top.y && intersectionPoint.y <= this->_top.y + h) {
            intersections.push_back(intersectionPoint);
        }
    }
    if (t1 > 0) {
        Math::Point3D intersectionPoint = ray.origin + ray.direction * t1;
        if (intersectionPoint.y >= this->_top.y && intersectionPoint.y <= this->_top.y + h) {
            intersections.push_back(intersectionPoint);
        }
    }
    if (intersections.size() == 0)
        return false;
    this->_intersection = intersections[0];
    for (size_t i = 1; i < intersections.size(); i++) {
        if ((ray.origin - intersections[i]).length() < (ray.origin - this->_intersection).length())
            this->_intersection = intersections[i];
    }
    if ((ray.direction.x > 0 && this->_intersection.x < ray.origin.x) || (ray.direction.x < 0 && this->_intersection.x > ray.origin.x))
        return false;
    if ((ray.direction.y > 0 && this->_intersection.y < ray.origin.y) || (ray.direction.y < 0 && this->_intersection.y > ray.origin.y))
        return false;
    if ((ray.direction.z > 0 && this->_intersection.z < ray.origin.z) || (ray.direction.z < 0 && this->_intersection.z > ray.origin.z))
        return false;
    if (this->_intersection == ray.origin) {
        return false;
    }
    return true;
}

Math::Vector3D RayTracer::Cone::getNormal(Math::Point3D point) const
{
    Math::Vector3D normal = Math::Vector3D(point.x - this->_top.x, 0, point.z - this->_top.z);
    normal = normal.normalize();
    return normal;
}

void RayTracer::Cone::parse(libconfig::Setting &coneSetting)
{
    libconfig::Setting &topData = coneSetting["top"];
    libconfig::Setting &colorData = coneSetting["color"];
    libconfig::Setting &radiusData = coneSetting["radius"];
    libconfig::Setting &heightData = coneSetting["height"];
    Math::Point3D top(0, 0, 0);
    double radius = 1.0;
    double height = 1.0;

    if (topData["x"].getType() == libconfig::Setting::Type::TypeInt)
        top.x = (int)topData["x"];
    else if (topData["x"].getType() == libconfig::Setting::Type::TypeFloat)
        top.x = (double)topData["x"];
    if (topData["y"].getType() == libconfig::Setting::Type::TypeInt)
        top.y = (int)topData["y"];
    else if (topData["y"].getType() == libconfig::Setting::Type::TypeFloat)
        top.y = (double)topData["y"];
    if (topData["z"].getType() == libconfig::Setting::Type::TypeInt)
        top.z = (int)topData["z"];
    else if (topData["z"].getType() == libconfig::Setting::Type::TypeFloat)
        top.z = (double)topData["z"];
    if (radiusData.getType() == libconfig::Setting::Type::TypeInt)
        radius = (int)radiusData;
    else if (radiusData.getType() == libconfig::Setting::Type::TypeFloat)
        radius = (double)radiusData;
    if (heightData.getType() == libconfig::Setting::Type::TypeInt)
        height = (int)heightData;
    else if (heightData.getType() == libconfig::Setting::Type::TypeFloat)
        height = (double)heightData;
    Math::Color color((int)colorData["r"], (int)colorData["g"], (int)colorData["b"], (double)colorData["a"]);

    this->_top = top;
    this->_radius = radius;
    this->_height = height;
    this->_color = color;
}

Math::Point3D RayTracer::Cone::getIntersection() const
{
    return this->_intersection;
}

Math::Color RayTracer::Cone::getColor() const
{
    return this->_color;
}

RayTracer::IPrimitive *RayTracer::Cone::clone() const
{
    return new Cone(this->_top, this->_radius, this->_height, this->_color);
}

extern "C"
{
    std::string getName()
    {
        return "cone";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::PRIMITIVE;
    }

    RayTracer::IPrimitive *createInstance()
    {
        return new RayTracer::Cone();
    }

    void deleteInstance(RayTracer::IPrimitive *primitive)
    {
        delete primitive;
    }
}
