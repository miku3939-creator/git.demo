#include "student_matmul.h"

void matmul_forward(
    float *out,
    const float *inp,
    const float *weight,
    const float *bias,
    int B, int T,
    int C,
    int OC)
{
    int BT = B * T;
    for (int bt = 0; bt < BT; bt++)
    {
        int o = 0;
        for (; o < OC; o += 8)
        {
            float val1 = bias ? bias[o] : 0.0f;
            float val2 = bias ? bias[o + 1] : 0.0f;
            float val3 = bias ? bias[o + 2] : 0.0f;
            float val4 = bias ? bias[o + 3] : 0.0f;
            float val5 = bias ? bias[o + 4] : 0.0f;
            float val6 = bias ? bias[o + 5] : 0.0f;
            float val7 = bias ? bias[o + 6] : 0.0f;
            float val8 = bias ? bias[o + 7] : 0.0f;

            int x = bt * C;
            int y1 = C * o;
            int y2 = C * (o + 1);
            int y3 = C * (o + 2);
            int y4 = C * (o + 3);
            int y5 = C * (o + 4);
            int y6 = C * (o + 5);
            int y7 = C * (o + 6);
            int y8 = C * (o + 7);

            int i = 0;
            for (; i < C; i += 4)
            {
                val1 += inp[x + i] * weight[y1 + i] + inp[x + i + 1] * weight[y1 + i + 1] + inp[x + i + 2] * weight[y1 + i + 2] + inp[x + i + 3] * weight[y1 + i + 3];
                val2 += inp[x + i] * weight[y2 + i] + inp[x + i + 1] * weight[y2 + i + 1] + inp[x + i + 2] * weight[y2 + i + 2] + inp[x + i + 3] * weight[y2 + i + 3];
                val3 += inp[x + i] * weight[y3 + i] + inp[x + i + 1] * weight[y3 + i + 1] + inp[x + i + 2] * weight[y3 + i + 2] + inp[x + i + 3] * weight[y3 + i + 3];
                val4 += inp[x + i] * weight[y4 + i] + inp[x + i + 1] * weight[y4 + i + 1] + inp[x + i + 2] * weight[y4 + i + 2] + inp[x + i + 3] * weight[y4 + i + 3];
                val5 += inp[x + i] * weight[y5 + i] + inp[x + i + 1] * weight[y5 + i + 1] + inp[x + i + 2] * weight[y5 + i + 2] + inp[x + i + 3] * weight[y5 + i + 3];
                val6 += inp[x + i] * weight[y6 + i] + inp[x + i + 1] * weight[y6 + i + 1] + inp[x + i + 2] * weight[y6 + i + 2] + inp[x + i + 3] * weight[y6 + i + 3];
                val7 += inp[x + i] * weight[y7 + i] + inp[x + i + 1] * weight[y7 + i + 1] + inp[x + i + 2] * weight[y7 + i + 2] + inp[x + i + 3] * weight[y7 + i + 3];
                val8 += inp[x + i] * weight[y8 + i] + inp[x + i + 1] * weight[y8 + i + 1] + inp[x + i + 2] * weight[y8 + i + 2] + inp[x + i + 3] * weight[y8 + i + 3];
            }
            for (; i < C; i++)
            {
                val1 += inp[x + i] * weight[y1 + i];
                val2 += inp[x + i] * weight[y2 + i];
                val3 += inp[x + i] * weight[y3 + i];
                val4 += inp[x + i] * weight[y4 + i];
                val5 += inp[x + i] * weight[y5 + i];
                val6 += inp[x + i] * weight[y6 + i];
                val7 += inp[x + i] * weight[y7 + i];
                val8 += inp[x + i] * weight[y8 + i];
            }
            out[bt * OC + o] = val1;
            out[bt * OC + o + 1] = val2;
            out[bt * OC + o + 2] = val3;
            out[bt * OC + o + 3] = val4;
            out[bt * OC + o + 4] = val5;
            out[bt * OC + o + 5] = val6;
            out[bt * OC + o + 6] = val7;
            out[bt * OC + o + 7] = val8;
        }
        for (; o < OC; o++)
        {
            float val = bias ? bias[o] : 0.0f;
            int x = bt * C;
            int y1 = C * o;
            int i = 0;

            for (; i < C; i += 4)
            {
                val += inp[x + i] * weight[y1 + i] + inp[x + i + 1] * weight[y1 + i + 1] + inp[x + i + 2] * weight[y1 + i + 2] + inp[x + i + 3] * weight[y1 + i + 3];
            }
            for (; i < C; i++)
            {
                val += inp[x + i] * weight[y1 + i];
            }
            out[bt * OC + o] = val;
        }
    }
}