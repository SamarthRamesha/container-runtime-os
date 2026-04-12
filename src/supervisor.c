//(Samarth)
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <signal.h>

//container metadata (Samarth)
typedef struct {
    int id;
    pid_t pid;
    time_t start_time;
    char state[20];
    int restart_count;
} Container;

Container containers[3];
int n = 3;

//root filesystem paths (Samarth)
char *rootfs_paths[] = {
    "rootfs-alpha",
    "rootfs-beta",
    "rootfs-gamma"
};

//signal handling flag (Ritesh)
int shutdown_flag = 0;

// Signal Handling (Ritesh)
void handle_signal(int sig)
{
    shutdown_flag = 1;
}

//container creation and execution (Samarth)
void start_container(int i)
{
    pid_t pid = fork();

    if(pid < 0)
    {
        perror("Fork failed");
        return;
    }

    if(pid == 0)
    {
        printf("[Container %d] Starting...\n", i);
        printf("[Container %d] Running program...\n", i);

        //program execution (execvp) (Samarth)
        char path[100];
        sprintf(path, "%s/test_program", rootfs_paths[i]);

        char *args[] = {path, NULL};
        execvp(path, args);
        execvp(args[0], args);

        perror("exec failed");
        exit(1);
    }
    else
    {
        //metadata tracking (Samarth)
        containers[i].pid = pid;
        containers[i].start_time = time(NULL);
        strcpy(containers[i].state, "running");

        printf("[Supervisor] Started Container %d (PID: %d)\n", i, pid);
    }
}

//main supervisor logic
int main()
{
    //signal setup (Ritesh)
    signal(SIGINT, handle_signal);

    // container initialization (Samarth)
    for(int i = 0; i < n; i++)
    {
        containers[i].id = i;
        containers[i].restart_count = 0;
        strcpy(containers[i].state, "stopped");

        start_container(i);
    }

    //monitoring and restart logic (Ritesh)
    while(!shutdown_flag)
    {
        for(int i = 0; i < n; i++)
        {
            if(containers[i].pid <= 0)
                continue;

            int status;
            pid_t result = waitpid(containers[i].pid, &status, WNOHANG);

            if(result == 0)
                continue;

            if(result > 0)
            {
                printf("[Supervisor] Container %d exited\n", i);

                strcpy(containers[i].state, "exited");
                containers[i].pid = -1;

                //restart mechanism (Ritesh)
                if(containers[i].restart_count < 2)
                {
                    printf("[Supervisor] Restarting Container %d...\n", i);
                    containers[i].restart_count++;

                    sleep(1);
                    start_container(i);
                }
            }
        }

        sleep(1);
    }

    //graceful shutdown (Ritesh)
    printf("\n[Supervisor] Shutting down...\n");

    for(int i = 0; i < n; i++)
    {
        if(containers[i].pid > 0)
        {
            kill(containers[i].pid, SIGKILL);
            waitpid(containers[i].pid, NULL, 0);
        }
    }

    printf("[Supervisor] All containers stopped\n");

    return 0;
}