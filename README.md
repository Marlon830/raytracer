# RayTracer Tek2

Membres du projet:
- marlon.pegahi@epitech.eu
- alexandre.bret@epitech.eu
- allan.leherpeux@epitech.eu

[Diagram de l'architecture](/doc/diagram/)

# Introduction

L'objectif de ce projet est de réaliser un programme qui effectue un rendu 3D sur une image en format `.ppm` en utilisant une technique de raycasting. Le programme va donc afficher dans le terminal ce qu'il faudrait mettre dans un fichier `.ppm` pour avoir l'image.

## Sommaire

- [Raytracer](#RayTracer)
- [Introduction](#Introduction)
- [Sommaire](#Sommaire)
- [Installation](#Installation)
- [Usage](#Usage)
- [Caméra](#Caméra)
- [Fichier de configuration](#FichierDeConfiguration)
- [ExemplesDocumentation](#ExemplesDocumentation)
- [Comment créer un plugin ?](#CréationDePlugin)

# Installation

Pour compiler le programme

```bash
make
```

Compilation plus rapide

```bash
make quick_compilation
```

# Usage

```
./raytracer <SCENE_FILE> [-g]

   SCENE_FILE: scene configuration
   -g : real time render with sfml
```

# Caméra

La caméra est aligné sur l'axe Y. Comme le montre le schéma ci-dessous, l'axe Z est donc la "hauteur" et l'axe Y la "profondeur".

![image](/doc/camera.png)

# FichierDeConfiguration

Ici est décrit un fichier de configuration simple pour savoir comment fonctionne la configuration du programme.

<details>
    <summary>afficher ...</summary>

```cpp
// Configuration de la scène
scene:
{
    // Résolution de l'image en pixels
    resolution = {width = 400; height = 400;};
    // Nombre de threads pour le rendu
    threads = 4;
};

// Configuration de la caméra
camera:
{
    // Position de la caméra
    origin = {x = 0; y = -2; z = 2;};
    // Champ de vision de la caméra en degrés
    fieldOfView = 90.0;
};

// Liste des primitives géométriques de la scène
primitives:
{
    // liste des sphères à afficher avec leur paramètres
    sphere = (
        {position = {x = 0; y = 1; z = 1;}; radius = 0.7; color = {r = 255; g = 221; b = 168; a = 1.0;};},
        {position = {x = 1; y = 1; z = 2;}; radius = 0.7; color = {r = 255; g = 221; b = 168; a = 1.0;};}
    );

    // liste des plans à afficher avec leur paramètres
    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = -1;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );
};

// Configuration des lumières de la scène
lights:
{
    // liste des lumières directionnelles de la scène avec leur paramètres
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );

    // liste des lumières ambiante de la scène avec leur paramètres
    ambient = (
        {intensity = 1;}
    );
};
```
</details>

# ExemplesDocumentation

## Liste des plugins disponibles

Plugins de primitives intégrés:
- [Sphere](#Sphere)
- [Plan](#Plan)
- [Cylindre](#Cylindre)
- [Cylindre-Limité](#Cylindre-Limité)
- [Cone](#Cone)
- [Cone-Limité](#Cone-Limité)
- [Obj](#Obj)

Plugins de lumières intégrés:
- [AmbientLight](#AmbientLight)
- [DirectionalLight](#DirectionalLight)
- [PointLight](#PointLight)
- [PhongReflection](#PhongReflection)

# Sphere

Voici l'exemple de 2 sphères avec une lumière directionnelle ainsi que son fichier de configuration.

![image](/doc/sphere.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
};

camera:
{
    origin = {x = 0; y = -2; z = 2;};
    fieldOfView = 90.0;
};

primitives:
{
    sphere = (
        {position = {x = -1; y = 1; z = 1;}; radius = 0.7; color = {r = 255; g = 0; b = 168; a = 1.0;};},
        {position = {x = 1; y = 1; z = 1;}; radius = 0.7; color = {r = 0; g = 221; b = 0; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );
};
```

</details>

# Plane

Voici l'exemple de 2 sphères avec une lumière directionnelle et un plan, ainsi que son fichier de configuration.

![image](/doc/plane.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
};

camera:
{
    origin = {x = 0; y = -2; z = 1;};
    fieldOfView = 90.0;
};

primitives:
{
    sphere = (
        {position = {x = -1; y = 1; z = 1;}; radius = 0.7; color = {r = 255; g = 0; b = 168; a = 1.0;};},
        {position = {x = 1; y = 1; z = 1;}; radius = 0.7; color = {r = 0; g = 221; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = 0;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );
};
```

</details>

# Cylindre

Voici l'exemple d'une sphère avec une lumière directionnelle et un cylindre non limité, ainsi que son fichier de configuration.

![image](/doc/cylinder.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
};

camera:
{
    origin = {x = 0; y = -2; z = 1;};
    fieldOfView = 90.0;
};

primitives:
{
    sphere = (
        {position = {x = 1; y = 1; z = 1;}; radius = 0.7; color = {r = 0; g = 221; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = 0;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );

    unlimited_cylinder = (
        {position = {x = -1; y = 0; z = 2;}; radius = 0.5; color = {r = 213; g = 186; b = 152; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );
};
```

</details>

# Cylindre Limité

Voici l'exemple d'une sphère avec une lumière directionnelle et un cylindre limité, ainsi que son fichier de configuration.

![image](/doc/limited_cylinder.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
};

camera:
{
    origin = {x = 0; y = -2; z = 1;};
    fieldOfView = 90.0;
};

primitives:
{
    sphere = (
        {position = {x = 1; y = 1; z = 1;}; radius = 0.7; color = {r = 0; g = 221; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = 0;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );

    cylinder = (
        {position = {x = -1; y = 0; z = 1;}; radius = 0.5; height = 3.0; color = {r = 213; g = 186; b = 152; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );
};
```

</details>

# Cone

Voici l'exemple d'un cone avec une lumière directionnelle, ainsi que son fichier de configuration.

![image](/doc/cone.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
    threads = 32;
};

camera:
{
    origin = {x = 0; y = -2; z = 2;};
    fieldOfView = 90;
};

primitives:
{
    unlimited_cone = (
        {top = {x = 0.5; y = 1; z = 1;}; radius = 0.1; color = {r = 255; g = 0; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = -1;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );
};
```

</details>

# Cone Limité

Voici l'exemple d'un cone limité avec une lumière directionnelle, ainsi que son fichier de configuration.

![image](/doc/limited_cone.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
    threads = 32;
};

camera:
{
    origin = {x = 0; y = -2; z = 2;};
    fieldOfView = 90;
};

primitives:
{
    cone = (
        {top = {x = 0.5; y = 1; z = 1;}; radius = 5; height = 20; color = {r = 255; g = 0; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = -1;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );
};
```

</details>

# Obj

![image](/doc/obj.png)

<details>
	<summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 1000; height = 1000;};
};

camera:
{
    origin = {x = 0; y = -2; z = 2;};
    fieldOfView = 90;
};

primitives:
{
    // Il faut préciser le chemin entier vers le fichier obj
    obj = (
        {position = {x = 0; y = 1; z = 3;}; filepath = "sphere.obj"; color = {r = 255; g = 0; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = -1;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );
    ambient = (
        {intensity = 1;}
    );
};
```

</details>

# AmbientLight

Voici l'exemple d'une sphère avec une lumière directionnelle et une lumière ambiante et un cylindre limité, ainsi que son fichier de configuration.
On voit qu'il n'y a plus de "vrai noir" grâce à la lumière ambiante.

![image](/doc/ambient_light.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
};

camera:
{
    origin = {x = 0; y = -2; z = 1;};
    fieldOfView = 90.0;
};

primitives:
{
    sphere = (
        {position = {x = 1; y = 1; z = 1;}; radius = 0.7; color = {r = 0; g = 221; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = 0;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );

    cylinder = (
        {position = {x = -1; y = 0; z = 1;}; radius = 0.5; height = 3.0; color = {r = 213; g = 186; b = 152; a = 1.0;};}
    );
};

lights:
{
    directional = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 0; g = 255; b = 0; a = 1.0;};}
    );

    ambient = (
        {intensity = 1;}
    );
};
```

</details>

# DirectionaltLight

Pour ce qui est de la lumière directionnelle, les exemples sont disponibles au niveau des exemples des [primitives](#Sphere)

# PointLight

Voici l'exemple d'une sphère avec une lumière point et un cylindre limité, ainsi que son fichier de configuration.

![image](/doc/point_light.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
};

camera:
{
    origin = {x = 0; y = -2; z = 1;};
    fieldOfView = 90.0;
};

primitives:
{
    sphere = (
        {position = {x = 1; y = 1; z = 1;}; radius = 0.7; color = {r = 0; g = 221; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = 0;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );

    cylinder = (
        {position = {x = -1; y = 0; z = 1;}; radius = 0.5; height = 3.0; color = {r = 213; g = 186; b = 152; a = 1.0;};}
    );
};

lights:
{
    point_light = (
        {position = {x = -1; y = -2; z = 3;}; color = {r = 255; g = 255; b = 255; a = 1.0;};}
    );
};
```

</details>

# PhongReflection

Voici l'exemple de 2 sphères avec une rélexion de phong, ainsi que son fichier de configuration.

![image](/doc/phong_reflection.png)

<details>
    <summary>afficher ...</summary>

```cpp
scene:
{
    resolution = {width = 400; height = 400;};
};

camera:
{
    origin = {x = 0; y = -2; z = 1;};
    fieldOfView = 90.0;
};

primitives:
{
    sphere = (
        {position = {x = 1; y = 1; z = 1;}; radius = 0.7; color = {r = 0; g = 221; b = 0; a = 1.0;};},
        {position = {x = -1; y = 1; z = 1;}; radius = 0.7; color = {r = 255; g = 221; b = 0; a = 1.0;};}
    );

    plane = (
        {normal = {x = 0; y = 0; z = 1;}; point = {x = 0; y = 0; z = 0;}; color = {r = 0; g = 0; b = 255; a = 1.0;};}
    );
};

lights:
{
    phong = (
        {direction = {x = -1; y = 1; z = -1;}; color = {r = 255; g = 255; b = 255; a = 1.0;}; shininess = 32.0; specDot = 2.0;}
    );
};
```

</details>

# CréationDePlugin

## Comment créer un plugin ?

Un plugin est une extension qui ajoute des fonctionnalités supplémentaires à notre application. Dans notre contexte, un plugin peut être une nouvelle primitive (comme un cylindre, une sphère, etc.), une nouvelle source de lumière, etc.

Chaque plugin est une bibliothèque partagée (`.so`) qui est chargée dynamiquement par l'application principale au démarrage. L'application principale utilise les interfaces définies dans le dossier `src/Interfaces/` pour interagir avec les plugins.

# Comment écrire un plugin ?

Prenons l'exemple de la création d'une primitive.

1. Créez un nouveau dossier dans le répertoire `plugins/Primitives/`. Le nom du dossier sera le nom de votre plugin.

2. Dans ce dossier, créez un fichier `.cpp` pour le code source de votre plugin. Vous pouvez utiliser le modèle de code suivant :

```cpp
#include "IPrimitive.hpp"

namespace RayTracer
{
    class MyPlugin : public IPrimitive
    {
    public:
        MyPlugin() { /* Initialisation du plugin */ }
        ~MyPlugin() { /* Nettoyage du plugin */ }

        // Implémentez ici toutes les méthodes requises par l'interface IPrimitive
        void parse(libconfig::Setting &primitiveSetting) override;
        bool hits(Ray ray, bool isCam) override;
        Math::Vector3D getNormal(Math::Point3D point) const override;
        Math::Point3D getIntersection() const override;
        Math::Color getColor() const override;
    };

    extern "C"
    {
        std::string getName()
        {
            return "my_plugin";
        }

        PluginType getType()
        {
            return PluginType::PRIMITIVE;
        }

        IPrimitive *createInstance()
        {
            return new MyPlugin();
        }

        void deleteInstance(IPrimitive *primitive)
        {
            delete primitive;
        }
    }
}
```

Dans les méthodes `getNormal` et `hits`, implémentez les fonctions nécessaires au bon calcul de normal et d'intersection avec votre primitives, en utilisant les bonnes formules, le reste s'imbriquera tout seul et vous pourrez utiliser votre plugin dans le fichier de configuration en `.cfg` avec les bons paramètres.

Pour le parsing, et donc la récupération des valeurs des variables, cela se fera dans la méthodes `parse`. Nous vous invitons à lire la documentation de [libconfig++](https://hyperrealm.github.io/libconfig/libconfig_manual.html) pour savoir comment parser votre primitive.

3. Créer un fichier `Makefile` pour compiler votre plugin en tant que bibliothèque partagée. N'hésitez pas à regarder les [Makefiles des plugins déjà disponibles](/plugins/Primitives/) dans le projet de base.

4. Et voilà ! Vous avez créez votre propre plugin !
