rm app main.o graphics.o
g++ -c main.cpp graphics/graphics.cpp
g++ main.o graphics.o -o app -lsfml-graphics -lsfml-window -lsfml-system -lOpenCL -lGL
prime-run ./app
