/* sched_common.h - Gantt chart and result table shared by fcfs.c, sjf.c and priority.c */
#include <stdio.h>

#define MAXSEG 64

static const char *seg_name[MAXSEG];
static int seg_start[MAXSEG], seg_end[MAXSEG], nseg = 0;

/* remember that "name" ran from start to end ("--" means the CPU is idle) */
static void add_segment(const char *name, int start, int end)
{
    seg_name[nseg] = name;
    seg_start[nseg] = start;
    seg_end[nseg] = end;
    nseg++;
}

/* one bar per segment, 3 characters per time unit */
static void print_gantt(void)
{
    printf("Gantt chart:\n|");
    for (int s = 0; s < nseg; s++) {
        int width = (seg_end[s] - seg_start[s]) * 3 - 1;
        int left = (width - 2) / 2;
        for (int i = 0; i < left; i++) putchar(' ');
        printf("%-2s", seg_name[s]);
        for (int i = left + 2; i < width; i++) putchar(' ');
        putchar('|');
    }
    /* the time labels start under each '|' of the bar above */
    char line[512];
    int len = sprintf(line, "%d", seg_start[0]), col = 0;
    for (int s = 0; s < nseg; s++) {
        col += (seg_end[s] - seg_start[s]) * 3;
        while (len < col) line[len++] = ' ';
        len += sprintf(line + len, "%d", seg_end[s]);
    }
    line[len] = '\0';
    printf("\n%s\n\n", line);
}

static void print_table(int n, const char *name[], const int arrival[], const int burst[],
                        const int start[], const int finish[])
{
    double tat_sum = 0, wait_sum = 0, resp_sum = 0;
    printf("Proc Arr Burst Start Finish  TAT  Wait  Resp\n");
    for (int i = 0; i < n; i++) {
        int tat = finish[i] - arrival[i];   /* turnaround = finish - arrival */
        int wait = tat - burst[i];          /* waiting    = turnaround - burst */
        int resp = start[i] - arrival[i];   /* response   = first run - arrival */
        printf("%-4s %3d %5d %5d %6d %4d %5d %5d\n", name[i], arrival[i], burst[i],
               start[i], finish[i], tat, wait, resp);
        tat_sum += tat;
        wait_sum += wait;
        resp_sum += resp;
    }
    printf("Average turnaround = %.2f  waiting = %.2f  response = %.2f\n",
           tat_sum / n, wait_sum / n, resp_sum / n);
}
