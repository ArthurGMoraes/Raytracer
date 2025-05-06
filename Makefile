# Name of the output program
NAME = raytracer

# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -Iinclude/Math  -Iinclude/RayTracer -I/opt/homebrew/include

# Source files
SRCS = src/main.cpp \
	src/Math/Point3D.cpp \
	src/Math/Vector3D.cpp \
	src/RayTracer/Sphere.cpp \
	src/RayTracer/Camera.cpp \
	src/RayTracer/Plane.cpp \
	src/RayTracer/PrimitiveFactory.cpp \
	src/RayTracer/SceneLoader.cpp \
	src/RayTracer/Cylinder.cpp \
	src/RayTracer/Cone.cpp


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
