### EXP-3
## CPU SCHEDULING
#include <stdio.h>

#define MAX 100

struct Process {
    int pid, bt, at, priority;
    int ct, wt, tat, rt;
};

struct Process p[MAX];

void display(int n, char name[]) {
    int i, totalWT = 0, totalTAT = 0;

    printf("\n--- %s Scheduling ---\n", name);
    printf("\nPID\tAT\tBT\tCT\tWT\tTAT\n");

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i].pid, p[i].at, p[i].bt,
        p[i].ct, p[i].wt, p[i].tat);

        totalWT += p[i].wt;
        totalTAT += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f",
           (float)totalWT / n);
    printf("\nAverage Turnaround Time = %.2f\n",
           (float)totalTAT / n);
}

void fcfs(int n) {
    int i, j, time = 0;
    struct Process temp;

    for(i = 0; i < n; i++)
        for(j = i + 1; j < n; j++)
            if(p[i].at > p[j].at) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }

    for(i = 0; i < n; i++) {
        if(time < p[i].at)
            time = p[i].at;

        time += p[i].bt;
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }

    display(n, "FCFS");
}

void sjf(int n) {
    int done[MAX] = {0};
    int time = 0, count = 0, i, k;

    while(count < n) {
        k = -1;

        for(i = 0; i < n; i++) {
            if(!done[i] && p[i].at <= time) {
                if(k == -1 || p[i].bt < p[k].bt)
                    k = i;
            }
        }

        if(k == -1) {
            time++;
            continue;
        }

        time += p[k].bt;
        p[k].ct = time;
        p[k].tat = time - p[k].at;
        p[k].wt = p[k].tat - p[k].bt;

        done[k] = 1;
        count++;
    }

    display(n, "SJF");
}

void priorityScheduling(int n) {
    int done[MAX] = {0};
    int time = 0, count = 0, i, k;

    while(count < n) {
        k = -1;

        for(i = 0; i < n; i++) {
            if(!done[i] && p[i].at <= time) {
                if(k == -1 ||
                   p[i].priority < p[k].priority)
                    k = i;
            }
        }

        if(k == -1) {
            time++;
            continue;
        }

        time += p[k].bt;
        p[k].ct = time;
        p[k].tat = time - p[k].at;
        p[k].wt = p[k].tat - p[k].bt;

        done[k] = 1;
        count++;
    }

    display(n, "Priority");
}

void roundRobin(int n, int quantum) {
    int rem[MAX], queue[10000];
    int front = 0, rear = 0;
    int time = 0, completed = 0;
    int i, k;

    for(i = 0; i < n; i++) {
        rem[i] = p[i].bt;
        p[i].rt = 0;
    }

    while(completed < n) {

        for(i = 0; i < n; i++) {
            if(p[i].at <= time && rem[i] > 0 &&
               p[i].rt == 0) {
                queue[rear++] = i;
                p[i].rt = 1;
            }
        }

        if(front == rear) {
            time++;
            continue;
        }

        k = queue[front++];

        if(rem[k] > quantum) {
            time += quantum;
            rem[k] -= quantum;
        } else {
            time += rem[k];
            rem[k] = 0;

            p[k].ct = time;
            p[k].tat = time - p[k].at;
            p[k].wt = p[k].tat - p[k].bt;
            completed++;
        }

        for(i = 0; i < n; i++) {
            if(p[i].at <= time && rem[i] > 0 &&
               p[i].rt == 0) {
                queue[rear++] = i;
                p[i].rt = 1;
            }
        }

        if(rem[k] > 0)
            queue[rear++] = k;
    }

    display(n, "Round Robin");
}

int main() {
    int n, i, choice, quantum;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("\nEnter Burst Time, Arrival Time and Priority for P%d: ",
               i + 1);
        scanf("%d%d%d",
              &p[i].bt, &p[i].at, &p[i].priority);
    }

    do {
        printf("\n\n--- CPU SCHEDULING ---");
        printf("\n1. FCFS");
        printf("\n2. SJF");
        printf("\n3. Priority Scheduling");
        printf("\n4. Round Robin");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                fcfs(n);
                break;

            case 2:
                sjf(n);
                break;

            case 3:
                priorityScheduling(n);
                break;

            case 4:
                printf("Enter Time Quantum: ");
                scanf("%d", &quantum);

                if(quantum > 0)
                    roundRobin(n, quantum);
                else
                    printf("Invalid Time Quantum");
                break;

            case 5:
                printf("Exiting Program");
                break;

            default:
                printf("Invalid Choice");
        }

    } while(choice != 5);

    return 0;
}
![output](opa.png)
![output](opc.png)