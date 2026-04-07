#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Hello from container!\n");

    for(int i = 0; i < 5; i++) {
        printf("Running... %d\n", i);
        sleep(1);
    }

    return 0;
}
