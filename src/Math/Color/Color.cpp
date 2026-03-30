/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Color.cpp
*/

#include "Color.hpp"
#include <algorithm>

void Math::Color::clamp(double min, double max)
{
    if (this->r < min)
        this->r = min;
    if (this->g < min)
        this->g = min;
    if (this->b < min)
        this->b = min;
    if (this->r > max)
        this->r = max;
    if (this->g > max)
        this->g = max;
    if (this->b > max)
        this->b = max;
}

Math::Color Math::Color::operator+(const Math::Color &c) const
{
    return Math::Color(this->r + c.r, this->g + c.g, this->b + c.b, this->a);
}

Math::Color Math::Color::operator+=(const Math::Color &c)
{
    this->r += c.r;
    this->g += c.g;
    this->b += c.b;
    return *this;
}

Math::Color Math::Color::operator-(const Math::Color &c) const
{
    return Math::Color(this->r - c.r, this->g - c.g, this->b - c.b, this->a);
}

Math::Color Math::Color::operator-=(const Math::Color &c)
{
    this->r -= c.r;
    this->g -= c.g;
    this->b -= c.b;
    return *this;
}

Math::Color Math::Color::operator*(const Math::Color &c) const
{
    return Math::Color(this->r * c.r, this->g * c.g, this->b * c.b, this->a);
}

Math::Color Math::Color::operator*=(const Math::Color &c)
{
    this->r *= c.r;
    this->g *= c.g;
    this->b *= c.b;
    return *this;
}

Math::Color Math::Color::operator/(const Math::Color &c) const
{
    return Math::Color(this->r / c.r, this->g / c.g, this->b / c.b, this->a);
}

Math::Color Math::Color::operator/=(const Math::Color &c)
{
    this->r /= c.r;
    this->g /= c.g;
    this->b /= c.b;
    return *this;
}

Math::Color Math::Color::operator*(const double &c) const
{
    return Math::Color(this->r * c, this->g * c, this->b * c, this->a);
}

Math::Color Math::Color::operator*=(const double &c)
{
    this->r *= c;
    this->g *= c;
    this->b *= c;
    return *this;
}

Math::Color Math::Color::operator/(const double &c) const
{
    return Math::Color(this->r / c, this->g / c, this->b / c, this->a);
}

Math::Color Math::Color::operator/=(const double &c)
{
    this->r /= c;
    this->g /= c;
    this->b /= c;
    return *this;
}

Math::Color &Math::Color::operator=(const double &other)
{
    this->r = other;
    this->g = other;
    this->b = other;
    return *this;
}

std::ostream &operator<<(std::ostream &os, const Math::Color &color)
{
    os << "(" << color.r << ", " << color.g << ", " << color.b << ")";
    return os;
}
