/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** PluginFactory.hpp
*/

#pragma once

#include "PluginLoader.hpp"
#include "DirectoryTool.hpp"
#include <map>
#include <memory>

namespace Factory
{
    template <RayTracer::PluginType T>
    class PluginFactory
    {
    public:
        PluginFactory()
        {
            const std::string libPath("./plugins/");
            DirectoryTool dir(libPath);
            std::string filename;

            while ((filename = dir.get()) != "")
            {
                if (filename.find(".so") != std::string::npos && filename.find("raytracer") != std::string::npos)
                {
                    std::shared_ptr<RayTracer::PluginLoader<RayTracer::IPlugin>> loader = std::make_shared<RayTracer::PluginLoader<RayTracer::IPlugin>>(libPath + filename);
                    if (T == RayTracer::PluginType::ALL_PLUGIN)
                        this->_plugins[loader->getPluginName()] = loader;
                    else if (loader->getPluginType() == T)
                        this->_plugins[loader->getPluginName()] = loader;
                }
            }
        }

        ~PluginFactory() = default;

        RayTracer::IPlugin *createInstance(const std::string name)
        {
            if (this->_plugins.find(name) == this->_plugins.end())
                return nullptr;
            return this->_plugins[name]->createInstance();
        }

        std::map<std::string, std::shared_ptr<RayTracer::PluginLoader<RayTracer::IPlugin>>> getPlugins() const
        {
            return this->_plugins;
        }

    private:
        std::map<std::string, std::shared_ptr<RayTracer::PluginLoader<RayTracer::IPlugin>>> _plugins;
    };
}
