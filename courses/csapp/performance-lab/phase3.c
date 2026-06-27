/*#include "student_matmul.h"*/
/*3. PerformanceLab Phase3
​ 现在需要你实现一个函数 float arraySumVector(const float* values, int N) ,函数的作用是对float数组的每一项进行求和：

output
=
∑
i
=
0
N
−
1
values
[
i
]
output= 
i=0
∑
N−1
​
 values[i]
​ 请你利用AVX2指令集，实现向量化的数组求和函数 float arraySumVector(const float* values, int N) ，但是性能要求：

​ 时间复杂度：
O
(
N
/
W
+
log
⁡
2
W
)
O(N/W+log 
2
​
 W)

 

其中：
N
N是数组的长度，
W
W是每次装入向量寄存器的数据个数。

​ 注意：

你不能申请任何内存用于存储计算

除了代码框架中给定的库，你不能include其他任何库

你与Baseline的加速比>3.2时，本阶段Phase才能得满分*/
typedef float v __attribute__((vector_size(32)));

float arraySumVector(const float *values, int N)
{
    v v_sum = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    v v_sum0 = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

    int W = 8;
    int i = 0;

    for (; i <= N - 2 * W; i += 2 * W)
    {
        v_sum += *(const v *)(values + i);
        v_sum0 += *(const v *)(values + i + W);
    }

    v_sum += v_sum0;

    if (i <= N - W)
    {
        v_sum += *(const v *)(values + i);
        i += W;
    }

    float sum0 = v_sum[0] + v_sum[4];
    float sum1 = v_sum[1] + v_sum[5];
    float sum2 = v_sum[2] + v_sum[6];
    float sum3 = v_sum[3] + v_sum[7];

    float sum4 = sum0 + sum2;
    float sum5 = sum1 + sum3;

    sum0 = sum4 + sum5;

    for (; i < N; i++)
    {
        sum0 += values[i];
    }

    return sum0;
}

/*#include "student_simd.h"

float arraySumVector(const float *values, int N)
{
    // Todo：在这里完成你的代码
    typedef float v __attribute__((vector_size(32)));
    v v_sum = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    v v_sum0 = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

    int W = 8;
    int i = 0;

    for (; i <= N - 2 * W; i += 2 * W)
    {
        v_sum += *(const v *)(values + i);
        v_sum0 += *(const v *)(values + i + W);
    }

    v_sum += v_sum0;

    if (i <= N - W)
    {
        v_sum += *(const v *)(values + i);
        i += W;
    }

    float sum0 = 0.0f;
    for (int j = 0; j < 8; j++)
    {
        sum0 += v_sum[j];
    }

    for (; i < N; i++)
    {
        sum0 += values[i];
    }

    return sum0;
}*/