/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Sphere.cpp
*/

#include "Sphere.hpp"
#include "PluginLoader.hpp"
#include <cmath>
#include <iostream>

RayTracer::Sphere::Sphere(const Math::Point3D &center, double radius)
    : _center(center), _radius(radius)
{
    this->_color = Math::Color(255, 0, 0);
}

RayTracer::Sphere::Sphere(const Math::Point3D &center, double radius, Math::Color color)
    : _center(center), _color(color), _radius(radius)
{
}

Math::Vector3D RayTracer::Sphere::getNormal(Math::Point3D point) const
{
    return Math::Vector3D(point.x - this->_center.x, point.y - this->_center.y, point.z - this->_center.z).normalize();
}

void RayTracer::Sphere::parse(libconfig::Setting &sphereSetting)
{
    libconfig::Setting &positionData = sphereSetting["position"];
    float radius = (float) sphereSetting["radius"];
    libconfig::Setting &colorData = sphereSetting["color"];
    Math::Point3D position(0, 0, 0);


    if (positionData["x"].getType() == libconfig::Setting::Type::TypeInt)
        position.x = (int) positionData["x"];
    else if (positionData["x"].getType() == libconfig::Setting::Type::TypeFloat)
        position.x = (double) positionData["x"];
    if (positionData["y"].getType() == libconfig::Setting::Type::TypeInt)
        position.y = (int) positionData["y"];
    else if (positionData["y"].getType() == libconfig::Setting::Type::TypeFloat)
        position.y = (double) positionData["y"];
    if (positionData["z"].getType() == libconfig::Setting::Type::TypeInt)
        position.z = (int) positionData["z"];
    else if (positionData["z"].getType() == libconfig::Setting::Type::TypeFloat)
        position.z = (double) positionData["z"];
    Math::Color color((int) colorData["r"], (int) colorData["g"], (int) colorData["b"], (double) colorData["a"]);

    if (sphereSetting.exists("transformations")) {
        libconfig::Setting &transformations = sphereSetting["transformations"];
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
                position += translationPoint;
            }
        }
    }

    this->_center = position;
    this->_radius = radius;
    this->_color = color;
}

bool RayTracer::Sphere::hits(RayTracer::Ray ray, [[maybe_unused]]bool isCam)
{
    double Ox = ray.origin.x - this->_center.x;
    double Oy = ray.origin.y - this->_center.y;
    double Oz = ray.origin.z - this->_center.z;

    double a = ray.direction.x * ray.direction.x + ray.direction.y * ray.direction.y + ray.direction.z * ray.direction.z;
    double b = 2 * (ray.direction.x * Ox + ray.direction.y * Oy + ray.direction.z * Oz);
    double c = Ox * Ox + Oy * Oy + Oz * Oz - this->_radius * this->_radius;

    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;

    double t1 = (-b + std::sqrt(discriminant)) / (2 * a);
    double t2 = (-b - std::sqrt(discriminant)) / (2 * a);

    double t = 0;
    if (std::abs(t1) < std::abs(t2)) {
        t = t1;
    } else {
        t = t2;
    }

    if (discriminant <= 0.000625) {
        t = -b / (2 * a);
    }
    Math::Point3D intersection(ray.origin.x + ray.direction.x * t, ray.origin.y + ray.direction.y * t, ray.origin.z + ray.direction.z * t);

    if ((ray.direction.x > 0 && intersection.x < ray.origin.x) || (ray.direction.x < 0 && intersection.x > ray.origin.x))
        return false;
    if ((ray.direction.y > 0 && intersection.y < ray.origin.y) || (ray.direction.y < 0 && intersection.y > ray.origin.y))
        return false;
    if ((ray.direction.z > 0 && intersection.z < ray.origin.z) || (ray.direction.z < 0 && intersection.z > ray.origin.z))
        return false;

    this->_intersection = intersection;
    if (this->_intersection == ray.origin) {
        return false;
    }
    return true;
}

Math::Point3D RayTracer::Sphere::getIntersection() const
{
    return this->_intersection;
}

Math::Color RayTracer::Sphere::getColor() const
{
    return this->_color;
}

RayTracer::IPrimitive *RayTracer::Sphere::clone() const
{
    return new Sphere(this->_center, this->_radius, this->_color);
}

extern "C"
{
    std::string getName()
    {
        return "sphere";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::PRIMITIVE;
    }

    RayTracer::IPrimitive *createInstance()
    {
        return new RayTracer::Sphere();
    }

    void deleteInstance(RayTracer::IPrimitive *primitive)
    {
        delete primitive;
    }
}
