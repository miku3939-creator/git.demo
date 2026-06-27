#include "student.h"

struct MyResult mysystem(const char *command, int timeout_sec)
{
    struct MyResult result;
    result.code = 0;
    result.timeout = 0;

    pid_t pid = fork();

    if (pid < 0)
    {
        result.code = -1;
        result.timeout = 0;
        return result;
    }

    if (pid == 0)
    {

        char *argv[4];
        argv[0] = "sh";
        argv[1] = "-c";
        argv[2] = (char *)command;
        argv[3] = NULL;

        char path[8];
        path[0] = '/';
        path[1] = 'b';
        path[2] = 'i';
        path[3] = 'n';
        path[4] = '/';
        path[5] = 's';
        path[6] = 'h';
        path[7] = '\0';

        execve(path, argv, environ);

        // exec失败
        _exit(127);
    }

    // 创建 timer 进程
    pid_t timer_pid = fork();

    if (timer_pid == 0)
    {
        sleep(timeout_sec);

        // 尝试杀掉命令进程
        // 成功 kill 返回 0，否则说明进程已结束
        if (kill(pid, SIGKILL) == 0)
        {
            _exit(1); // 表示确实发生超时
        }
        else
        {
            _exit(0); // 没杀到说明已经结束
        }
    }

    int status;
    waitpid(pid, &status, 0);

    int tstatus;
    waitpid(timer_pid, &tstatus, 0);

    // 判断是否超时
    if (WIFEXITED(tstatus) && WEXITSTATUS(tstatus) == 1)
    {
        result.timeout = 1;
    }
    else
    {
        result.timeout = 0;
    }

    // 解析子进程退出状态
    if (WIFEXITED(status))
    {
        result.code = WEXITSTATUS(status);
    }
    else if (WIFSIGNALED(status))
    {
        result.code = -WTERMSIG(status);
    }
    else
    {
        result.code = -1;
    }

    return result;
}