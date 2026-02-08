#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    if(argc < 3){
        printf("Su dung: add <so1> <so2>\n");
        exit(1);
    }

    // atoi là hàm chuyển từ chuỗi sang số có sẵn trong user/user.h
    int a = atoi(argv[1]);
    int b = atoi(argv[2]);

    printf("%d + %d = %d\n", a, b, a + b);
    exit(0);
}