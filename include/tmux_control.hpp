#pragma once

#include <string>

int read_tmux_control(int& tmux_out_fd);
int write_tmux_control(int& tmux_in_fd, std::string command);

int start_tmux_control(
  int& tmux_in_fd, int& tmux_out_fd, int& amaster, std::string& filename, std::string session_name);

int start_tmux_control_process(
  int in_pipe[2], int out_pipe[2], int& amaster, std::string& filename, std::string session_name);

// FILE* pipe = popen("tmux ls", "r");
// std::array<char, 4096> buffer;
//
// while (fgets(buffer.data(), buffer.size(), pipe) != NULL)
// {
//     std::string s{ buffer.data() };
//     std::cout << "s is: " << s << std::endl;
// }
