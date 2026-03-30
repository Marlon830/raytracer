##
## EPITECH PROJECT, 2024
## B-OOP-400-MPL-4-1-tekspice-marlon.pegahi
## File description:
## Makefile
##

SRC = src/Main.cpp \
	src/Math/Point3D/Point3D.cpp \
	src/Math/Rectangle3D/Rectangle3D.cpp \
	src/Math/Vector3D/Vector3D.cpp \
	src/Math/Color/Color.cpp \
	src/RayTracer/Camera/Camera.cpp \
	src/Utils/DLLoader/DLLoader.cpp \
	src/RayTracer/Scene/Scene.cpp \
	src/Utils/DirectoryTool/DirectoryTool.cpp \

OBJ = $(SRC:.cpp=.o)

CXXFLAGS = -std=c++20 -rdynamic -W -Wall -Wextra -Werror \
	-I./src/Interfaces \
	-I./src/Math/Point3D \
	-I./src/Math/Rectangle3D \
	-I./src/Math/Vector3D \
	-I./src/Math/Color \
	-I./src/RayTracer/Camera \
	-I./src/RayTracer/Ray \
	-I./src/RayTracer/PluginLoader \
	-I./src/Utils/DLLoader \
	-I./src/Parser \
	-I./src/RayTracer/Scene \
	-I./src/Builder/SceneBuilder \
	-I./src/Factory/PluginFactory \
	-I./src/Utils/DirectoryTool \

LDFLAGS = -lconfig++ -lsfml-graphics -lsfml-window -lsfml-system

TARGET = raytracer

all: build_plugins $(TARGET)

$(TARGET): $(OBJ)
	g++ -rdynamic -o $(TARGET) $(OBJ) $(LDFLAGS)

clean:
	$(RM) $(OBJ)
	$(RM) *.gcno
	$(RM) *.gcda
	make clean -C ./plugins

fclean: clean
	$(RM) $(TARGET)
	$(RM) unit_tests
	make fclean -C ./plugins

re: fclean all

build_plugins:
	make -C ./plugins

tests_run:
	g++ -o unit_tests $(SRC_TESTS) -I./src/Interface -I./src/Parser --coverage -lcriterion
	./unit_tests

functional_tests_run:
	python3 tests/functional_tests.py $(TARGET)

gcovr_tests_run: tests_run
	gcovr . --exclude tests/
	gcovr . --branches --exclude tests/

quick_compilation:
	make fclean && make all -j16
