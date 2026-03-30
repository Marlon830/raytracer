/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-bsraytracer-marlon.pegahi
** File description:
** Camera.cpp
*/

#include "Camera.hpp"
#include <math.h>

RayTracer::Camera::Camera()
{
    this->_origin = Math::Point3D(0, -2, 0);
    this->_screen = Math::Rectangle3D();
}

RayTracer::Camera::Camera(Math::Point3D origin, Math::Rectangle3D screen)
    : _origin(origin), _screen(screen)
{
}

Math::Point3D RayTracer::Camera::getOrigin() const
{
    return this->_origin;
}

void RayTracer::Camera::setOrigin(const Math::Point3D &origin)
{
    this->_origin = origin;
}

Math::Rectangle3D RayTracer::Camera::getScreen() const
{
    return this->_screen;
}

void RayTracer::Camera::setScreen(const Math::Point3D &origin, const Math::Vector3D &bottomSide, const Math::Vector3D &leftSide, double fov)
{
    double fovRadians = fov * M_PI / 180.0;
    double distance = 0.5 * bottomSide.length() / tan(fovRadians / 2.0);
    Math::Point3D screenOrigin = Math::Point3D(origin.x + this->_origin.x, this->_origin.y + distance, origin.z + this->_origin.z);
    this->_screen = Math::Rectangle3D(screenOrigin, bottomSide, leftSide);
}

RayTracer::Ray RayTracer::Camera::ray(double u, double v) const
{
    Math::Point3D point = this->_screen.pointAt(u, v);
    Math::Vector3D direction(point.x - this->_origin.x, point.y - this->_origin.y, point.z - this->_origin.z);
    direction = direction.normalize();

    return RayTracer::Ray(this->_origin, direction);
}

std::ostream &operator<<(std::ostream &os, const RayTracer::Camera &camera)
{
    os << "Camera:" << std::endl << "Origin: " << camera.getOrigin() << std::endl << camera.getScreen();
    return os;
}
