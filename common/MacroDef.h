//MacroDef.h :
#pragma once

#define SAFE_DELETE(p) if (p) { delete p; p = nullptr; }
#define SAFE_DELETE_ARRAY(parray) if(parray) { delete[] parray; parray=nullptr; }

//usage: struct sss {...}PACKED_ALIGN(n);
#define PACKED_ALIGN(n) __attribute__((packed, aligned(n))) 

//usage: struct sss {...}ALIGN_OF(n);
#define ALIGN_OF(n)  __attribute__((__aligned__(8)))

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#ifndef EPSILON
#define EPSILON			(1e-6) //0.000001, 交易系统中两个数相差 <= EPSILON 认为相等
#endif

#ifndef DOUBLEMAX
#define DOUBLEMAX		(1e15) //一千万亿
#endif

#define  MAX_PRICE			(9999999.99)

//太大的值修正为0
#define FIX_TO_ZERO(x)		((x > DOUBLEMAX)? 0: x)

