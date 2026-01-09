CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

SRC = \
	src/main.cpp \
	src/core/InputParser.cpp \
	src/core/Heuristics.cpp \
	src/core/ScheduleDecoder.cpp \
	src/core/FeasibilityChecker.cpp \
	src/core/MakespanCalculator.cpp \
	src/core/LocalSearch.cpp \
	src/core/GanttPrinter.cpp

OBJ = $(SRC:.cpp=.o)

TARGET = project

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: all
	./$(TARGET) data/input_default.json