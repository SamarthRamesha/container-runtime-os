#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>
#include <sys/mount.h>
#include <stdlib.h>
#include <sys/stat.h>

// ===============================
// STRUCT FOR METADATA
// ===============================
typedef struct {
    int id;
    pid_t pid;
    time_t start_time;
    char state[20];
} Container;

// ===============================
// MAIN FUNCTION
// ===============================
int main()
{
    // Container root filesystems
    char *rootfs_paths[] = {
        "../rootfs-alpha",
        "../rootfs-beta",
        "../rootfs-gamma"
    };

    int n = 3;

    Container containers_meta[10];

    // ===============================
    // CREATE CONTAINERS
    // ===============================
    for(int i = 0; i < n; i++)
    {
        pid_t pid = fork();

        if(pid < 0)
        {
            perror("Fork failed");
            return 1;
        }

        if(pid == 0)
        {
            // ===============================
            // CHILD PROCESS = CONTAINER
            // ===============================
            printf("[Container %d] Started\n", i);

            // Step 1: isolate filesystem
            if(chroot(rootfs_paths[i]) != 0)
            {
                perror("chroot failed");
                exit(1);
            }

            // Step 2: move to new root
            chdir("/");

            // Step 3: create /proc
            mkdir("/proc", 0555);

            // Step 4: mount /proc
            #ifdef __linux__
                mkdir("/proc", 0555);

                if(mount("proc", "/proc", "proc", 0, NULL) != 0)
                {
                    perror("mount failed");
                }
            #else
                printf("Skipping /proc mount (not supported on macOS)\n");
            #endif

            // Step 5: run program inside container
            char *args[] = {"/test_program", NULL};
            execvp(args[0], args);

            perror("exec failed");
            exit(1);
        }
        else
        {
            // ===============================
            // PARENT PROCESS = SUPERVISOR
            // ===============================
            containers_meta[i].id = i;
            containers_meta[i].pid = pid;
            containers_meta[i].start_time = time(NULL);
            strcpy(containers_meta[i].state, "running");

            printf("[Supervisor] Started Container %d (PID: %d)\n", i, pid);
        }
    }

    // ===============================
    // PRINT METADATA
    // ===============================
    printf("\n=== Container Metadata ===\n");
    for(int i = 0; i < n; i++)
    {
        printf("Container %d | PID: %d | State: %s\n",
            containers_meta[i].id,
            containers_meta[i].pid,
            containers_meta[i].state);
    }

    // ===============================
    // WAIT FOR ANY CHILD (NO ZOMBIES)
    // ===============================
    int finished = 0;

    while(finished < n)
    {
        pid_t done_pid = waitpid(-1, NULL, 0);

        if(done_pid > 0)
        {
            for(int i = 0; i < n; i++)
            {
                if(containers_meta[i].pid == done_pid)
                {
                    strcpy(containers_meta[i].state, "exited");
                    printf("[Supervisor] Container %d (PID %d) exited\n",
                           containers_meta[i].id, done_pid);
                    break;
                }
            }

            finished++;
        }
    }

    // ===============================
    // FINAL STATUS
    // ===============================
    printf("\n=== Final Container States ===\n");
    for(int i = 0; i < n; i++)
    {
        printf("Container %d | PID: %d | State: %s\n",
            containers_meta[i].id,
            containers_meta[i].pid,
            containers_meta[i].state);
    }

    return 0;
}