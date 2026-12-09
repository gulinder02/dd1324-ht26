#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int rows;
    int cols;
    int max_value;
    int **grey_value;
} PGM;

char convert_gray_to_char(int value) {
    switch (value) {
        case 0 ... 25: return ' ';
        case 26 ... 50: return '.';
        case 51 ... 75: return ':';
        case 76 ... 100: return '-';
        case 101 ... 125: return '=';
        case 126 ... 150: return '+';
        case 151 ... 175: return '*';
        case 176 ... 200: return '#';
        case 201 ... 225: return '&';
        case 226 ... 250: return '%';
        case 251 ... 255: return '@';
        default: return '?'; // For values outside the expected range
    }
}

int read_header(FILE *f, PGM *pgm)
{
    char magic_number[3];
    fscanf(f, "%2s", magic_number);
    if (fscanf(f, "%d %d", &pgm->cols, &pgm->rows) != 2) {
        fprintf(stderr, "Error: Invalid PGM header format.\n");
        return 0;
    }
    if (fscanf(f, "%d", &pgm->max_value) != 1) {
        fprintf(stderr, "Error: Invalid PGM header format.\n");
        return 0;
    }

    // returns true if the header is valid, false otherwise
    return pgm->rows > 0 && pgm->cols > 0 && pgm->max_value > 0;
}

int * decompress_line(int *compressed_line, int compressed_size, int *decompressed_size) 
{
    if (compressed_size <= 0) {
        *decompressed_size = 0;
        return NULL;
    }

    // Calculate the size of the decompressed line
    int size = 0;
    for (int i = 0; i < compressed_size; i += 2) {
        size += compressed_line[i]; // count
    }

    // Allocate memory for the decompressed line
    int *decompressed_line = malloc(size * sizeof(int));
    if (!decompressed_line) {
        fprintf(stderr, "Error: Unable to allocate memory for decompressed line.\n");
        *decompressed_size = 0;
        return NULL;
    }

    // Fill the decompressed line based on the compressed data
    int index = 0;
    for (int i = 0; i < compressed_size; i += 2) {
        int count = compressed_line[i];
        int value = compressed_line[i + 1];
        for (int j = 0; j < count; j++) {
            decompressed_line[index++] = value;
        }
    }

    *decompressed_size = size;
    return decompressed_line;
    }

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

    // 1 Open the compressed file
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        return 1;
    }
    
    // 2. Read the header of the compressed file
    PGM pgm = {0, 0, 0, NULL};
    if (fscanf(file, "%d %d", &pgm.cols, &pgm.rows) != 2 ||
        pgm.cols <= 0 || pgm.rows <= 0) {
        fprintf(stderr, "Error: Invalid compressed file format.\n");
        fclose(file);
        return 1;
    }

    // 3. Read the number of compressed sequences
    int compressed_sequences = 0;
    if (fscanf(file, "%d", &compressed_sequences) != 1 ||
        compressed_sequences < pgm.rows) {
        fprintf(stderr, "Error: Invalid compressed file format.\n");
        fclose(file);
        return 1;

    }
    // 4. Create a 2D array to hold the pixel data
    pgm.grey_value = malloc(pgm.rows * sizeof(int *));
    for (int i = 0; i < pgm.rows; i++) {
        pgm.grey_value[i] = malloc(pgm.cols * sizeof(int));
    }

    // 5. Read the compressed data and decompress each line
    for (int i = 0; i < pgm.rows; i++) {
        int compressed_size = 0;
        int decompressed_width = 0;
        int *compressed_line = malloc((size_t)pgm.cols * 2 * sizeof(int));
        if (!compressed_line) {
            fprintf(stderr, "Error: Unable to allocate memory for compressed line.\n");
            fclose(file);
            return 1;
        }

        while (decompressed_width < pgm.cols) {
            int count;
            int value;
            if (fscanf(file, "%d %d", &count, &value) != 2 ||
                count <= 0 || count > pgm.cols - decompressed_width) {
                fprintf(stderr, "Error: Invalid compressed file format.\n");
                free(compressed_line);
                fclose(file);
                return 1;
            }
            compressed_line[compressed_size++] = count;
            compressed_line[compressed_size++] = value;
            decompressed_width += count;
        }

        // Decompress the line
        int decompressed_size = 0;
        int *decompressed_line = decompress_line(compressed_line, compressed_size, &decompressed_size);
        if (!decompressed_line) {
            fprintf(stderr, "Error: Failed to decompress line %d.\n", i);
            free(compressed_line);
            fclose(file);
            return 1;
        }

        // Copy the decompressed line to the pgm image
        for (int j = 0; j < pgm.cols && j < decompressed_size; j++) {
            pgm.grey_value[i][j] = decompressed_line[j];
        }

        free(compressed_line);
        free(decompressed_line);
    }

    // 6. Display the pgm image but only every scale_factor-th pixel in both dimensions
    for (int i = 0; i < pgm.rows; i += scale_factor) {
        for (int j = 0; j < pgm.cols; j += scale_factor) {
            printf("%c ", convert_gray_to_char(pgm.grey_value[i][j]));
        }
        printf("\n");
    }


    return 0;
}