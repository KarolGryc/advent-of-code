format_num() {
	printf "%02d" "$1"
}

DAY_NUM=$1
FORM_DAY_NUM=$(format_num "$DAY_NUM")
DIR_NAME="day-$FORM_DAY_NUM"
mkdir -p "$DIR_NAME"/{bin,input}

cat << 'EOF' > "$DIR_NAME/Makefile"
CXX = g++
CXXFLAGS = -std=c++26 -O2 -Wall -Wextra

SRC = main.cpp
TARGET = bin/main

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) < input/input.txt

test: $(TARGET)
	./$(TARGET) < input/example.txt

clean:
	rm -rf bin/*
EOF

cat << 'EOF' > "$DIR_NAME/main.cpp"
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    while (std::getline(cin, line)) {
		// solution
    } 
}
EOF

touch "$DIR_NAME/input/input.txt" "$DIR_NAME/input/example.txt"

echo "Crated solution directory: $DIR_NAME"
