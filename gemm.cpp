/*
请注意，你的代码不能出现任何 int/short/char/float/double/auto 等局部变量/函数传参，我们仅允许使用 reg 定义的寄存器变量。
其中 reg 等价于一个 int。

你不能自己申请额外的内存，即不能使用 new/malloc，作为补偿我们传入了一段 buffer，大小为 BUFFER_SIZE = 64，你可以视情况使用。

我们的数组按照 A, B, C, buffer 的顺序在内存上连续紧密排列，且 &A = 0x30000000（这是模拟的设定，不是 A 的真实地址）

如果你需要以更自由的方式访问内存，你可以以相对 A 的方式访问，比如 A[100]，用 *(0x30000000) 是无法访问到的。

如果你有定义常量的需求（更严谨的说法是，你想定义的是汇编层面的立即数，不应该占用寄存器），请参考下面这种方式使用宏定义来完成。
*/

#include "cachelab.h"

#define m case0_m
#define n case0_n
#define p case0_p

// 我们用这个 2*2*2 的矩阵乘法来演示寄存器是怎么被分配的
void gemm_case0(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{ // allocate 0 1 2 3
  for (reg i = 0; i < m; ++i)
  { // allocate 4
    for (reg j = 0; j < p; ++j)
    {               // allocate 5
      reg tmpc = 0; // allocate 6
      for (reg k = 0; k < n; ++k)
      {                          // allocate 7
        reg tmpa = A[i * n + k]; // allocate 8
        reg tmpb = B[k * p + j]; // allocate 9
        tmpc += tmpa * tmpb;
      } // free 9 8
      // free 7
      C[i * p + j] = tmpc;
    } // free 6
    // free 5
  }
  // free 4
} // free 3 2 1 0

#undef m
#undef n
#undef p

#define m case1_m
#define n case1_n
#define p case1_p

void gemm_case1(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  reg i = 0;
  for (; i + 3 < m; i = i + 4)
  {
    reg j = 0;
    for (; j + 3 < p; j = j + 4)
    {
      reg c0=0, c1=0, c2=0, c3=0, c4=0, c5=0, c6=0, c7=0;
      reg c8=0, c9=0, c10=0, c11=0, c12=0, c13=0, c14=0, c15=0;
      for (reg k = 0; k < n; ++k)
      {
        reg a0 = A[(i+0)*n+k];
        reg a1 = A[(i+1)*n+k];
        reg a2 = A[(i+2)*n+k];
        reg a3 = A[(i+3)*n+k];
        reg b0 = B[k*p+j+0];
        reg b1 = B[k*p+j+1];
        reg b2 = B[k*p+j+2];
        reg b3 = B[k*p+j+3];
        c0  = c0  + a0*b0; c1  = c1  + a0*b1; c2  = c2  + a0*b2; c3  = c3  + a0*b3;
        c4  = c4  + a1*b0; c5  = c5  + a1*b1; c6  = c6  + a1*b2; c7  = c7  + a1*b3;
        c8  = c8  + a2*b0; c9  = c9  + a2*b1; c10 = c10 + a2*b2; c11 = c11 + a2*b3;
        c12 = c12 + a3*b0; c13 = c13 + a3*b1; c14 = c14 + a3*b2; c15 = c15 + a3*b3;
      }
      C[(i+0)*p+j+0]=c0;  C[(i+0)*p+j+1]=c1;  C[(i+0)*p+j+2]=c2;  C[(i+0)*p+j+3]=c3;
      C[(i+1)*p+j+0]=c4;  C[(i+1)*p+j+1]=c5;  C[(i+1)*p+j+2]=c6;  C[(i+1)*p+j+3]=c7;
      C[(i+2)*p+j+0]=c8;  C[(i+2)*p+j+1]=c9;  C[(i+2)*p+j+2]=c10; C[(i+2)*p+j+3]=c11;
      C[(i+3)*p+j+0]=c12; C[(i+3)*p+j+1]=c13; C[(i+3)*p+j+2]=c14; C[(i+3)*p+j+3]=c15;
    }
    for (; j < p; ++j)
    {
      reg s0=0, s1=0, s2=0, s3=0;
      for (reg k = 0; k < n; ++k)
      {
        reg b  = B[k*p+j];
        reg a0 = A[(i+0)*n+k];
        reg a1 = A[(i+1)*n+k];
        reg a2 = A[(i+2)*n+k];
        reg a3 = A[(i+3)*n+k];
        s0 = s0 + a0*b; s1 = s1 + a1*b; s2 = s2 + a2*b; s3 = s3 + a3*b;
      }
      C[(i+0)*p+j]=s0; C[(i+1)*p+j]=s1; C[(i+2)*p+j]=s2; C[(i+3)*p+j]=s3;
    }
  }
  for (; i < m; ++i)
  {
    reg j = 0;
    for (; j + 3 < p; j = j + 4)
    {
      reg d0=0, d1=0, d2=0, d3=0;
      for (reg k = 0; k < n; ++k)
      {
        reg a  = A[i*n+k];
        reg b0 = B[k*p+j+0];
        reg b1 = B[k*p+j+1];
        reg b2 = B[k*p+j+2];
        reg b3 = B[k*p+j+3];
        d0 = d0 + a*b0; d1 = d1 + a*b1; d2 = d2 + a*b2; d3 = d3 + a*b3;
      }
      C[i*p+j+0]=d0; C[i*p+j+1]=d1; C[i*p+j+2]=d2; C[i*p+j+3]=d3;
    }
    for (; j < p; ++j)
    {
      reg c = 0;
      for (reg k = 0; k < n; ++k)
      {
        reg a = A[i*n+k];
        reg b = B[k*p+j];
        c = c + a*b;
      }
      C[i*p+j] = c;
    }
  }
}

#undef m
#undef n
#undef p

#define m case2_m
#define n case2_n
#define p case2_p

void gemm_case2(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  reg i = 0;
  for (; i + 3 < m; i = i + 4)
  {
    reg j = 0;
    for (; j + 3 < p; j = j + 4)
    {
      reg c0=0, c1=0, c2=0, c3=0, c4=0, c5=0, c6=0, c7=0;
      reg c8=0, c9=0, c10=0, c11=0, c12=0, c13=0, c14=0, c15=0;
      for (reg k = 0; k < n; ++k)
      {
        reg a0 = A[(i+0)*n+k];
        reg a1 = A[(i+1)*n+k];
        reg a2 = A[(i+2)*n+k];
        reg a3 = A[(i+3)*n+k];
        reg b0 = B[k*p+j+0];
        reg b1 = B[k*p+j+1];
        reg b2 = B[k*p+j+2];
        reg b3 = B[k*p+j+3];
        c0  = c0  + a0*b0; c1  = c1  + a0*b1; c2  = c2  + a0*b2; c3  = c3  + a0*b3;
        c4  = c4  + a1*b0; c5  = c5  + a1*b1; c6  = c6  + a1*b2; c7  = c7  + a1*b3;
        c8  = c8  + a2*b0; c9  = c9  + a2*b1; c10 = c10 + a2*b2; c11 = c11 + a2*b3;
        c12 = c12 + a3*b0; c13 = c13 + a3*b1; c14 = c14 + a3*b2; c15 = c15 + a3*b3;
      }
      C[(i+0)*p+j+0]=c0;  C[(i+0)*p+j+1]=c1;  C[(i+0)*p+j+2]=c2;  C[(i+0)*p+j+3]=c3;
      C[(i+1)*p+j+0]=c4;  C[(i+1)*p+j+1]=c5;  C[(i+1)*p+j+2]=c6;  C[(i+1)*p+j+3]=c7;
      C[(i+2)*p+j+0]=c8;  C[(i+2)*p+j+1]=c9;  C[(i+2)*p+j+2]=c10; C[(i+2)*p+j+3]=c11;
      C[(i+3)*p+j+0]=c12; C[(i+3)*p+j+1]=c13; C[(i+3)*p+j+2]=c14; C[(i+3)*p+j+3]=c15;
    }
    for (; j < p; ++j)
    {
      reg s0=0, s1=0, s2=0, s3=0;
      for (reg k = 0; k < n; ++k)
      {
        reg b  = B[k*p+j];
        reg a0 = A[(i+0)*n+k];
        reg a1 = A[(i+1)*n+k];
        reg a2 = A[(i+2)*n+k];
        reg a3 = A[(i+3)*n+k];
        s0 = s0 + a0*b; s1 = s1 + a1*b; s2 = s2 + a2*b; s3 = s3 + a3*b;
      }
      C[(i+0)*p+j]=s0; C[(i+1)*p+j]=s1; C[(i+2)*p+j]=s2; C[(i+3)*p+j]=s3;
    }
  }
  for (; i < m; ++i)
  {
    reg j = 0;
    for (; j + 3 < p; j = j + 4)
    {
      reg d0=0, d1=0, d2=0, d3=0;
      for (reg k = 0; k < n; ++k)
      {
        reg a  = A[i*n+k];
        reg b0 = B[k*p+j+0];
        reg b1 = B[k*p+j+1];
        reg b2 = B[k*p+j+2];
        reg b3 = B[k*p+j+3];
        d0 = d0 + a*b0; d1 = d1 + a*b1; d2 = d2 + a*b2; d3 = d3 + a*b3;
      }
      C[i*p+j+0]=d0; C[i*p+j+1]=d1; C[i*p+j+2]=d2; C[i*p+j+3]=d3;
    }
    for (; j < p; ++j)
    {
      reg c = 0;
      for (reg k = 0; k < n; ++k)
      {
        reg a = A[i*n+k];
        reg b = B[k*p+j];
        c = c + a*b;
      }
      C[i*p+j] = c;
    }
  }
}

#undef m
#undef n
#undef p

#define m case3_m
#define n case3_n
#define p case3_p

void gemm_case3(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  reg i = 0;
  for (; i + 3 < m; i = i + 4)
  {
    reg j = 0;
    for (; j + 3 < p; j = j + 4)
    {
      reg c0=0, c1=0, c2=0, c3=0, c4=0, c5=0, c6=0, c7=0;
      reg c8=0, c9=0, c10=0, c11=0, c12=0, c13=0, c14=0, c15=0;
      for (reg k = 0; k < n; ++k)
      {
        reg a0 = A[(i+0)*n+k];
        reg a1 = A[(i+1)*n+k];
        reg a2 = A[(i+2)*n+k];
        reg a3 = A[(i+3)*n+k];
        reg b0 = B[k*p+j+0];
        reg b1 = B[k*p+j+1];
        reg b2 = B[k*p+j+2];
        reg b3 = B[k*p+j+3];
        c0  = c0  + a0*b0; c1  = c1  + a0*b1; c2  = c2  + a0*b2; c3  = c3  + a0*b3;
        c4  = c4  + a1*b0; c5  = c5  + a1*b1; c6  = c6  + a1*b2; c7  = c7  + a1*b3;
        c8  = c8  + a2*b0; c9  = c9  + a2*b1; c10 = c10 + a2*b2; c11 = c11 + a2*b3;
        c12 = c12 + a3*b0; c13 = c13 + a3*b1; c14 = c14 + a3*b2; c15 = c15 + a3*b3;
      }
      C[(i+0)*p+j+0]=c0;  C[(i+0)*p+j+1]=c1;  C[(i+0)*p+j+2]=c2;  C[(i+0)*p+j+3]=c3;
      C[(i+1)*p+j+0]=c4;  C[(i+1)*p+j+1]=c5;  C[(i+1)*p+j+2]=c6;  C[(i+1)*p+j+3]=c7;
      C[(i+2)*p+j+0]=c8;  C[(i+2)*p+j+1]=c9;  C[(i+2)*p+j+2]=c10; C[(i+2)*p+j+3]=c11;
      C[(i+3)*p+j+0]=c12; C[(i+3)*p+j+1]=c13; C[(i+3)*p+j+2]=c14; C[(i+3)*p+j+3]=c15;
    }
    for (; j < p; ++j)
    {
      reg s0=0, s1=0, s2=0, s3=0;
      for (reg k = 0; k < n; ++k)
      {
        reg b  = B[k*p+j];
        reg a0 = A[(i+0)*n+k];
        reg a1 = A[(i+1)*n+k];
        reg a2 = A[(i+2)*n+k];
        reg a3 = A[(i+3)*n+k];
        s0 = s0 + a0*b; s1 = s1 + a1*b; s2 = s2 + a2*b; s3 = s3 + a3*b;
      }
      C[(i+0)*p+j]=s0; C[(i+1)*p+j]=s1; C[(i+2)*p+j]=s2; C[(i+3)*p+j]=s3;
    }
  }
  for (; i < m; ++i)
  {
    reg j = 0;
    for (; j + 3 < p; j = j + 4)
    {
      reg d0=0, d1=0, d2=0, d3=0;
      for (reg k = 0; k < n; ++k)
      {
        reg a  = A[i*n+k];
        reg b0 = B[k*p+j+0];
        reg b1 = B[k*p+j+1];
        reg b2 = B[k*p+j+2];
        reg b3 = B[k*p+j+3];
        d0 = d0 + a*b0; d1 = d1 + a*b1; d2 = d2 + a*b2; d3 = d3 + a*b3;
      }
      C[i*p+j+0]=d0; C[i*p+j+1]=d1; C[i*p+j+2]=d2; C[i*p+j+3]=d3;
    }
    for (; j < p; ++j)
    {
      reg c = 0;
      for (reg k = 0; k < n; ++k)
      {
        reg a = A[i*n+k];
        reg b = B[k*p+j];
        c = c + a*b;
      }
      C[i*p+j] = c;
    }
  }
}

#undef m
#undef n
#undef p