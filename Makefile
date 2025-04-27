# Name of the output program
NAME = raytracer

# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -Iinclude/Math  -Iinclude/RayTracer 

# Source files
SRCS = src/main.cpp \
	src/Math/Point3D.cpp \
	src/Math/Vector3D.cpp \
	src/RayTracer/Sphere.cpp \
	src/RayTracer/Camera.cpp \
	src/RayTracer/Plane.cpp


# Object files -> put .o in build/
OBJS = $(SRCS:src/%.cpp=build/%.o)

# Rules
all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

# Rule for building object files inside build/
build/%.o: src/%.cpp
	@mkdir -p $(dir $@) 
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -rf build/

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
