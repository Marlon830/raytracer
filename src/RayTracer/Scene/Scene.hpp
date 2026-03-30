/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Scene.hpp
*/

#pragma once

#include "Camera.hpp"
#include "IPrimitive.hpp"
#include "ILight.hpp"
#include "PluginLoader.hpp"
#include <vector>
#include <map>

namespace RayTracer
{
    class Scene
    {
    public:
        Scene();
        ~Scene();

        void addPrimitive(IPrimitive *primitive);
        void addLight(ILight *light);

        void setCamera(Camera cam);
        Camera getCamera() const;
        
        void setResolution(int resWidth, int resHeight);

        void setBackgroundColor(Math::Vector3D color);

        void setNbThreads(int nbThreads);

        std::pair<std::string, int> renderThread(int heightStart, int heightEnd, int displayPos);
        
        void render();
        void renderSFML();

        std::vector<IPrimitive *> getPrimitives() const;
        std::vector<ILight *> getLights() const;

    private:
        std::vector<IPrimitive *> _primitives;
        std::vector<ILight *> _lights;
        IPrimitive *_closestPrimitive;
        Camera _cam;
        int _resWidth;
        int _resHeight;
        Math::Vector3D _backgroundColor;
        int _nbThreads = 1;
    };
}
