/*1. CSAPP 8e 8.21 升级版
这道题是考察你对waitpid() 的理解程度。在给你的代码框架中，我们使用spawn_children()函数创建了若干个子进程，这些进程有的正常退出，并返回了退出码。有一些因为某些原因被信号终止。你需要使用waitpid() 回收全部子进程，并且统计：

正常退出的数量及退出码总和；

被信号终止的数量及信号号总和；

为了方便评测，我们已将你需要实现的部分定义为函数void reap_all().
程序合法的输出格式为

ExitCount:0 , ExitSum: 0
SignalCount: 0, SignalSum: 0
其中 0 应该被替换为正确的数字

为了方便，给你提供打印结果的函数：

 printf("ExitCount: %d, ExitSum: %d\n", exited, exit_sum);
    printf("SignalCount: %d, SignalSum: %d\n", signaled, signal_sum);*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>


void reap_all(){
    

    int status;
    pid_t pid;

    int exited = 0;
    int exit_sum = 0;

    int signaled = 0;
    int signal_sum = 0;

    while ((pid = waitpid(-1, &status, 0)) > 0) {

        if (WIFEXITED(status)) {
            exited++;
            exit_sum += WEXITSTATUS(status);
        }

        else if (WIFSIGNALED(status)) {
            signaled++;
            signal_sum += WTERMSIG(status);
        }
    }

    printf("ExitCount: %d, ExitSum: %d\n", exited, exit_sum);
    printf("SignalCount: %d, SignalSum: %d\n", signaled, signal_sum);

}

int main() {

    spawn_children();  
    reap_all();        
    return 0;
}