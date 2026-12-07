/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int v0, v1, v2, v3, v4, v5, v6, v7, a;
    /* Eight adjacent outputs reuse one B cache line. The k tile keeps
     * B resident across output rows; C holds partial sums between tiles. */
    if (N % 8 == 0) {
        for (int j=0; j<N; j+=8)
            for (int kk=0; kk<M; kk+=8)
                for (int i=0; i<N; ++i) {
                    if (kk == 0) {
                        v0=v1=v2=v3=v4=v5=v6=v7=0;
                    } else {
                        v0=C[i][j+0];
                        v1=C[i][j+1];
                        v2=C[i][j+2];
                        v3=C[i][j+3];
                        v4=C[i][j+4];
                        v5=C[i][j+5];
                        v6=C[i][j+6];
                        v7=C[i][j+7];
                    }
                    for (int k=kk; k<kk+8 && k<M; ++k) {
                        a=A[i][k];
                        v0+=a*B[k][j+0];
                        v1+=a*B[k][j+1];
                        v2+=a*B[k][j+2];
                        v3+=a*B[k][j+3];
                        v4+=a*B[k][j+4];
                        v5+=a*B[k][j+5];
                        v6+=a*B[k][j+6];
                        v7+=a*B[k][j+7];
                    }
                    C[i][j+0]=v0;
                    C[i][j+1]=v1;
                    C[i][j+2]=v2;
                    C[i][j+3]=v3;
                    C[i][j+4]=v4;
                    C[i][j+5]=v5;
                    C[i][j+6]=v6;
                    C[i][j+7]=v7;
                }
    } else {
        for (int i=0; i<N; ++i)
            for (int j=0; j<N; ++j) {
                v0=0;
                for (int k=0; k<M; ++k) v0+=A[i][k]*B[k][j];
                C[i][j]=v0;
            }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
