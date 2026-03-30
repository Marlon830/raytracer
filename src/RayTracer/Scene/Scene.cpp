/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Scene.cpp
*/

#include "Scene.hpp"
#include <future>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

namespace RayTracer
{
    Scene::Scene()
    {
        this->_resWidth = 1000;
        this->_resHeight = 1000;
        this->_closestPrimitive = nullptr;
        this->_backgroundColor = Math::Vector3D(100, 100, 100);
        this->_cam = RayTracer::Camera();
    }

    Scene::~Scene()
    {
        for (auto prim : this->_primitives) {
            delete prim;
        }
        for (auto light : this->_lights) {
            delete light;
        }
    }

    void Scene::addPrimitive(IPrimitive *primitive)
    {
        this->_primitives.push_back(primitive);
    }

    void Scene::addLight(ILight *light)
    {
        this->_lights.push_back(light);
    }

    void Scene::setCamera(Camera cam)
    {
        this->_cam = cam;
    }

    Camera Scene::getCamera() const
    {
        return this->_cam;
    }

    void Scene::setResolution(int resWidth, int resHeight)
    {
        this->_resWidth = resWidth;
        this->_resHeight = resHeight;
    }

    void Scene::setBackgroundColor(Math::Vector3D color)
    {
        this->_backgroundColor = color;
    }

    void Scene::setNbThreads(int nbThreads)
    {
        this->_nbThreads = nbThreads;
    }

    std::pair<std::string, int> Scene::renderThread(int heightStart, int heightEnd, int displayPos)
    {
        std::vector<IPrimitive *> primitivesCopy;
        for (auto prim : this->_primitives) {
            primitivesCopy.push_back(prim->clone());
        }
        std::string pixelsList;
        for (int y = heightStart; y < heightEnd; y++) {
            for (int x = 0; x < this->_resWidth; x++) {
                double u = x / (float) this->_resWidth;
                double v = y / (float) this->_resHeight;
                RayTracer::Ray r = this->_cam.ray(u, v);

                Math::Color color(0, 0, 0, 1);

                IPrimitive *closestPrimitive = nullptr;

                for (auto prim : primitivesCopy) {
                    if (prim->hits(r, true)) {
                        if (closestPrimitive == nullptr) {
                            closestPrimitive = prim;
                        } else {
                            if (prim->getIntersection().distance(this->_cam.getOrigin()) < closestPrimitive->getIntersection().distance(this->_cam.getOrigin())) {
                                closestPrimitive = prim;
                            }
                        }
                    }
                }
                if (closestPrimitive != nullptr) {
                    color = closestPrimitive->getColor();
                    Math::Color finalColor(0, 0, 0, 1);
                    for (auto light : this->_lights) {
                        Math::Color temp;
                        temp = light->getColor(closestPrimitive->getNormal(closestPrimitive->getIntersection()), color, closestPrimitive->getIntersection(), this->_cam.getOrigin(), primitivesCopy);
                        finalColor = finalColor + temp;
                        finalColor.clamp(0, 255);
                    }
                    pixelsList += std::to_string((int)(finalColor.r * finalColor.a)) + " " + std::to_string((int)(finalColor.g * finalColor.a)) + " " + std::to_string((int)(finalColor.b * finalColor.a)) + "\n";
                } else {
                    pixelsList += std::to_string((int)this->_backgroundColor.x) + " " + std::to_string((int)this->_backgroundColor.y) + " " + std::to_string((int)this->_backgroundColor.z) + "\n";
                }
            }
        }
        for (auto prim : primitivesCopy) {
            delete prim;
        }
        return std::make_pair(std::move(pixelsList), displayPos);
    }

    void Scene::render()
    {
        std::vector<std::future<std::pair<std::string, int>>> futures;
        std::vector<std::pair<std::string, int>> displays;

        for (int i = 0; i < this->_nbThreads; i++) {
            int heightStart = i * (this->_resHeight / this->_nbThreads);
            int heightEnd = (i + 1) * (this->_resHeight / this->_nbThreads);
            futures.push_back(std::async(&Scene::renderThread, this, heightStart, heightEnd, i));
        }

        for (auto &future : futures) {
            displays.push_back(future.get());
        }

        std::cout << "P3" << std::endl << this->_resWidth << " " << this->_resHeight << std::endl << "255" << std::endl;
        std::sort(displays.begin(), displays.end(), [](std::pair<std::string, int> a, std::pair<std::string, int> b) {
            return a.second < b.second;
        });
        for (auto &display : displays) {
            std::cout << display.first;
        }
    }

    void Scene::renderSFML()
    {
        sf::RenderWindow window(sf::VideoMode(this->_resWidth, this->_resHeight), "RayTracer");
        sf::Event event;

        window.setFramerateLimit(60);
        for (int y = 0; y < this->_resHeight; y++) {
            for (int x = 0; x < this->_resWidth; x++) {
                double u = x / (float) this->_resWidth;
                double v = y / (float) this->_resHeight;
                RayTracer::Ray r = this->_cam.ray(u, v);

                Math::Color color(0, 0, 0, 1);

                this->_closestPrimitive = nullptr;

                for (auto prim : this->_primitives) {
                    if (prim->hits(r, true)) {
                        if (this->_closestPrimitive == nullptr) {
                            this->_closestPrimitive = prim;
                        } else {
                            if (prim->getIntersection().distance(this->_cam.getOrigin()) < this->_closestPrimitive->getIntersection().distance(this->_cam.getOrigin())) {
                                this->_closestPrimitive = prim;
                            }
                        }
                    }
                }
                if (this->_closestPrimitive != nullptr) {
                    color = this->_closestPrimitive->getColor();
                    Math::Color finalColor(0, 0, 0, 1);
                    for (auto light : this->_lights) {
                        Math::Color temp;
                        temp = light->getColor(this->_closestPrimitive->getNormal(this->_closestPrimitive->getIntersection()), color, this->_closestPrimitive->getIntersection(), this->_cam.getOrigin(), this->_primitives);
                        finalColor = finalColor + temp;
                        finalColor.clamp(0, 255);
                    }
                    sf::RectangleShape pixel(sf::Vector2f(1, 1));
                    pixel.setPosition(x, y);
                    pixel.setFillColor(sf::Color(finalColor.r * finalColor.a, finalColor.g * finalColor.a, finalColor.b * finalColor.a));
                    window.draw(pixel);
                } else {
                    sf::RectangleShape pixel(sf::Vector2f(1, 1));
                    pixel.setPosition(x, y);
                    pixel.setFillColor(sf::Color(this->_backgroundColor.x, this->_backgroundColor.y, this->_backgroundColor.z));
                    window.draw(pixel);
                }
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                        window.close();
                    }
                    if (event.type == sf::Event::Closed) {
                        window.close();
                    }
                }
                if (!(window.isOpen()))
                    return;
                window.display();
            }
        }
        while (window.isOpen()) {
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
            }
        }
    }

    std::vector<IPrimitive *> Scene::getPrimitives() const
    {
        return this->_primitives;
    }

    std::vector<ILight *> Scene::getLights() const
    {
        return this->_lights;
    }
}
