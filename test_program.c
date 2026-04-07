#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Hello from container!\n");
    while(1) {
        printf("Running...\n");
        sleep(2);
    }
    return 0;
}
