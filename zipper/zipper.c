#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

typedef struct {
    int rows;
    int cols;
    int max_value;
    int **grey_value;
} PGM;

// Skip whitespace and comments in the PGM file
static void skip_whitespace_and_comments(FILE *f) {
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (isspace(c)) {
            continue; // Skip whitespace
        } else if (c == '#') {
            // Skip comment line
            while ((c = fgetc(f)) != EOF && c != '\n');
        } else {
            ungetc(c, f); // Put back the non-whitespace character
            break;
        }
    }
}

int read_header(FILE *f, PGM *pgm) 
{
    char magic_number[3];
    fscanf(f, "%2s", magic_number);
    skip_whitespace_and_comments(f);
    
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

int ** create_2d_array(int rows, int cols) 
{
    int **array = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        array[i] = malloc(cols * sizeof(int));
    }
    return array;
}

int * compress_line(int *line, int size, int *compressed_size, int *compressed_sequences) 
{
    if (size <= 0) {
        *compressed_size = 0;
        printf("Error: Size of the line must be greater than 0.\n");
        return NULL;
    }
    // in WCS the compressed line can be at most twice the size of the original line hahah
    int *compressed_line = malloc(2 * size * sizeof(int));
    *compressed_size = 0;

    // kanske behövs lite felhantering här om 

    // maybe 1. Amount of times a number is repeated
    // before interruption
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
            (*compressed_sequences)++;
        }
    }

    // FLush the last value and its count
    compressed_line[index++] = count; // +1 to include the first occurrence
    compressed_line[index++] = current_value;
    (*compressed_sequences)++;
    // We want the caller to know the size of the compressed line, so we set the value of compressed_size
    *compressed_size = index;
    return compressed_line;
}

void arrayfill(int **array, int rows, int cols, FILE *f) 
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            fscanf(f, "%d", &array[i][j]);
        }
    }
}

void arraydisplay(int **array, int rows, int cols) 
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) 
{   
    printf("Zipper started\n");
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];

    PGM pgm = {0, 0, 0, NULL};

    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        return 1;
    }

    // 1. Read the header of the PGM file
    if (!read_header(file, &pgm)) {
        fprintf(stderr, "Error: Invalid PGM file format.\n");
        fclose(file);
        return 1;
    }

    // 2. Create a 2D array to hold the pixel data
    pgm.grey_value = create_2d_array(pgm.rows, pgm.cols);
    if (!pgm.grey_value) {
        fprintf(stderr, "Error: Unable to allocate memory for PGM grey_value.\n");
        fclose(file);
        return 1;
    }

    // 3. Fill the 2D array with pixel data
    arrayfill(pgm.grey_value, pgm.rows, pgm.cols, file);

    // 4. Display the pixel data
    arraydisplay(pgm.grey_value, pgm.rows, pgm.cols);

    // 5. Compress each line of the pixel data and display the compressed lines
    int compressed_sequences = 0;

    for (int i = 0; i < pgm.rows; i++) {
        int compressed_size = 0;
        int *compressed_line = compress_line(pgm.grey_value[i], pgm.cols, &compressed_size, &compressed_sequences);
        if (compressed_line) {
            printf("Compressed line %d: ", i);
            for (int j = 0; j < compressed_size; j++) {
                printf("%d ", compressed_line[j]);
            }
            printf("\n");
            free(compressed_line);
        } else {
            fprintf(stderr, "Error: Compression failed for line %d.\n", i);
        }
    }

    // 6. Write the compressed data to a new file
    char output_filename[128];
    snprintf(output_filename, sizeof(output_filename), "%s.zip", filename);
    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        fprintf(stderr, "Error: Unable to create output file %s\n", output_filename);
        return 1;
    }
    // Write the header for the compressed file
    fprintf(output_file, "%d %d\n", pgm.cols, pgm.rows);
    fprintf(output_file, "%d\n", compressed_sequences);
    // Write the compressed data to the output file
    for (int i = 0; i < pgm.rows; i++) {
        int compressed_size = 0;
        int *compressed_line = compress_line(pgm.grey_value[i], pgm.cols, &compressed_size, &compressed_sequences);
        if (compressed_line) {
            for (int j = 0; j < compressed_size; j++) {
                fprintf(output_file, "%d ", compressed_line[j]);
            }
            fprintf(output_file, "\n");
            free(compressed_line);
        } else {
            fprintf(stderr, "Error: Compression failed for line %d.\n", i);
        }
    }

    // 7. Free the allocated memory for the 2D array
    for (int i = 0; i < pgm.rows; i++) {
        free(pgm.grey_value[i]);
    }
    free(pgm.grey_value);

    // 8. Close the files
    fclose(file);
    fclose(output_file);

    printf("Compression completed. Total compressed sequences: %d\n", compressed_sequences);

    return 0;
}
