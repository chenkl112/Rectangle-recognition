CC = g++
CFLAGS = -Wall -std=c++11
LDFLAGS = $(shell pkg-config --libs opencv4)
INCLUDES = $(shell pkg-config --cflags opencv4)

TARGET = camera

all: $(TARGET)

$(TARGET): camera.cpp
	$(CC) $(CFLAGS) $(INCLUDES) -o $(TARGET) camera.cpp $(LDFLAGS)

clean:
	rm -f $(TARGET)
