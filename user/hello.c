#include "kernel/types.h" // Data type definitions [cite: 95]
#include "kernel/stat.h"  // File status structures [cite: 95]
#include "user/user.h"    // System call prototypes (printf, exit...) [cite: 96]

int main(int argc, char *argv[]) 
{
    printf("Hello, xv6!\n"); 
    exit(0);                 
}