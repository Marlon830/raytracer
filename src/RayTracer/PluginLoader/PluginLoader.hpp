/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** PluginLoader.hpp
*/

#include "DLLoader.hpp"

#pragma once

namespace RayTracer
{
    enum class PluginType {
        NONE = 0,
        ALL_PLUGIN,
        PRIMITIVE,
        LIGHT
    };

    template <typename T>
    class PluginLoader
    {
    public:
        PluginLoader(const std::string &path) : _loader(path)
        {
            this->_instance = this->createInstance();
        }

        ~PluginLoader()
        {
            this->deleteInstance(this->_instance);
        }

        PluginLoader(const PluginLoader &) = default;
        PluginLoader &operator=(const PluginLoader &) = default;

        // Getters
        std::string getPluginName()
        {
            auto getNameFunc = reinterpret_cast<std::string(*)()>(this->_loader.getSymbol("getName"));
            return getNameFunc();
        }

        PluginType getPluginType()
        {
            auto getTypeFunc = reinterpret_cast<PluginType(*)()>(this->_loader.getSymbol("getType"));
            return getTypeFunc();
        }

        T *createInstance()
        {
            auto createInstanceFunc = reinterpret_cast<T*(*)()>(this->_loader.getSymbol("createInstance"));
            return createInstanceFunc();
        }

        void deleteInstance(T *instance)
        {
            auto deleteInstanceFunc = reinterpret_cast<void(*)(T *)>(this->_loader.getSymbol("deleteInstance"));
            deleteInstanceFunc(instance);
        }

    private:
        Utils::DLLoader _loader;
        T *_instance = nullptr;
    };
}
