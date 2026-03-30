/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** Obj.cpp
*/

#include "Obj.hpp"
#include "PluginLoader.hpp"
#include <cmath>
#include <iostream>
#include <fstream>
#include <sstream>

RayTracer::Obj::Obj(const Math::Point3D &center, std::string filepath)
    : _center(center), _filepath(filepath)
{
    this->_color = Math::Color(255, 0, 0);
}

RayTracer::Obj::Obj(const Math::Point3D &center, std::string filepath, Math::Color color)
    : _center(center), _color(color), _filepath(filepath)
{
}

RayTracer::Obj::Obj(const Math::Point3D &center, std::string filepath, Math::Color color, Math::Point3D intersection, std::vector<Math::Point3D> vertices, std::vector<Math::Point3D> textures, std::vector<Math::Vector3D> normals, std::vector<std::vector<FacePoint>> faces)
    : _center(center), _color(color), _filepath(filepath), _intersection(intersection), _vertices(vertices), _textures(textures), _normals(normals), _faces(faces)
{
}

int RayTracer::Obj::findClosestFace(Math::Point3D point) const
{
    int closestFaceIndex = -1;
    double minDistance = std::numeric_limits<double>::max();

    for (size_t i = 0; i < _faces.size(); i++)
    {
        // Calculer le centre de la face
        Math::Point3D faceCenter = (_vertices[_faces[i][0].vertexIndex] +
                                    _vertices[_faces[i][1].vertexIndex] +
                                    _vertices[_faces[i][2].vertexIndex]) / 3.0;

        // Calculer la distance entre le point et le centre de la face
        double distance = (faceCenter - point).length();

        // Si la distance est plus petite que la distance minimale actuelle, mettre à jour la distance minimale et l'index de la face la plus proche
        if (distance < minDistance)
        {
            minDistance = distance;
            closestFaceIndex = i;
        }
    }

    return closestFaceIndex;
}

void RayTracer::Obj::computeBarycentricCoordinates(Math::Point3D point, const std::vector<FacePoint>& face, double& u, double& v, double& w) const
{
    // Obtenir les sommets du triangle
    Math::Point3D v0 = _vertices[face[0].vertexIndex];
    Math::Point3D v1 = _vertices[face[1].vertexIndex];
    Math::Point3D v2 = _vertices[face[2].vertexIndex];

    // Calculer les vecteurs du triangle
    Math::Vector3D v0v1 = v1 - v0;
    Math::Vector3D v0v2 = v2 - v0;

    // Calculer la normale du triangle
    Math::Vector3D normal = v0v1.cross(v0v2);
    normal.normalize();

    // Projeter le point sur le plan du triangle
    Math::Vector3D v0point = point - v0;
    double distance = v0point.dot(normal);
    Math::Point3D projectedPoint = point - normal * distance;

    // Calculer les vecteurs du triangle avec le point projeté
    Math::Vector3D v0p = projectedPoint - v0;

    // Calculer les coordonnées barycentriques
    double d00 = v0v1.dot(v0v1);
    double d01 = v0v1.dot(v0v2);
    double d11 = v0v2.dot(v0v2);
    double d20 = v0p.dot(v0v1);
    double d21 = v0p.dot(v0v2);

    double denom = d00 * d11 - d01 * d01;

    v = (d11 * d20 - d01 * d21) / denom;
    w = (d00 * d21 - d01 * d20) / denom;
    u = 1.0 - v - w;
}

Math::Vector3D RayTracer::Obj::getNormal(Math::Point3D point) const
{
    // Trouver la face la plus proche du point
    int faceIndex = findClosestFace(point);

    // Calculer les coordonnées barycentriques du point dans la face
    double u, v, w;
    computeBarycentricCoordinates(point, _faces[faceIndex], u, v, w);

    // Interpoler les normales des sommets de la face en utilisant les coordonnées barycentriques
    Math::Vector3D normal = _normals[_faces[faceIndex][0].normalIndex] * u +
                            _normals[_faces[faceIndex][1].normalIndex] * v +
                            _normals[_faces[faceIndex][2].normalIndex] * w;

    // Normaliser le vecteur normal
    normal.normalize();

    return normal;
}

void RayTracer::Obj::parse(libconfig::Setting &ObjSetting)
{
    libconfig::Setting &positionData = ObjSetting["position"];
    std::string filepath = ObjSetting["filepath"];
    libconfig::Setting &colorData = ObjSetting["color"];
    Math::Point3D position(0, 0, 0);


    if (positionData["x"].getType() == libconfig::Setting::Type::TypeInt)
        position.x = (int) positionData["x"];
    else if (positionData["x"].getType() == libconfig::Setting::Type::TypeFloat)
        position.x = (double) positionData["x"];
    if (positionData["y"].getType() == libconfig::Setting::Type::TypeInt)
        position.y = (int) positionData["y"];
    else if (positionData["y"].getType() == libconfig::Setting::Type::TypeFloat)
        position.y = (double) positionData["y"];
    if (positionData["z"].getType() == libconfig::Setting::Type::TypeInt)
        position.z = (int) positionData["z"];
    else if (positionData["z"].getType() == libconfig::Setting::Type::TypeFloat)
        position.z = (double) positionData["z"];
    Math::Color color((int) colorData["r"], (int) colorData["g"], (int) colorData["b"], (double) colorData["a"]);


    this->_center = position;
    this->_filepath = filepath;
    this->_color = color;
    this->objParser(filepath);
}

void RayTracer::Obj::objParser(std::string filepath)
{
    std::ifstream objFile(filepath);

    if (!objFile.is_open())
    {
        std::cerr << "Could not open file: " << filepath << std::endl;
        return;
    }

    std::string line;
    while (std::getline(objFile, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v")
        {
            Math::Point3D vertex;
            iss >> vertex.x >> vertex.y >> vertex.z;
            _vertices.push_back(vertex);
        }

        if (prefix == "vt")
        {
            Math::Point3D texture;
            iss >> texture.x >> texture.y;
            texture.z = 0;
            _textures.push_back(texture);
        }

        if (prefix == "vn")
        {
            Math::Vector3D normal;
            iss >> normal.x >> normal.y >> normal.z;
            _normals.push_back(normal);
        }

        else if (prefix == "f")
        {
            std::vector<FacePoint> face;
            std::string vertexData;
            while (iss >> vertexData)
            {
                std::istringstream vertexDataStream(vertexData);
                FacePoint facePoint;
                std::string index;
                int i = 0;
                while (std::getline(vertexDataStream, index, '/'))
                {
                    int idx = std::stoi(index) - 1; // Les indices dans les fichiers .obj commencent à 1
                    if (i == 0)
                        facePoint.vertexIndex = idx;
                    else if (i == 1)
                        facePoint.textureIndex = idx;
                    else if (i == 2)
                        facePoint.normalIndex = idx;
                    i++;
                }
                face.push_back(facePoint);
            }
            _faces.push_back(face);
        }
    }

    objFile.close();
}

bool RayTracer::Obj::hits(RayTracer::Ray ray, [[maybe_unused]]bool isCam)
{
    for (auto& face : _faces)
    {
        // Loop through each triangle in the face
        for (size_t i = 0; i < face.size() - 2; i++)
        {
            // Create a copy of the current triangle
            std::array<Math::Point3D, 3> triangle;
            for (int j = 0; j < 3; ++j)
            {
                triangle[j] = _vertices[face[i + j].vertexIndex] + _center;
            }

            Math::Vector3D edge1 = triangle[1] - triangle[0];
            Math::Vector3D edge2 = triangle[2] - triangle[0];

            Math::Vector3D normal = edge1.cross(edge2);

            // If the cross product points in the wrong direction, reverse the order of vertices
            if (normal.dot(ray.direction) > 0) {
                std::swap(triangle[1], triangle[2]);
                normal = Math::Vector3D(0, 0, 0) - normal;
            }

            Math::Vector3D h = ray.direction.cross(edge2);
            double a = edge1.dot(h);

            if (a > -0.00001 && a < 0.00001)
                continue;    // Ray is parallel to the triangle.

            double f = 1.0 / a;
            Math::Vector3D s = ray.origin - triangle[0];
            double u = f * s.dot(h);

            if (u < 0.0 || u > 1.0)
                continue;

            Math::Vector3D q = s.cross(edge1);
            double v = f * ray.direction.dot(q);

            if (v < 0.0 || u + v > 1.0)
                continue;

            // At this point, we can say that the ray intersects the triangle.
            double t = f * edge2.dot(q);
            if (t > 0.00001) // Intersection occurs in front of the ray.
            {
                this->_intersection = ray.origin + ray.direction * t;
                return true;
            }
        }
    }

    return false; // No intersection found.
}

Math::Point3D RayTracer::Obj::getIntersection() const
{
    return this->_intersection;
}

Math::Color RayTracer::Obj::getColor() const
{
   return this->_color;
}

RayTracer::IPrimitive *RayTracer::Obj::clone() const
{
    return new Obj(this->_center, this->_filepath, this->_color, this->_intersection, this->_vertices, this->_textures, this->_normals, this->_faces);
}

extern "C"
{
    std::string getName()
    {
        return "obj";
    }

    RayTracer::PluginType getType()
    {
        return RayTracer::PluginType::PRIMITIVE;
    }

    RayTracer::IPrimitive *createInstance()
    {
        return new RayTracer::Obj(Math::Point3D(0, 0, 0), "", Math::Color(255, 0, 0));
    }

    void deleteInstance(RayTracer::IPrimitive *primitive)
    {
        delete primitive;
    }
}
