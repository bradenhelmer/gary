
#include <cstddef>
#include <fcntl.h>
#include <format>
#include <iostream>
#include <stdexcept>
#include <sys/mman.h>
#include <unistd.h>

class SourceFile {
private:
    int input_fd;
    char *start;
    std::size_t input_file_size;

public:
    SourceFile(std::string input_filename) {

        input_fd = open(input_filename.c_str(), O_RDONLY);
        if (input_fd == -1) {
            throw std::runtime_error(std::format("Error opening file {}\n", input_filename));
        }

        input_file_size = lseek(input_fd, 0, SEEK_END);
        start = static_cast<char *>(
            mmap(nullptr, input_file_size, PROT_READ, MAP_PRIVATE, input_fd, 0));

        if (start == MAP_FAILED) {
            close(input_fd);
            throw std::runtime_error(
                std::format("Error mapping input file {} to memory.\n", input_filename));
        }
    }

    ~SourceFile() {
        munmap(start, input_file_size);
        close(input_fd);
    }

    std::string_view view() { return std::string_view(start, input_file_size); }

    void printFile() {
        for (int i = 0; i < input_file_size; i++) {
            std::cout << start[i];
        }
    }
};
