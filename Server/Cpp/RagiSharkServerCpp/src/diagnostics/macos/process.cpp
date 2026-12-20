#include "diagnostics/process.h"

#ifdef RAGII_MAC

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <sys/types.h>
#include <unistd.h>

namespace
{
    using namespace ragii::diagnostics;

    struct StartupInfo {
        pid_t processId = -1;
        int readPipe = INVALID_HANDLE;
    };

    bool createProcess(const ProcessStartInfo& psi, StartupInfo& si)
    {
        std::vector<std::string> command;
        command.reserve(psi.Args.size() + 1);
        command.emplace_back(psi.Name);
        for (const auto& arg : psi.Args) {
            command.emplace_back(arg);
        }

        std::vector<char*> argv;
        argv.reserve(command.size() + 1);
        for (auto& arg : command) {
            argv.push_back(arg.data());
        }
        argv.push_back(nullptr);

        int pipeFds[2] = { INVALID_HANDLE, INVALID_HANDLE };
        const bool redirectOutput = psi.RedirectStdOut || psi.RedirectStdErr;
        if (redirectOutput && pipe(pipeFds) == -1) {
            std::cerr << "pipe failed: " << std::strerror(errno) << std::endl;
            return false;
        }

        const pid_t processId = fork();
        if (processId == -1) {
            std::cerr << "fork failed: " << std::strerror(errno) << std::endl;
            if (redirectOutput) {
                close(pipeFds[0]);
                close(pipeFds[1]);
            }
            return false;
        }

        if (processId == 0) {
            if (redirectOutput) {
                close(pipeFds[0]);
                if (psi.RedirectStdOut && dup2(pipeFds[1], STDOUT_FILENO) == -1) {
                    _exit(EXIT_FAILURE);
                }
                if (psi.RedirectStdErr && dup2(pipeFds[1], STDERR_FILENO) == -1) {
                    _exit(EXIT_FAILURE);
                }
                close(pipeFds[1]);
            }

            execvp(argv[0], argv.data());
            std::cerr << "execvp failed: " << std::strerror(errno) << std::endl;
            _exit(127);
        }

        si.processId = processId;
        if (redirectOutput) {
            close(pipeFds[1]);
            si.readPipe = pipeFds[0];
        }
        return true;
    }
}

namespace ragii::diagnostics
{
    std::shared_ptr<Process> Process::Start(const ProcessStartInfo& psi)
    {
        ProcessStartInfo startInfo = psi;
        StartupInfo si;
        if (!createProcess(startInfo, si)) {
            return {};
        }

        startInfo.StdOutReadPipe = si.readPipe;

        auto ret = std::make_shared<Process>();
        ret->m_ProcessId = static_cast<int>(si.processId);
        ret->m_ProcessHandle = static_cast<Handle>(si.processId);
        ret->m_StartInfo = std::make_unique<ProcessStartInfo>(startInfo);
        if (startInfo.RedirectStdOut || startInfo.RedirectStdErr) {
            ret->m_ReceiveThread = std::thread(&Process::receive, ret);
            ret->m_ReceiveThread.detach();
        }
        return ret;
    }

    void Process::close()
    {
    }

    void Process::receive()
    {
        if ((!m_StartInfo->RedirectStdOut && !m_StartInfo->RedirectStdErr) ||
            m_StartInfo->StdOutReadPipe == INVALID_HANDLE) {
            return;
        }

        const int fd = m_StartInfo->StdOutReadPipe;
        m_StartInfo->StdOutReadPipe = INVALID_HANDLE;
        std::unique_ptr<FILE, decltype(&fclose)> stream(fdopen(fd, "r"), fclose);
        if (!stream) {
            std::cerr << "fdopen failed: " << std::strerror(errno) << std::endl;
            ::close(fd);
            return;
        }

        std::unique_ptr<char, decltype(&free)> line(nullptr, free);
        size_t capacity = 0;
        while (true) {
            char* buffer = line.release();
            const ssize_t length = getline(&buffer, &capacity, stream.get());
            line.reset(buffer);
            if (length == -1) {
                break;
            }

            std::string text(line.get(), static_cast<size_t>(length));
            while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) {
                text.pop_back();
            }
            if (m_StdOutReceivedHandler) {
                m_StdOutReceivedHandler(text);
            }
        }
    }
}

#endif
