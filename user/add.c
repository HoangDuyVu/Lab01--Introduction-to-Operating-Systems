#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    if(argc < 3){
        printf("Usage: add <num1> <num2>\n");
        exit(1);
    }

    // atoi converts string to integer, available in user/user.h
    int a = atoi(argv[1]);
    int b = atoi(argv[2]);

    printf("%d + %d = %d\n", a, b, a + b);
    exit(0);
}