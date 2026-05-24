.PHONY: all build clean run install help

CC = g++
CFLAGS = -std=c++11 -Wall -Wextra -O2
INCLUDE = -I./include
LIBS = -lm
SOURCES = src/*.cpp
OUTPUT = qr-student-system

# Default target
all: build

# Build the project
build:
	$(CC) $(CFLAGS) $(INCLUDE) -o $(OUTPUT) $(SOURCES) $(LIBS)
	@echo "Build complete: $(OUTPUT)"

# Run the application
run: build
	./$(OUTPUT)

# Clean build artifacts
clean:
	rm -f $(OUTPUT)
	@echo "Cleaned build artifacts"

# Install (optional)
install: build
	install -m 755 $(OUTPUT) /usr/local/bin/
	@echo "Installation complete"

# Help
help:
	@echo "Available targets:"
	@echo "  make build   - Build the project"
	@echo "  make run     - Build and run the application"
	@echo "  make clean   - Remove build artifacts"
	@echo "  make install - Install the application"
	@echo "  make help    - Show this help message"
