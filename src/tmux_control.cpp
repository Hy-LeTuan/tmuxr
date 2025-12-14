#include <pty.h>
#include <unistd.h>

#include <iostream>
#include <array>
#include <vector>

#include <tmux_control.hpp>

int read_tmux_control(int& tmux_out_fd)
{
    std::array<char, 4096> buffer;
    int i;

    i = read(tmux_out_fd, buffer.data(), buffer.size());

    while (i > 0)
    {
        std::string res{ buffer.begin(), buffer.begin() + i };
        std::cout << res;

        if (res.find("end"))
        {
            break;
        }

        i = read(tmux_out_fd, buffer.data(), buffer.size());
    }

    return i;
}

int write_tmux_control(int& tmux_in_fd, std::string command)
{
    if (command.at(command.length() - 1) != '\n')
    {
        command.push_back('\n');
    }

    int w = write(tmux_in_fd, command.c_str(), command.length() + 1);
    return w;
}

/*
Start a tmux control mode session with the given name. Modify the given input file descriptor and
output file descriptor on a successful connection.
@param tmux_in_fd: The input file descriptor used to write to the tmux process
@param tmux_out_fd: The output file descriptor used to read from the tmux process
@param amaster: The master file descriptor
@param filename: The filename of the slave process if not null
@param session_name: The name of the session to attach tmux control mode to
@returns: The child process ID
*/
int start_tmux_control(
  int& tmux_in_fd, int& tmux_out_fd, int& amaster, std::string& filename, std::string session_name)
{
    int in_pipe[2];
    int out_pipe[2];

    pipe(in_pipe);
    pipe(out_pipe);

    int id = start_tmux_control_process(in_pipe, out_pipe, amaster, filename, session_name);

    if (id == -1)
    {
        return -1;
    }

    tmux_in_fd = in_pipe[1];
    tmux_out_fd = out_pipe[0];

    close(in_pipe[0]);
    close(out_pipe[1]);

    return id;
}

int start_tmux_control_process(
  int in_pipe[2], int out_pipe[2], int& amaster, std::string& filename, std::string session_name)
{
    pipe(in_pipe);
    pipe(out_pipe);
    int id = forkpty(&amaster, filename.data(), NULL, NULL);

    if (id == -1)
    {
        return -1;
    }
    else if (id == 0)
    {
        dup2(in_pipe[0], STDIN_FILENO);
        dup2(out_pipe[1], STDOUT_FILENO);

        close(in_pipe[1]);
        close(out_pipe[0]);

        std::string filename = "tmux";
        std::vector<std::string> v = { "tmux", "-C", "attach", "-t", session_name };
        std::vector<char*> args;

        for (const auto& arg : v)
        {
            args.push_back(const_cast<char*>(arg.c_str()));
        }

        args.push_back(nullptr);

        // 5. Execute
        if (execvp(filename.c_str(), args.data()) == -1)
        {
            return -1;
        }
    }

    return id;
}
