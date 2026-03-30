/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** IPlugin.hpp
*/

#pragma once

#include <libconfig.h++>

namespace RayTracer
{
    class IPlugin
    {
    public:
        virtual void parse(libconfig::Setting &) = 0;
    };
}
