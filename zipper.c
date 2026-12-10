#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    int rows;
    int cols;
    int max_value;
    int **grey_value;
} PGM;

static void skip_whitespace_and_comments(FILE *f) {
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (isspace((unsigned char)c)) {
            continue;
        }
        if (c == '#') {
            while ((c = fgetc(f)) != EOF && c != '\n') {
            }
            continue;
        }
        ungetc(c, f);
        return;
    }
}

// Function to read the header of a PGM file
// Returns 1 on success, 0 on failure
// The function reads the magic number, dimensions, and maximum pixel value from the file
int read_header(FILE *f, PGM *pgm) {
    char magic_number[3];

    if (fscanf(f, "%2s", magic_number) != 1 || magic_number[0] != 'P' ||
        magic_number[1] != '2') {
        fprintf(stderr, "Error: Invalid PGM header format.\n");
        return 0;
    }

    skip_whitespace_and_comments(f);
    if (fscanf(f, "%d", &pgm->cols) != 1) {
        fprintf(stderr, "Error: Invalid PGM header format.\n");
        return 0;
    }

    skip_whitespace_and_comments(f);
    if (fscanf(f, "%d", &pgm->rows) != 1) {
        fprintf(stderr, "Error: Invalid PGM header format.\n");
        return 0;
    }

    skip_whitespace_and_comments(f);
    if (fscanf(f, "%d", &pgm->max_value) != 1) {
        fprintf(stderr, "Error: Invalid PGM header format.\n");
        return 0;
    }

    if (pgm->rows <= 0 || pgm->cols <= 0 || pgm->max_value <= 0) {
        fprintf(stderr, "Error: Invalid PGM dimensions or maximum value.\n");
        return 0;
    }

    return 1;
}

int **create_2d_array(int rows, int cols) {
    int **array = malloc((size_t)rows * sizeof(*array));
    if (!array) {
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        array[i] = malloc((size_t)cols * sizeof(*array[i]));
        if (!array[i]) {
            for (int j = 0; j < i; j++) {
                free(array[j]);
            }
            free(array);
            return NULL;
        }
    }

    return array;
}

int *compress_line(int *line, int size, int *compressed_size,
                   int *compressed_sequences) {
    if (!line || size <= 0 || !compressed_size) {
        if (compressed_size) {
            *compressed_size = 0;
        }
        return NULL;
    }

    int *compressed_line = malloc((size_t)(2 * size) * sizeof(*compressed_line));
    if (!compressed_line) {
        *compressed_size = 0;
        return NULL;
    }

    int count = 1;
    int current_value = line[0];
    int index = 0;

    for (int i = 1; i < size; i++) {
        if (line[i] == current_value) {
            count++;
        } else {
            compressed_line[index++] = count;
            compressed_line[index++] = current_value;
            current_value = line[i];
            count = 1;
        }
    }

    compressed_line[index++] = count;
    compressed_line[index++] = current_value;

    *compressed_size = index;
    if (compressed_sequences) {
        int sequences = index / 2;
        *compressed_sequences += sequences;
    }

    return compressed_line;
}

int arrayfill(int **array, int rows, int cols, FILE *f) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (fscanf(f, "%d", &array[i][j]) != 1) {
                return 0;
            }
        }
    }
    return 1;
}

void arraydisplay(int **array, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}

static void free_2d_array(int **array, int rows) {
    if (!array) {
        return;
    }
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }
    free(array);
}

int main(int argc, char *argv[]) {
    printf("Zipper started\n");
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    PGM pgm = {0, 0, 0, NULL};

    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open input file %s\n", filename);
        return 1;
    }

    if (!read_header(file, &pgm)) {
        fclose(file);
        return 1;
    }

    pgm.grey_value = create_2d_array(pgm.rows, pgm.cols);
    if (!pgm.grey_value) {
        fprintf(stderr, "Error: Unable to allocate memory for PGM grey_value.\n");
        fclose(file);
        return 1;
    }

    if (!arrayfill(pgm.grey_value, pgm.rows, pgm.cols, file)) {
        fprintf(stderr, "Error: Invalid PGM pixel data.\n");
        free_2d_array(pgm.grey_value, pgm.rows);
        fclose(file);
        return 1;
    }

    arraydisplay(pgm.grey_value, pgm.rows, pgm.cols);

    int compressed_sequences = 0;
    int **compressed_lines = create_2d_array(pgm.rows, 2 * pgm.cols);
    if (!compressed_lines) {
        fprintf(stderr, "Error: Unable to allocate memory for compressed data.\n");
        free_2d_array(pgm.grey_value, pgm.rows);
        fclose(file);
        return 1;
    }

    // Calloc to initialize compressed_sizes to zero
    int *compressed_sizes = calloc((size_t)pgm.rows, sizeof(*compressed_sizes));
    if (!compressed_sizes) {
        fprintf(stderr, "Error: Unable to allocate memory for compressed sizes.\n");
        free_2d_array(compressed_lines, pgm.rows);
        free_2d_array(pgm.grey_value, pgm.rows);
        fclose(file);
        return 1;
    }

    for (int i = 0; i < pgm.rows; i++) {
        int compressed_size = 0;
        int *compressed_line = compress_line(pgm.grey_value[i], pgm.cols,
                                               &compressed_size,
                                               &compressed_sequences);
        if (!compressed_line) {
            fprintf(stderr, "Error: Compression failed for line %d.\n", i);
            free(compressed_sizes);
            free_2d_array(compressed_lines, pgm.rows);
            free_2d_array(pgm.grey_value, pgm.rows);
            fclose(file);
            return 1;
        }

        printf("Compressed line %d: ", i);
        compressed_sizes[i] = compressed_size;
        for (int j = 0; j < compressed_size; j++) {
            compressed_lines[i][j] = compressed_line[j];
            printf("%d ", compressed_line[j]);
        }
        printf("\n");
        free(compressed_line);
    }

    char output_filename[128];
    snprintf(output_filename, sizeof(output_filename), "%s.zip", filename);
    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        fprintf(stderr, "Error: Unable to create output file %s\n", output_filename);
        free(compressed_sizes);
        free_2d_array(compressed_lines, pgm.rows);
        free_2d_array(pgm.grey_value, pgm.rows);
        fclose(file);
        return 1;
    }

    fprintf(output_file, "%d %d\n", pgm.cols, pgm.rows);
    fprintf(output_file, "%d\n", compressed_sequences);
    for (int i = 0; i < pgm.rows; i++) {
        for (int j = 0; j < compressed_sizes[i]; j++) {
            fprintf(output_file, "%d ", compressed_lines[i][j]);
        }
        fprintf(output_file, "\n");
    }

    free(compressed_sizes);
    free_2d_array(compressed_lines, pgm.rows);
    free_2d_array(pgm.grey_value, pgm.rows);
    fclose(file);
    fclose(output_file);

    printf("Compression completed. Total compressed sequences: %d\n", compressed_sequences);

    return 0;
}
