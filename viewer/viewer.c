#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	printf("Viewer started\n");
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename> [<scale_factor>]\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];

    // If we have a scale factor argument, we can read it here. If not, we can default to 1 (no scaling).
    int scale_factor = argc >= 3 ? atoi(argv[2]) : 1;

    printf("Using scale factor: %d\n", scale_factor);

    return 0;
}
