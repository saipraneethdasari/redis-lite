#include "Socket.h"

Socket::Socket(int fd)
    : fd_(fd)
{
}

Socket::~Socket()
{
    if (fd_ != -1)
    {
        close(fd_);
    }
}

Socket::Socket(Socket&& other) noexcept
    : fd_(other.fd_)
{
    other.fd_ = -1;
}

Socket& Socket::operator=(Socket&& other) noexcept
{
    if (this != &other)
    {
        if (fd_ != -1)
            close(fd_);

        fd_ = other.fd_;
        other.fd_ = -1;
    }

    return *this;
}

int Socket::fd() const
{
    return fd_;
}

void Socket::reset(int newFd)
{
    if (fd_ != -1)
        close(fd_);

    fd_ = newFd;
}