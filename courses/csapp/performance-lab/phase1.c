/*#include "student_memset.h"*/
/*1. PerformanceLab Phase1
参考教材家庭作业 5.17 ，请实现一个memset()更高效的版本。memset()的原型函数如下所示：

/* Basic implementation of memset */
/*void *basic_memset(void *s, int c, size_t n){
  size_t cnt = 0;
  unsigned char *schar = s;
  while (cnt < n) {
    *schar++ = (unsigned char) c;
     cnt++;}
   return s;} 
实现该函数一个高效的版本，使用数据类型为 unsigned long 的字节装下 8 个 c，然后用字级的写遍历目标内存区域。你可能会发现增加额外的循环展开会有所帮助。

这里是一些额外的指导原则。在此，假设 K 表示你运行程序的机器上的 sizeof(unsigned long) 的值:

你不可以调用其他任何库函数。

你的代码应该对任意 n 的值都能工作，包括当它不是 K 的倍数时。你可以用类似于使用循环展开时完成最后几次迭代的方法做到这一点。

你写的代码应该无论 K 的值是多少，都能确保正确编译和运行。使用操作 sizeof 来做到这一点。

在某些机器上，未对齐的写可能比对齐的写慢很多。（在某些非 x86 机器上，未对齐的写甚至可能会导致段错误。）写出这样的代码，开始时直到目标的地址是 K 的倍数时，使用字节级的写，然后进行字级的写，（如果需要）最后采用字节级的写。

注意 cnt 特别小以至于一些循环上界变成负数的情况。对于涉及 sizeof 运算符的表达式，用无符号运算来进行测试。

为了方便验证你的答案，我们要求你使用我们提供的函数 byte_write(addr, val) 来进行字节级的写，用函数word_write(addr, val) 来进行字级的写，文件开头提供了这两个函数的声明。*/
#include <stdio.h>
#define WORD_SIZE sizeof(unsigned long)
extern void byte_write(unsigned char *addr, unsigned char val);
extern void word_write(unsigned long *addr, unsigned long val);

/* Basic implementation of memset */
void *basic_memset(void *s, int c, size_t n)
{
    size_t cnt = 0;
    unsigned char *schar = s;
    while (cnt < n)
    {
        *schar++ = (unsigned char)c;
        cnt++;
    }
    return s;
}

void advanced_memset(void *s, int c, size_t n)
{
    unsigned char *p = (unsigned char *)s;
    unsigned char ch = (unsigned char)c;

    uintptr_t addr = (uintptr_t)p;
    size_t size = sizeof(unsigned long);
    size_t over = addr % size;
    size_t i = 0;
    if (over != 0)
    {
        size_t shor = size - over;
        if (n < shor)
        {
            for (i = 0; i < n; i++)
            {
                byte_write(p, ch);
                p++;
            }
            return;
        }
        for (i = 0; i < shor; i++)
        {
            byte_write(p, ch);
            p++;
        }
        n -= shor;
    }

    size_t n1 = n / size;
    size_t n2 = n % size;

    if (n1 != 0)
    {
        unsigned long val = 0;
        for (i = 0; i < size; i++)
        {
            val = (val << 8) | ch;
        }
        unsigned long *q = (unsigned long *)p;

        for (i = 0; i < n1; i++)
        {
            word_write(q, val);
            q++;
        }
        p = (unsigned char *)q;
    }

    if (n2 != 0)
    {
        for (i = 0; i < n2; i++)
        {
            byte_write(p, ch);
            p++;
        }
    }
}
