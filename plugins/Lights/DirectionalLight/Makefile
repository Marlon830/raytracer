##
## EPITECH PROJECT, 2023
## B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
## File description:
## Makefile
##

LIB = ../../raytracer_directional.so

SRC = ./DirectionalLight.cpp

OBJ = $(SRC:.cpp=.o)

CXXFLAGS = -std=c++20 -fPIC -W -Wall -Wextra -Werror \
	-I./. \
	-I./../../../src/Interfaces/ \
	-I./../../../src/Math/Point3D/ \
	-I./../../../src/Math/Vector3D/ \
	-I./../../../src/Math/Color/ \
	-I./../../../src/RayTracer/Ray/ \
	-I./../../../src/RayTracer/PluginLoader/ \
	-I./../../../src/Utils/DLLoader/ \

all: $(OBJ)
	g++ -shared -fPIC -o $(LIB) $(OBJ)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(LIB)

re: fclean all
