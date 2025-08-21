#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

// Function to get RSS (Resident Set Size) memory usage
// from /proc/<pid>/status
long get_process_rss_kb(pid_t pid)
{
    char path[256];
    sprintf(path, "/proc/%d/status", pid);

    FILE *f = fopen(path, "r");
    if (f == NULL)
    {
        perror("Failed to open /proc/<pid>/status");
        return -1;
    }

    char line[256];
    long rss_kb = -1;

    // read file line by line
    while (fgets(line, sizeof(line), f) != NULL)
    {
        // look for "VmRSS:" line
        if (strstr(line, "VmRSS:") != NULL)
        {
            char *token = strtok(line, " ");
            token = strtok(NULL, " "); // skip "VmRSS:"
            if (token != NULL)
            {
                rss_kb = atol(token);
                break;
            }
        }
    }
    fclose(f);
    return rss_kb;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <PID> [interval in seconds]\n", argv[0]);
        fprintf(stderr, " <PID>: Process ID to monitor\n");
        fprintf(stderr, " [interval in seconds]: Optional interval to refresh memory usage (default is 1)\n");
        return 1; // Exit with error
    }

    pid_t pid = (pid_t)atoi(argv[1]);
    int interval = 1;

    if (argc >= 3)
    {
        interval = atoi(argv[2]);
        if (interval <= 0)
        {
            fprintf(stderr, "Invalid interval. Using default of 1 second.\n");
            return 1; // Exit with error
        }
    }

    printf("Monitoring PID: %d, interval: %d seconds. Press Ctrl+C to stop\n", pid, interval);
    printf("Time (s)   | RSS (KB) | RSS (MB)\n");
    printf("--------------------------------\n");

    long current_time_s = 0;

    while (1)
    {
        long rss_kb = get_process_rss_kb(pid);
        if (rss_kb == -1)
        {
            fprintf(stderr, "Failed to get memory usage for PID %d\n", pid);
            return 1; // Exit with error
        }

        double rss_mb = (double)rss_kb / 1024.0;

        printf("%-10ld | %-8ld | %-8.2f\n", current_time_s, rss_kb, rss_mb);
        fflush(stdout);

        sleep(interval);
        current_time_s += interval;
    }

    return 0; // Exit successfully
}