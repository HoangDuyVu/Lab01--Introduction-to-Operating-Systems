#include "kernel/types.h" // Các định nghĩa kiểu dữ liệu [cite: 95]
#include "kernel/stat.h"  // Các cấu trúc trạng thái tập tin [cite: 95]
#include "user/user.h"    // Các nguyên mẫu hàm hệ thống (printf, exit...) [cite: 96]

int main(int argc, char *argv[]) 
{
    printf("Hello, xv6!\n"); 
    exit(0);                 
}