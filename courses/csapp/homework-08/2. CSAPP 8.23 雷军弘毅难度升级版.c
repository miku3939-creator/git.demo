/*2. CSAPP 8.23 雷军/弘毅难度升级版
注意：为了获得更好的学习效果，建议在开始此题前先完成书上的8.23习题
实时信号
什么是实时信号
​ 实时信号是 POSIX.1b 标准引入的增强版信号机制，具备如下特点：

特性	描述
可排队	多个同类实时信号不会被合并，会按顺序处理
可携带参数	发送时可附带一个 int 或指针类型参数
可设优先级	信号编号越小，优先级越高
编号范围	SIGRTMIN ～ SIGRTMAX（通常是34～64）
​ 在Linux上，实时信号被完美支持，但需要注意的是：

每个用户最大排队信号数一般是1024个，具体在/proc/sys/kernel/rtsig-max

每个进程允许排队的未处理信号的最大数量一般是128个

如果队列已满，再次发送信号会触发 sigqueue()信号发送函数的EAGAIN 错误

实时信号的使用
实时信号的使用与信号类似，实时信号有以下几个特点：

编号：SIGRTMIN~SIGRTMAX，一般是32~64

使用 sigaction() 注册信号处理函数，其签名是

int sigaction(int signum, const struct sigaction *act, struct sigaction *oldact);
​ 其中：

signum：要处理的信号编号，例如 SIGINT, SIGTERM, SIGRTMIN 等

​ act：指向新的信号处理动作（可以为 NULL 表示不设置）

​ oldact：一般为NULL,若不为 NULL，函数会把旧的act信息写入此处

​ struct sigaction 定义如下

struct sigaction {
    void     (*sa_handler)(int);                // 传统信号处理函数指针
    void     (*sa_sigaction)(int, siginfo_t *, void *); // 带更多信息的处理函数
    sigset_t   sa_mask;                         // 处理函数执行期间需要屏蔽的信号集合
    int        sa_flags;                        // 标志位：如 SA_SIGINFO
};
其中sa_flags 的标志位有：

宏名	含义
SA_SIGINFO	使用 sa_sigaction 替代 sa_handler 作为信号处理函数
SA_RESTART	系统调用被信号中断后自动重启（如 read()）
SA_NOCLDWAIT	忽略 SIGCHLD 时不留下僵尸进程（仅对子进程）
SA_RESETHAND	处理信号后重置处理器为默认
SA_NODEFER	当前信号处理期间不自动屏蔽该信号（允许重入）
​ 对于实时信号，使用 sa_sigaction + SA_SIGINFO，可以接收 sigqueue() 附带的数据。

使用 sigqueue() 发送实时信号，并携带数据。

int sigqueue(pid_t pid, int signo, const union sigval value);
参数	类型	说明
pid	pid_t	目标进程的 PID
signo	int	要发送的信号编号，通常是 SIGRTMIN + N，也可为其他信号
value	union sigval	附加的数据，传递给信号处理器的 siginfo_t.si_value 字段
​ 其中，sigval联合体被定义为：

union sigval {
    int   sival_int;   // 传递一个整数
    void *sival_ptr;   // 或传递一个指针
};
使用示例：
下面是父进程通过 sigqueue() 向子进程发送带整数数据的实时信号，子进程通过 sa_sigaction 接收它。

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

void handler(int signo, siginfo_t *info, void *context) {
    printf("收到信号：%d\n", signo);
    printf("发送者 PID：%d\n", info->si_pid);
    printf("附加数据：%d\n", info->si_value.sival_int);
}

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        // 子进程：注册信号处理器
        struct sigaction sa;
        sa.sa_sigaction = handler;
        sa.sa_flags = SA_SIGINFO;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGRTMIN, &sa, NULL);

        printf("子进程等待信号（pid=%d）...\n", getpid());
        pause();  // 等待信号
    } else {
        // 父进程：1秒后发送实时信号
        sleep(1);
        union sigval val;
        val.sival_int = 2025;

        if (sigqueue(pid, SIGRTMIN, val) < 0) {
            perror("sigqueue 发送失败");
        }
    }

    return 0;
}
试着使用实时信号
在现代多进程系统中，服务进程往往需要异步响应其他进程发出的事件或任务请求。这类请求常通过 实时信号（real-time signal） 来传递，其中可携带附加参数，例如任务编号、来源信息等。

为了模拟这样一个“任务接收中心”的服务端组件，请你实现一个函数 int* receive_tasks(int n);，其职责是作为接收端接管任务统计的工作。

功能需求如下：
该函数需注册一个用于处理 SIGRTMIN 的信号处理器；

外部进程将通过 sigqueue() 向本进程发送携带参数的实时信号，参数为任务编号，范围为 [0, 9]；

每当接收到一个任务编号时，统计该编号的接收次数；

当共收到 n 个有效信号 后，函数返回一个动态分配的 int 数组（大小为 10）：

数组中第 i 个位置表示任务编号 i 出现的次数；

你可以假设发送进程不会发送非法编号。

接口定义：
/**
 * 接收 n 个 SIGRTMIN 信号，每个信号携带任务编号 [0,9]。
 * 返回一个大小为10的整型数组，统计每个编号的出现次数。
 * 
 * @param n 接收信号的总数
 * @return 指向统计数组的指针，调用者需要 free()
 */
/*int* receive_tasks(int n);
实现要求：
必须使用 sigaction 注册信号处理函数，并开启 SA_SIGINFO；

必须使用 siginfo_t->si_value.sival_int 提取编号；

使用 pause() 或等效方式等待信号；

在接收到足够数量后返回结果；

返回的数组需由 malloc 分配，调用者手动 free()。

提示：
请使用 volatile sig_atomic_t 类型变量统计信号接收进度；

请确保数组访问安全、信号处理函数尽可能简洁；

为防止数据竞态，不建议在 signal handler 中使用非原子全局变量的读写操作，推荐处理统计逻辑内聚在 handler 中，并谨慎使用全局变量。

注意：
除了代码框架中给出的student.h，你不允许引用其他任何头文件。

禁止内联汇编，这样是不安全的。

student.h 文件内容如下，已经包含足够完成本题的库文件：

#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

static volatile sig_atomic_t counter = 0;
static int task_stat[10] = {0};*/
static volatile sig_atomic_t counter = 0;
static int task_stat[10] = {0};

static void handler(int sig, siginfo_t *info, void *ctx) {
    int id = info->si_value.sival_int;
    task_stat[id]++;
    counter++;
}

int* receive_tasks(int n) {
    struct sigaction sa;
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGRTMIN, &sa, NULL);

    counter = 0;

    while (counter < n) {
        pause();
    }

    int *res = (int*)malloc(sizeof(int) * 10);

    for (int i = 0; i < 10; i++) {
        res[i] = task_stat[i];
    }

    return res;
}