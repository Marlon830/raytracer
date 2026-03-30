/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Parser.hpp
*/

#pragma once

#include "PluginLoader.hpp"
#include "IPrimitive.hpp"
#include "Scene.hpp"
#include "Color.hpp"
#include <iostream>
#include <libconfig.h++>
#include <exception>
#include "SceneBuilder.hpp"
#include "PluginFactory.hpp"
#include <memory>

namespace Parser
{
    template <RayTracer::PluginType T>
    class Parser
    {
    public:
        Parser() = default;
        ~Parser() = default;
        Parser(Factory::PluginFactory<T> *pluginFactory)
            : _pluginFactory(pluginFactory) {};

        class ParserException : public std::exception
        {
        public:
            enum ErrorType
            {
                NO_ERROR,
                FILE_NOT_READABLE,
                FILE_NOT_VALID
            };

            ParserException(ErrorType error) : _error(error){};
            ParserException(ErrorType error, std::string message) : _error(error), _message(message){};

            const char *what() const noexcept override
            {
                switch (_error)
                {
                case FILE_NOT_READABLE:
                    return "File not readable";
                case FILE_NOT_VALID:
                    return _message != "" ? _message.c_str() : "File not valid";
                case NO_ERROR:
                    return "No error";
                default:
                    return "Unknown error";
                }
            }

        private:
            ErrorType _error = NO_ERROR;
            std::string _message = "";
        };

        std::shared_ptr<RayTracer::Scene> parse(std::string fileToParse)
        {
            libconfig::Config cfg;
            Builder::SceneBuilder sceneBuilder(this->_pluginFactory);

            try
            {
                cfg.readFile(fileToParse.c_str());
            }
            catch (const libconfig::FileIOException &fioex)
            {
                throw ParserException(ParserException::FILE_NOT_READABLE);
            }
            catch (const libconfig::ParseException &pex)
            {
                std::string error = "Parse error at " + std::to_string(pex.getLine()) + ": " + pex.getError();
                throw ParserException(ParserException::FILE_NOT_VALID, error);
            }

            if (cfg.exists("scene"))
            {
                libconfig::Setting &sceneSetting = cfg.lookup("scene");
                sceneBuilder.buildSceneConfig(sceneSetting);
            }
            if (cfg.exists("camera"))
            {
                libconfig::Setting &cameraSetting = cfg.lookup("camera");
                sceneBuilder.buildSceneCamera(cameraSetting);
            }
            if (cfg.exists("primitives"))
            {
                libconfig::Setting &primitivesSetting = cfg.lookup("primitives");
                sceneBuilder.buildScenePrimitives(primitivesSetting);
            }
            if (cfg.exists("lights"))
            {
                libconfig::Setting &lightsSetting = cfg.lookup("lights");
                sceneBuilder.buildSceneLights(lightsSetting);
            }
            return sceneBuilder.getResult();
        }

    private:
        Factory::PluginFactory<T> *_pluginFactory;
    };
}
