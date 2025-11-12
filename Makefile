CXX = g++
CXXFLAGS = -std=c++17

TARGET = lab11
SRC = main.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	run -f $(TARGET)