CXX = g++
CXXFLAGS = -std=c++20 \
	-Iinclude \
	-Iinclude/MerkleTree \
	-Iinclude/ManualSHA256 \
	-Iinclude/AvailableSHA256 \
	-I$(RAYLIB_DIR)/include -O2
LDFLAGS = -L$(RAYLIB_DIR)/lib -lraylib -lcrypto -lssl -lopengl32 -lgdi32 -lwinmm -luser32

SRC = $(wildcard src/*.cpp \
				src/*/*.cpp)
TARGET = run.exe

all: clean $(TARGET)
	@echo "Build complete! Running program..."
	@./$(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET)