#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/utsname.h>

#include "config.h"

#define MAXS 128

#define max(x, y) (((x) > (y)) ? (x) : (y))

#define CLEAR() printf("\x1b[H\x1b[2J")
#define CLEARROW() printf("\r\x1b[2K")
#define GOTOYX(row, col) printf("\x1b[%d;%dH", (row) + 1, (col) + 1)

struct toparse
{
    char prettyname[MAXS];
    char cpumodelname[MAXS];
    char memtotal[MAXS];
    char memavail[MAXS];
};

int render(struct toparse *top, struct utsname *info)
{
    // print logo
    FILE *file = fopen(PATHLOGO, "r");
    if(file == NULL)
    {
        perror("fopen");
        return 1;
    }

    char data[MAXS];

    int rws = 0, cls = 0;

    while(fgets(data, MAXS, file) != NULL)
    {
        rws++;
        cls = max(cls, strlen(data));
        fputs(data, stdout);
    }

    int tpidx = ((rws > 5) ? rws - 5 : rws) / 2;

    GOTOYX(tpidx++, cls + 2);
    printf("%s %s\n", FTMEMT, top->memtotal);
    GOTOYX(tpidx++, cls + 2);
    printf("%s %s\n", FTMEMA, top->memavail);
    GOTOYX(tpidx++, cls + 2);
    printf("%s %s\n", FTCPUN, top->cpumodelname);
    GOTOYX(tpidx++, cls + 2);
    printf("%s %s\n", FTPRTN, top->prettyname);
    GOTOYX(tpidx++, cls + 2);
    printf("%s %s %s\n", FTKRNL, info->sysname, info->release);

    GOTOYX(max(rws, tpidx), 0);

    fclose(file);
    return 0;
}

int fetchcpumodelname(struct toparse *top)
{
    FILE *file = fopen("/proc/cpuinfo", "r");
    if(file == NULL)
    {
        perror("fopen");
        return 1;
    }

    char data[MAXS];

    while(fgets(data, MAXS, file) != NULL)
    {
        if(strncmp(data, "model name", 10) == 0)
        {
            size_t len = strlen(data);
            memcpy(top->cpumodelname, data + 13, len - 14);
            top->cpumodelname[len-14] = '\0';
            break;
        }
    }

    fclose(file);
    return 0;
}

int fetchprettyname(struct toparse *top)
{
    FILE *file = fopen("/etc/os-release", "r");
    if(file == NULL)
    {
        perror("fopen");
        return 1;
    }

    char data[MAXS];

    while(fgets(data, MAXS, file) != NULL)
    {
        if(strncmp(data, "PRETTY_NAME", 11) == 0)
        {
            size_t len = strlen(data);
            memcpy(top->prettyname, data + 12, len - 13);

            int temp = 13;
            if(top->prettyname[0] == '"')
            {
                memmove(top->prettyname, top->prettyname + 1, len - 14);
                temp = 15;
            }

            top->prettyname[len - temp] = '\0';
            break;
        }
    }

    fclose(file);
    return 0;
}

int fetchmeminfo(struct toparse *top)
{
    FILE *file = fopen("/proc/meminfo", "r");
    if(file == NULL)
    {
        perror("fopen");
        return 1;
    }

    char data[MAXS];
    char *p = NULL;

    while(fgets(data, MAXS, file) != NULL)
    {
        if(strncmp(data, "MemTotal", 8) == 0) p = top->memtotal;
        if(strncmp(data, "MemAvailable", 12) == 0) p = top->memavail;

        if(p != NULL)
        {
            size_t len = strlen(data);

            int st = 0;
            for(int i = 13; i < len; i++)
            {
                if(data[i] != ' ' && data[i - 1] == ' ')
                {
                    st = i;
                    break;
                }
            }

            memcpy(p, data + st, len - st - 1);
            p[len - st - 1] = '\0';
            p = NULL;
        }

    }

    fclose(file);
    return 0;
}

int main(void) 
{
    struct utsname info;

    if(uname(&info) != 0) 
    {
        perror("uname");
        return 1;
    }

    struct toparse top;
    fetchprettyname(&top);
    fetchcpumodelname(&top);
    fetchmeminfo(&top);

    CLEAR();
    render(&top, &info);

    return 0;
}
