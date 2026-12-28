rm app main.o graphics.o
nvcc --compiler-bindir /usr/bin/gcc-14 -c main.cpp graphics/graphics.cu
nvcc main.o graphics.o -o app -lsfml-graphics -lsfml-window -lsfml-system
prime-run ./app
