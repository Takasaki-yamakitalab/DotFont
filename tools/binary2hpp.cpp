#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " file_name" << std::endl;
        return 0;
    }

    std::ifstream file(argv[1], std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open " << argv[1] << std::endl;
        return -1;
    }

    file.seekg(0, std::ios::end);
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<char> buffer(size);
    if (file.read(buffer.data(), size)) {
        printf("constexpr unsigned char data[] = {\n    ");
        for (size_t i = 0; i < buffer.size(); i++) {
            printf("0x%hhx,", buffer[i]);
            if (i % 16 == 15) printf("\n    ");
        }
        printf("\n};");
    }

    return 0;
}
