/*#include "student_matmul.h"*/
/*2. PerformanceLab Phase2
2.动手—对矩阵乘法进行优化

在进行神经网络的前向传播时，我们通常会用到如下的基本公式：

Y
=
x
⋅
W
T
+
b
x
∈
R
1
×
n
,
W
∈
R
d
×
n
,
b
∈
R
d
Y=x⋅W 
T
 +bx∈R 
1×n
 ,W∈R 
d×n
 ,b∈R 
d
 
其中 
x
x 是输入向量，
Y
Y 是输出向量，
W
W 是权重矩阵，
b
b 是偏置。

在实际应用中，输入往往不会是单个向量，而是以批次（batch）和时间步（time step）为单位进行处理。为此，我们引入两个新维度 
b
b 和 
t
t，分别表示批次编号和时间步。此时，推理计算公式扩展为：

Y
b
t
=
x
b
t
⋅
W
T
+
b
x
b
t
∈
R
1
×
n
,
W
∈
R
d
×
n
,
b
∈
R
d
(
∗
)
Y 
bt
​
 =x 
bt
​
 ⋅W 
T
 +bx 
bt
​
 ∈R 
1×n
 ,W∈R 
d×n
 ,b∈R 
d
 (∗)
引入 
b
b 和 
t
t 之后，输入 
x
x 和输出 
Y
Y 实际上就变成了三维数组，而权重矩阵 
W
W 仍保持二维结构。

在工程实现中，为了提高数据处理效率，通常会将这些多维数组按照行优先（row-major）的顺序展开为一维数组。例如，对于一个二维数组 
A
[
I
]
[
J
]
A[I][J]，其扁平化后的一维数组 
A
′
A 
′
  与原始数组的映射关系如下：

A
[
i
]
[
j
]
=
A
′
[
i
∗
J
+
j
]
A[i][j]=A 
′
 [i∗J+j]
针对三维数组，扁平化的数组与原数组的对应关系留作思考题。后面会用到，请务必推导。

下面的代码是
(
∗
)
(∗)
式的一个朴素实现：

void matmul_forward_naive(
    float* out,            // 输出矩阵指针，大小为 B×T×OC
    const float* inp,      // 输入矩阵指针，大小为 B×T×C
    const float* weight,   // 权重矩阵指针，大小为 OC×C
    const float* bias,     // 偏置向量，大小为 OC
    int B, int T,          // 输入的 Batch size 和每个样本的时间长度
    int C,                 // 输入数组的维度
    int OC                 // 输出数组的维度
) {
    for (int b = 0; b < B; b++) {
        for (int t = 0; t < T; t++) {
            int bt = b * T + t;
            for (int o = 0; o < OC; o++) {
                float val = (bias != NULL) ? bias[o] : 0.0f;
                for (int i = 0; i < C; i++) {
                    val += inp[bt * C + i] * weight[o*C + i];
                }
                out[bt * OC + o] = val;
            }
        }
    }
}


我们认为这个代码的性能不够好，现在想请你优化这个代码，特别地：
假定 
B
×
T
B×T 可以被8整除，这样的话，你可以充分利用循环展开。

多重循环是否严重影响了效率？这里有优化的空间吗？

仔细观察代码中是否存在可以复用的数据，如果可以，你可以利用寄存器复用来实现优化。

不允许使用引用任何的外部库（除了代码框架中给出的），不允许内联汇编。*/

#include <stdio.h>
void matmul_forward_naive(
    float *out,          // 输出矩阵指针，大小为 B×T×OC
    const float *inp,    // 输入矩阵指针，大小为 B×T×C
    const float *weight, // 权重矩阵指针，大小为 OC×C
    const float *bias,   // 偏置向量，大小为 OC
    int B, int T,        // 输入的 Batch size 和每个样本的时间长度
    int C,               // 输入数组的维度
    int OC               // 输出数组的维度
)
{
    for (int b = 0; b < B; b++)
    {
        for (int t = 0; t < T; t++)
        {
            int bt = b * T + t;
            for (int o = 0; o < OC; o++)
            {
                float val = (bias != NULL) ? bias[o] : 0.0f;
                for (int i = 0; i < C; i++)
                {
                    val += inp[bt * C + i] * weight[o * C + i];
                }
                out[bt * OC + o] = val;
            }
        }
    }
}
void matmul_forward(float *out,
                    const float *inp,
                    const float *weight,
                    const float *bias,
                    int B,
                    int T,
                    int C,
                    int OC)
{
    int BT = B * T;
    for (int bt = 0; bt < BT; bt += 4)
    {
        for (int o = 0; o < OC; o++)
        {
            float v0 = 0.0f, v1 = 0.0f, v2 = 0.0f, v3 = 0.0f;

            int b0 = bt * C;
            int b1 = b0 + C;
            int b2 = b1 + C;
            int b3 = b2 + C;

            int w = o * C;

            int i = 0;
            for (; i <= C - 4; i += 4)
            {
                float w0 = weight[w + i];
                float w1 = weight[w + i + 1];
                float w2 = weight[w + i + 2];
                float w3 = weight[w + i + 3];

                v0 += inp[b0 + i] * w0 + inp[b0 + i + 1] * w1 + inp[b0 + i + 2] * w2 + inp[b0 + i + 3] * w3;
                v1 += inp[b1 + i] * w0 + inp[b1 + i + 1] * w1 + inp[b1 + i + 2] * w2 + inp[b1 + i + 3] * w3;
                v2 += inp[b2 + i] * w0 + inp[b2 + i + 1] * w1 + inp[b2 + i + 2] * w2 + inp[b2 + i + 3] * w3;
                v3 += inp[b3 + i] * w0 + inp[b3 + i + 1] * w1 + inp[b3 + i + 2] * w2 + inp[b3 + i + 3] * w3;
            }
            for (; i < C; i++)
            {
                float w_r = weight[w + i];

                v0 += inp[b0 + i] * w_r;
                v1 += inp[b1 + i] * w_r;
                v2 += inp[b2 + i] * w_r;
                v3 += inp[b3 + i] * w_r;
            }
            float biasv = bias ? bias[o] : 0.0f;

            out[(bt + 0) * OC + o] = v0 + biasv;
            out[(bt + 1) * OC + o] = v1 + biasv;
            out[(bt + 2) * OC + o] = v2 + biasv;
            out[(bt + 3) * OC + o] = v3 + biasv;
        }
    }
}
