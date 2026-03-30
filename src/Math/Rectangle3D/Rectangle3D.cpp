/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Rectangle3D.cpp
*/

#include "Rectangle3D.hpp"

Math::Rectangle3D::Rectangle3D()
{
    this->_origin = Math::Point3D(-1, -1, 1);
    this->_bottom_side = Math::Vector3D(2, 0, 0);
    this->_left_side = Math::Vector3D(0, 0, -2);
}

Math::Rectangle3D::Rectangle3D(Math::Point3D origin, Math::Vector3D bottom_side, Math::Vector3D left_side)
    : _origin(origin), _bottom_side(bottom_side), _left_side(left_side)
{
}

Math::Point3D Math::Rectangle3D::pointAt(double u, double v) const
{
    return this->_origin + this->_bottom_side * u + this->_left_side * v;
}

Math::Point3D Math::Rectangle3D::getOrigin() const
{
    return this->_origin;
}

void Math::Rectangle3D::setOrigin(const Math::Point3D &origin)
{
    this->_origin = origin;
}

Math::Vector3D Math::Rectangle3D::getBottomSide() const
{
    return this->_bottom_side;
}

void Math::Rectangle3D::setBottomSide(const Math::Vector3D &bottom_side)
{
    this->_bottom_side = bottom_side;
}

Math::Vector3D Math::Rectangle3D::getLeftSide() const
{
    return this->_left_side;
}

void Math::Rectangle3D::setLeftSide(const Math::Vector3D &left_side)
{
    this->_left_side = left_side;
}

std::ostream &operator<<(std::ostream &os, const Math::Rectangle3D &rectangle)
{
    os << "Rectangle3D:" << std::endl << "Origin: " << rectangle.getOrigin() << std::endl << "Bottom side: " << rectangle.getBottomSide() << std::endl << "Left side: " << rectangle.getLeftSide();
    return os;
}
