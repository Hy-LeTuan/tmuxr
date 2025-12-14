#include <string>
#include <array>
#include <unistd.h>
#include <iostream>
#include <tmux_control.hpp>

int main(int arc, char** argv)
{
    int amaster = -1;
    std::string filename;
    int tmux_in_fd;
    int tmux_out_fd;

    int status = start_tmux_control(tmux_in_fd, tmux_out_fd, amaster, filename, "tmuxr");

    if (status == -1)
    {
        std::cerr << "Cannot start tmux control session" << "\n";
        return 64;
    }

    std::array<char, 4096> buffer;
    int i;
    int w;

    read_tmux_control(tmux_out_fd);
    write_tmux_control(tmux_in_fd, "list-windows");

    i = read(tmux_out_fd, buffer.data(), buffer.size());
    while (i != 0 && i != -1)
    {
        std::string res{ buffer.begin(), buffer.begin() + i };
        std::cout << res;

        if (res.find("end") != std::string::npos)
        {
            break;
        }

        i = read(tmux_out_fd, buffer.data(), buffer.size());
    }
}

