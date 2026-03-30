/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** SceneBuilder.hpp
*/

#pragma once

#include "Scene.hpp"
#include "PluginFactory.hpp"
#include <memory>
#include "Parser.hpp"

namespace Builder
{
    template <RayTracer::PluginType T>
    class SceneBuilder
    {
    public:
        class SceneBuilderException : public std::exception
        {
        public:
            enum ErrorType
            {
                NO_ERROR,
                FILE_NOT_VALID
            };

            SceneBuilderException(ErrorType error) : _error(error){};
            SceneBuilderException(ErrorType error, std::string message) : _error(error), _message(message){};

            const char *what() const noexcept override
            {
                switch (_error)
                {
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

        SceneBuilder() = default;
        ~SceneBuilder() = default;
        SceneBuilder(Factory::PluginFactory<T> *pluginFactory) : _pluginFactory(pluginFactory)
        {
            this->_scene = std::make_shared<RayTracer::Scene>();
        };

        void reset()
        {
            this->_scene.reset();
        }

        void buildSceneConfig(const libconfig::Setting &config)
        {
            try
            {
                if (config.exists("resolution"))
                {
                    libconfig::Setting &resolutionData = config["resolution"];
                    this->_scene->setResolution((int)resolutionData["width"], (int)resolutionData["height"]);
                }
                if (config.exists("threads"))
                {
                    int threads = (int)config["threads"];
                    if (threads <= 0 || threads > 32)
                        throw SceneBuilderException(SceneBuilderException::ErrorType::FILE_NOT_VALID, "Threads number must be greater than 0 and lower or equal than 32");
                    this->_scene->setNbThreads(threads);
                }
                if (config.exists("background"))
                {
                    libconfig::Setting &backgroundData = config["background"];
                    Math::Vector3D background((int)backgroundData["r"], (int)backgroundData["g"], (int)backgroundData["b"]);
                    this->_scene->setBackgroundColor(background);
                }
            }
            catch (const libconfig::SettingNotFoundException &e)
            {
                throw SceneBuilderException(SceneBuilderException::ErrorType::FILE_NOT_VALID, "Scene not found");
            }
        }

        void buildScenePrimitives(const libconfig::Setting &primitives)
        {
            try
            {
                for (int i = 0; i < primitives.getLength(); i++)
                {
                    libconfig::Setting &primitiveSetting = primitives[i];
                    for (int j = 0; j < primitiveSetting.getLength(); j++)
                    {
                        libconfig::Setting &sphereSetting = primitiveSetting[j];
                        RayTracer::IPlugin *primitive = this->_pluginFactory->createInstance(std::string(primitiveSetting.getName()));
                        if (primitive == nullptr) {
                            continue;
                        }
                        primitive->parse(sphereSetting);
                        this->_scene->addPrimitive(dynamic_cast<RayTracer::IPrimitive *>(primitive));
                    }
                }
            }
            catch (const libconfig::SettingNotFoundException &e)
            {
                std::string error = "Primitives Parse error: " + std::string(e.getPath());
                throw SceneBuilderException(SceneBuilderException::ErrorType::FILE_NOT_VALID, error);
            }
        }

        void buildSceneLights(const libconfig::Setting &lights)
        {
            try
            {
                for (int i = 0; i < lights.getLength(); i++)
                {
                    libconfig::Setting &lightsSetting = lights[i];
                    for (int j = 0; j < lightsSetting.getLength(); j++)
                    {
                        libconfig::Setting &lightSetting = lightsSetting[j];
                        RayTracer::IPlugin *light = this->_pluginFactory->createInstance(std::string(lightsSetting.getName()));
                        if (light == nullptr)
                            continue;
                        light->parse(lightSetting);
                        this->_scene->addLight(dynamic_cast<RayTracer::ILight *>(light));
                    }
                }
            }
            catch (const libconfig::SettingNotFoundException &e)
            {
                std::string error = "Primitives Parse error: " + std::string(e.getPath());
                throw SceneBuilderException(SceneBuilderException::ErrorType::FILE_NOT_VALID, error);
            }
        }

        void buildSceneCamera(const libconfig::Setting &camera)
        {
            try
            {
                RayTracer::Camera cam;
                double fov = 90.0;
                if (camera.exists("origin"))
                {
                    libconfig::Setting &originData = camera["origin"];
                    Math::Point3D origin((int)originData["x"], (int)originData["y"], (int)originData["z"]);
                    cam.setOrigin(origin);
                }
                if (camera.exists("fieldOfView"))
                {
                    if (camera["fieldOfView"].getType() == libconfig::Setting::Type::TypeInt)
                        fov = (int)camera["fieldOfView"];
                    else if (camera["fieldOfView"].getType() == libconfig::Setting::Type::TypeFloat)
                        fov = (double)camera["fieldOfView"];
                }
                if (camera.exists("rectangleOrigin") && camera.exists("rectangleBottomSide") && camera.exists("rectangleLeftSide"))
                {
                    libconfig::Setting &rectangleOrigin = camera["rectangleOrigin"];
                    libconfig::Setting &rectangleBottomSide = camera["rectangleBottomSide"];
                    libconfig::Setting &rectangleLeftSide = camera["rectangleLeftSide"];

                    Math::Point3D origin((int)rectangleOrigin["x"], (int)rectangleOrigin["y"], (int)rectangleOrigin["z"]);
                    Math::Vector3D bottomSide((int)rectangleBottomSide["x"], (int)rectangleBottomSide["y"], (int)rectangleBottomSide["z"]);
                    Math::Vector3D leftSide((int)rectangleLeftSide["x"], (int)rectangleLeftSide["y"], (int)rectangleLeftSide["z"]);
                    cam.setScreen(origin, bottomSide, leftSide, fov);
                } else {
                    cam.setScreen(Math::Point3D(-1, -1, 1), Math::Vector3D(2, 0, 0), Math::Vector3D(0, 0, -2), fov);
                }
                this->_scene->setCamera(cam);
            }
            catch (const libconfig::SettingNotFoundException &e)
            {
                throw SceneBuilderException(SceneBuilderException::ErrorType::FILE_NOT_VALID, "Camera not found");
            }
        }

        std::shared_ptr<RayTracer::Scene> getResult() const
        {
            return this->_scene;
        }

    private:
        std::shared_ptr<RayTracer::Scene> _scene;
        Factory::PluginFactory<T> *_pluginFactory;
    };
}
