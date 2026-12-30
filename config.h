#define PATHLOGO "./cfetch.txt"

#define BRIGHTBLUE "\x1b[94m"
#define GREEN "\x1b[92m"

#define RESET "\x1b[0m"

#define ACCENT BRIGHTBLUE

#define FTDRW ACCENT, data, RESET

#define FTMEMT ACCENT "MemTotal:   " RESET 
#define FTMEMA ACCENT "MemAvail:   " RESET
#define FTCPUN ACCENT "CpuName:    " RESET
#define FTPRTN ACCENT "PrettyName: " RESET
#define FTKRNL ACCENT "Kernel:     " RESET

// no color

// #define FTDRW "", data, ""
// 
// #define FTMEMT "MemTotal:   "
// #define FTMEMA "MemAvail:   "
// #define FTCPUN "CpuName:    "
// #define FTPRTN "PrettyName: "
// #define FTKRNL "Kernel:     "
