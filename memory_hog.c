#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
    const int max_iterations = 10; //limit total allocations
    const int chunk_mb = 5; //allocate 5MB each time
    const int chunk_bytes = chunk_mb * 1024 * 1024;

    int count = 0;
    char *blocks[50]; //store pointers so memory isn't freed

    while(count < max_iterations) {
        blocks[count] = malloc(chunk_bytes);

        if (!blocks[count]) {
            printf("Memory allocation failed at iteration %d\n", count);
            break;
        }

        memset(blocks[count], 'A', chunk_bytes);

        count++;
        printf("Allocated %d MB total\n", count * chunk_mb);
        fflush(stdout);

        sleep(1);
    }

    printf("Memory hog finished safely\n");

    //optional: free memory at end
    for(int i = 0; i < count; i++) {
        free(blocks[i]);
    }

    return 0;
}