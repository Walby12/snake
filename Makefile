all:
	gcc src/main.c -o main -O1 -Wall -std=c99 -Wno-missing-braces -lraylib -lm -ldl -lpthread -lGL -lX11

