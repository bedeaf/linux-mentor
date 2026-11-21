#include <cerrno>
#include <expected>
#include <fcntl.h>
#include <iostream>
#include <system_error>
#include <unistd.h>
#include <utility>

class unique_fd {
    int fd_ = -1;
public:
    explicit unique_fd(int fd) : fd_(fd) {}
    ~unique_fd() { if (fd_ != -1) ::close(fd_); }
    unique_fd(const unique_fd&) = delete;
    unique_fd& operator=(const unique_fd&) = delete;
    unique_fd(unique_fd&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}
    unique_fd& operator=(unique_fd&& other) noexcept {
        if (this != &other) {
            if (fd_ != -1) ::close(fd_);
            fd_ = std::exchange(other.fd_, -1);
        }
        return *this;
    }
    int get() const { return fd_; }
};

std::expected<unique_fd, std::error_code> open_null() {
    int fd = ::open("/dev/null", O_RDONLY | O_CLOEXEC);
    if (fd == -1) return std::unexpected(std::error_code(errno, std::generic_category()));
    return unique_fd(fd);
}

int main() {
    int observed = -1;
    {
        auto result = open_null();
        if (!result) { std::cerr << result.error().message() << '\n'; return 1; }
        unique_fd owner = std::move(*result);
        observed = owner.get();
        if (::fcntl(observed, F_GETFD) == -1) return 1;
        std::cout << "inside=open fd=" << observed << '\n';
    }
    errno = 0;
    if (::fcntl(observed, F_GETFD) != -1 || errno != EBADF) return 1;
    std::cout << "after=closed\n";
}
