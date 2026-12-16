CXXFLAGS = -std=c++20 -O3 -flto -mavx2 -march=native -MMD -MP

SRCS = $(wildcard *.cpp)
OBJS = $(SRCS:%.cpp=build/%.o)
TARGET = build/reversi-engine

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p build
	g++ $(OBJS) $(CXXFLAGS) -o $(TARGET)

build/%.o: %.cpp
	@mkdir -p build
	g++ -c $< $(CXXFLAGS) -o $@

rebuild:
	$(MAKE) clean
	$(MAKE) all

run: $(TARGET)
	$(TARGET)

clean:
	rm -f build/*.o $(TARGET)

.PHONY: all rebuild run clean
