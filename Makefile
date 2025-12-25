CPP = g++
EXE = imptech
LIBS = -lglfw -lGL -lm -lpthread -ldl -lrt -lX11
FLAGS = -std=c++17 -Wall
DEPS = deps/glad33/glad.cpp deps/lodepng.cpp deps/OpenSimplexNoise.cpp

all: $(EXE) 

$(EXE): src/*.cpp src/*.hpp 
	$(CPP) src/main.cpp $(DEPS) -o $(EXE) $(SOURCES) $(LIBS) $(FLAGS)

run: $(EXE)
	./$(EXE)

clean:
	rm $(EXE) 