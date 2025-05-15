# Name of the output program
NAME = raytracer

# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -Iinclude/Math  -Iinclude/RayTracer -Iinclude/Transformable/Camera  -Iinclude/Transformable/Primitives -Iinclude/Transformable/Light -Iinclude/Scene -I/opt/homebrew/include

# Source files
SRCS = src/main.cpp \
	src/Math/Point3D.cpp \
	src/Math/Vector3D.cpp \
	src/Transformable/Primitives/Sphere.cpp \
	src/Transformable/Camera/Camera.cpp \
	src/Transformable/Primitives/Plane.cpp \
	src/Transformable/Primitives/PrimitiveFactory.cpp \
	src/Scene/SceneBuilder.cpp \
	src/Scene/SceneDirector.cpp \
	src/Transformable/Primitives/Cylinder.cpp \
	src/Transformable/Primitives/Cone.cpp \
	src/Transformable/Primitives/Rotated.cpp

OBJS = $(SRCS:src/%.cpp=build/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME) -L/opt/homebrew/lib -lconfig++

build/%.o: src/%.cpp
	@mkdir -p $(dir $@) 
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -rf build/
	rm -rf output.ppm

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
