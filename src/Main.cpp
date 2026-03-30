/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Main.cpp
*/

#include "Parser.hpp"

#include <iostream>

int main(int argc, char *argv[])
{
    try {
        const RayTracer::PluginType pluginType = RayTracer::PluginType::ALL_PLUGIN;
        Factory::PluginFactory<pluginType> pluginFactory;
        Parser::Parser<pluginType> parser(&pluginFactory);
        if (argc == 1)
            throw std::invalid_argument("Usage: ./raytracer <SCENE_FILE>.cfg [-g]\n\t-g: real time render with sfml");
        std::shared_ptr<RayTracer::Scene> scene = parser.parse(argv[1]);
        if (argc == 3 && std::string(argv[2]) == "-g")
            scene->renderSFML();
        else
            scene->render();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 84;
    }
    return 0;
}
