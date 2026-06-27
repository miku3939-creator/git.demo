#include <stddef.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <stdio.h>
#include <pthread.h>
#include <immintrin.h>

#define IDENT 0
#define OP +
#define data_t int

typedef struct
{
    size_t len;
    data_t *data;
} vec;

void arraytwo(vec *v1, vec *v2, vec *v3) {
    long int i;
    long int n = v1->len;
    int *  d1 = v1->data;
    int *  d2 = v2->data;
    int *  d3 = v3->data;
    
    for (i = 0; i + 15 < n; i += 16) {
        d3[i]   = d1[i]   + d2[i];
        d3[i+1] = d1[i+1] + d2[i+1];
        d3[i+2] = d1[i+2] + d2[i+2];
        d3[i+3] = d1[i+3] + d2[i+3];
        d3[i+4] = d1[i+4] + d2[i+4];
        d3[i+5] = d1[i+5] + d2[i+5];
        d3[i+6] = d1[i+6] + d2[i+6];
        d3[i+7] = d1[i+7] + d2[i+7];
        d3[i+8] = d1[i+8] + d2[i+8];
        d3[i+9] = d1[i+9] + d2[i+9];
        d3[i+10] = d1[i+10] + d2[i+10];
        d3[i+11] = d1[i+11] + d2[i+11];
        d3[i+12] = d1[i+12] + d2[i+12];
        d3[i+13] = d1[i+13] + d2[i+13];
        d3[i+14] = d1[i+14] + d2[i+14];
        d3[i+15] = d1[i+15] + d2[i+15];
    }
    
    for (; i < n; i++) {
        d3[i] = d1[i] + d2[i];
    }
}