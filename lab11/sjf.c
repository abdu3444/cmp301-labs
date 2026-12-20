/* sjf.c - Shortest-Job-First (non-preemptive)
 * Abdurrahman Gozen - 230408029 - CMP301 Lab 11 */
#include "sched_common.h"

#include "jobs.h"

int main(void)
{
    int start[N], finish[N], done[N] = { 0 };
    int t = 0;

    for (int k = 0; k < N; k++) {
        int pick = -1;                                  /* shortest burst among ARRIVED jobs */
        for (int i = 0; i < N; i++)
            if (!done[i] && arrival[i] <= t &&
                (pick < 0 || burst[i] < burst[pick])) pick = i;
        if (pick < 0) {                                 /* nobody has arrived: CPU is idle */
            int next = -1;
            for (int i = 0; i < N; i++)
                if (!done[i] && (next < 0 || arrival[i] < arrival[next])) next = i;
            add_segment("--", t, arrival[next]);
            t = arrival[next];
            k--;
            continue;                                   /* choose again at the new time */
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
