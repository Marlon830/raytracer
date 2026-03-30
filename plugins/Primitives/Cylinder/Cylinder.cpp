/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Cylinder.cpp
*/

#include "Cylinder.hpp"
#include "PluginLoader.hpp"
#include <cmath>
#include <iostream>
#include <vector>

RayTracer::Cylinder::Cylinder(const Math::Point3D &center, double radius, double height)
    : _center(center), _radius(radius), _height(height)
{
    this->_color = Math::Color(255, 255, 255, 1);
}

RayTracer::Cylinder::Cylinder(const Math::Point3D &center, double radius)
    : _center(center), _radius(radius)
{
    this->_color = Math::Color(255, 255, 255, 1);
    this->_height = -1;
}

RayTracer::Cylinder::Cylinder(const Math::Point3D &center, double radius, double height, Math::Color color)
    : _center(center), _color(color), _radius(radius), _height(height)
{
}

RayTracer::Cylinder::Cylinder(const Math::Point3D &center, double radius, Math::Color color)
    : _center(center), _color(color), _radius(radius)
{
    this->_height = -1;
}

Math::Vector3D RayTracer::Cylinder::getNormal(Math::Point3D point) const
{
    if (std::abs(this->_center.y - point.y) <= 0.0001) {
        return Math::Vector3D(0, -1, 0);
    } else if (std::abs((this->_center.y + this->_height) - point.y) <= 0.0001) {
        return Math::Vector3D(0, 1, 0);
    } else {
        Math::Vector3D normal = Math::Vector3D(point.x - this->_center.x, 0, point.z - this->_center.z).normalize();
        return normal;
    }
}

void RayTracer::Cylinder::parse(libconfig::Setting &cylinderSetting)
{
    libconfig::Setting &positionData = cylinderSetting["position"];
    float radius = (float) cylinderSetting["radius"];
    libconfig::Setting &colorData = cylinderSetting["color"];
    Math::Point3D position(0, 0, 0);

    if (cylinderSetting.exists("height")) {
        this->_height = (float) cylinderSetting["height"];
    } else {
        this->_height = 15;
    }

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

    if (cylinderSetting.exists("transformations")) {
        libconfig::Setting &transformations = cylinderSetting["transformations"];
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

bool RayTracer::Cylinder::hits(RayTracer::Ray ray, [[maybe_unused]]bool isCam)
{
    std::vector<Math::Point3D> intersections;
    float a = ray.direction.x * ray.direction.x + ray.direction.z * ray.direction.z;
    float b = 2 * (ray.direction.x * (ray.origin.x - this->_center.x) + ray.direction.z * (ray.origin.z - this->_center.z));
    float c = this->_center.x * this->_center.x + this->_center.z * this->_center.z + ray.origin.x * ray.origin.x + ray.origin.z * ray.origin.z - 2 * (this->_center.x * ray.origin.x + this->_center.z * ray.origin.z) - this->_radius * this->_radius;

    float delta = b * b - 4 * a * c;

    if (delta < 0)
        return false;

    float t1 = (-b + sqrt(delta)) / (2 * a);
    float t2 = (-b - sqrt(delta)) / (2 * a);

    float t3 = (this->_center.y - ray.origin.y) / ray.direction.y;
    float t4 = (this->_center.y + this->_height - ray.origin.y) / ray.direction.y;

    Math::Point3D intersectionTop = ray.origin + Math::Vector3D(ray.direction.x * t3, ray.direction.y * t3, ray.direction.z * t3);
    Math::Point3D intersectionBottom = ray.origin + Math::Vector3D(ray.direction.x * t4, ray.direction.y * t4, ray.direction.z * t4);

    if (pow(intersectionTop.x - this->_center.x, 2) + pow(intersectionTop.z - this->_center.z, 2) <= this->_radius * this->_radius)
    {
        intersections.push_back(intersectionTop);
    }

    if (pow(intersectionBottom.x - this->_center.x, 2) + pow(intersectionBottom.z - this->_center.z, 2) <= this->_radius * this->_radius)
    {
        intersections.push_back(intersectionBottom);
    }

    Math::Point3D intersection1 = ray.origin + Math::Vector3D(ray.direction.x * t1, ray.direction.y * t1, ray.direction.z * t1);
    Math::Point3D intersection2 = ray.origin + Math::Vector3D(ray.direction.x * t2, ray.direction.y * t2, ray.direction.z * t2);

    if ((intersection1.y >= this->_center.y && intersection1.y <= this->_center.y + this->_height) && (intersection2.y >= this->_center.y && intersection2.y <= this->_center.y + this->_height))
    {
        if ((ray.origin - intersection1).length() < (ray.origin - intersection2).length())
        {
            intersections.push_back(intersection1);
        }
        else
        {
            intersections.push_back(intersection2);
        }
    }
    if (intersection1.y >= this->_center.y && intersection1.y <= this->_center.y + this->_height)
    {
        intersections.push_back(intersection1);
    }
    if (intersection2.y >= this->_center.y && intersection2.y <= this->_center.y + this->_height)
    {
        intersections.push_back(intersection2);
    }
    if (intersections.size() != 0) {
        this->_intersection = intersections[0];
        for (size_t i = 1; i < intersections.size(); i++) {
            if (intersections[i].distance(ray.origin) < this->_intersection.distance(ray.origin)) {
                if ((ray.direction.x > 0 && intersections[i].x < ray.origin.x) || (ray.direction.x < 0 && intersections[i].x > ray.origin.x))
                    continue;
                if ((ray.direction.y > 0 && intersections[i].y < ray.origin.y) || (ray.direction.y < 0 && intersections[i].y > ray.origin.y))
                    continue;
                if ((ray.direction.z > 0 && intersections[i].z < ray.origin.z) || (ray.direction.z < 0 && intersections[i].z > ray.origin.z))
                    continue;
                this->_intersection = intersections[i];
            }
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
    return false;
}

Math::Point3D RayTracer::Cylinder::getIntersection() const
{
    return this->_intersection;
}

Math::Color RayTracer::Cylinder::getColor() const
{
    return this->_color;
}

RayTracer::IPrimitive *RayTracer::Cylinder::clone() const
{
    return new Cylinder(this->_center, this->_radius, this->_height, this->_color);
}

extern "C"
{
    std::string getName()
    {
        return "cylinder";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::PRIMITIVE;
    }

    RayTracer::IPrimitive *createInstance()
    {
        return new RayTracer::Cylinder();
    }

    void deleteInstance(RayTracer::IPrimitive *primitive)
    {
        delete primitive;
    }
}
