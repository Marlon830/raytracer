/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Obj.hpp
*/
#pragma once

#include "IPrimitive.hpp"
#include <vector>
#include <array>
#include <algorithm>

namespace RayTracer
{

    struct FacePoint
    {
        int vertexIndex;
        int textureIndex;
        int normalIndex;
    };

    class Obj : public IPrimitive
    {
    public:
        Obj(const Math::Point3D &center = Math::Point3D(0, 0, 0), std::string filepath = "");
        Obj(const Math::Point3D &center = Math::Point3D(0, 0, 0), std::string filepath = "", Math::Color color = Math::Color(255, 0, 0));
        Obj(const Math::Point3D &center, std::string filepath, Math::Color color, Math::Point3D intersection, std::vector<Math::Point3D> vertices, std::vector<Math::Point3D> textures, std::vector<Math::Vector3D> normals, std::vector<std::vector<FacePoint>> faces);
        ~Obj() = default;

        bool hits(Ray ray, bool isCam) override;
        Math::Vector3D getNormal(Math::Point3D point) const override;
        void parse(libconfig::Setting &ObjSetting) override;

        int findClosestFace(Math::Point3D point) const;
        void computeBarycentricCoordinates(Math::Point3D point, const std::vector<FacePoint>& face, double& u, double& v, double& w) const;
        void objParser(std::string filepath);

        Math::Point3D getIntersection() const override;
        Math::Color getColor() const override;
        IPrimitive *clone() const override;
    private:
        Math::Point3D _center;
        Math::Color _color;
        std::string _filepath;
        Math::Point3D _intersection;
        std::vector<Math::Point3D> _vertices;
        std::vector<Math::Point3D> _textures;
        std::vector<Math::Vector3D> _normals;
        std::vector<std::vector<FacePoint>> _faces;
    };
}
