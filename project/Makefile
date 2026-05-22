ifeq ($(OS),Windows_NT)
    RM = del /Q /F
    TARGET = program.exe
else
    RM = rm -f
    TARGET = program
endif

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

OBJS = main.o ArrayStatistic.o tests.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

main.o: main.cpp ArrayStatistic.h tests.h
	$(CXX) $(CXXFLAGS) -c main.cpp

ArrayStatistic.o: ArrayStatistic.cpp ArrayStatistic.h
	$(CXX) $(CXXFLAGS) -c ArrayStatistic.cpp

tests.o: tests.cpp tests.h ArrayStatistic.h
	$(CXX) $(CXXFLAGS) -c tests.cpp

test: $(TARGET)
	./$(TARGET) --test

clean:
	$(RM) $(OBJS) $(TARGET)