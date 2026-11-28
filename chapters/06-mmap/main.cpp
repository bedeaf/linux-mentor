#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string_view>
#include <sys/mman.h>
#include <unistd.h>

int main() {
    char path[] = "/tmp/linux-mentor-mmap-XXXXXX";
    int fd = ::mkstemp(path);
    if (fd == -1) { std::perror("mkstemp"); return 1; }
    ::unlink(path);
    struct fd_guard { int fd; ~fd_guard() { ::close(fd); } } file{fd};
    if (::write(fd, "abc", 3) != 3) { std::perror("write"); return 1; }
    for (int mode : {MAP_PRIVATE, MAP_SHARED}) {
        void* raw = ::mmap(nullptr, 3, PROT_READ | PROT_WRITE, mode, fd, 0);
        if (raw == MAP_FAILED) { std::perror("mmap"); return 1; }
        struct map_guard { void* p; ~map_guard() { ::munmap(p, 3); } } mapping{raw};
        auto* bytes = static_cast<char*>(raw);
        bytes[0] = mode == MAP_PRIVATE ? 'X' : 'Y';
        if (mode == MAP_SHARED && ::msync(raw, 3, MS_SYNC) == -1) {
            std::perror("msync"); return 1;
        }
        char disk[3];
        if (::pread(fd, disk, 3, 0) != 3) { std::perror("pread"); return 1; }
        std::cout << (mode == MAP_PRIVATE ? "private" : "shared")
                  << "_view=" << std::string_view(bytes, 3)
                  << " file=" << std::string_view(disk, 3) << '\n';
    }
}
