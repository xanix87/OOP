CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

TARGET = main.exe
DIRS = Logger Levels Save Field Game Game/Movement Game/Spawner Robot Robot/Abilities Statuses Visualization
CPPFLAGS = $(addprefix -I,$(DIRS))
SOURCES = main.cpp $(wildcard $(addsuffix /*.cpp,$(DIRS)))
HEADERS = $(wildcard $(addsuffix /*.h,$(DIRS)))

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
ifeq ($(OS),Windows_NT)
	cmd /C "if exist $(TARGET) del /Q $(TARGET)"
else
	$(RM) $(TARGET)
endif
