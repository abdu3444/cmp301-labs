/* jobs.h - the job sets used in Lab 11 (choose one with -D when compiling)
 *   default        : lab job set (Part A)
 *   -DTEXTBOOK     : homework 1, P1(0,8) P2(1,4) P3(2,9) P4(3,5)
 *   -DCONVOY       : Part D, three jobs at time 0, long job first (24, 3, 3)
 *   -DCONVOY_SWAP  : Part D, the same jobs with the long job last (3, 3, 24) */
#if defined(TEXTBOOK)
#define N 4
const char *name[N] = { "P1", "P2", "P3", "P4" };
int arrival[N]      = {  0,    1,    2,    3   };
int burst[N]        = {  8,    4,    9,    5   };
int prio[N]         = {  2,    1,    3,    2   };
#elif defined(CONVOY)
#define N 3
const char *name[N] = { "P1", "P2", "P3" };
int arrival[N]      = {  0,    0,    0   };
int burst[N]        = { 24,    3,    3   };
int prio[N]         = {  1,    1,    1   };
#elif defined(CONVOY_SWAP)
#define N 3
const char *name[N] = { "P1", "P2", "P3" };
int arrival[N]      = {  0,    0,    0   };
int burst[N]        = {  3,    3,   24   };
int prio[N]         = {  1,    1,    1   };
#else
#define N 4
const char *name[N] = { "P1", "P2", "P3", "P4" };
int arrival[N]      = {  0,    2,    4,    5   };
int burst[N]        = {  7,    4,    1,    4   };
int prio[N]         = {  2,    1,    3,    2   };   /* used only by priority.c */
#endif
