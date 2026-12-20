/* fcfs.c - First-Come, First-Served (non-preemptive)
 * Abdurrahman Gozen - 230408029 - CMP301 Lab 11 */
#include "sched_common.h"

#include "jobs.h"

int main(void)
{
    int start[N], finish[N], done[N] = { 0 };
    int t = 0;

    for (int k = 0; k < N; k++) {
        /* FCFS: the earliest arrival that has not run yet */
        int pick = -1;
        for (int i = 0; i < N; i++)
            if (!done[i] && (pick < 0 || arrival[i] < arrival[pick])) pick = i;

        if (t < arrival[pick]) {                /* nobody is ready: the CPU is idle */
            add_segment("--", t, arrival[pick]);
            t = arrival[pick];
        }
        start[pick] = t;
        t += burst[pick];
        finish[pick] = t;
        done[pick] = 1;
        add_segment(name[pick], start[pick], finish[pick]);
    }

    print_gantt();
    print_table(N, name, arrival, burst, start, finish);
    return 0;
}
