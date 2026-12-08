#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>

typedef struct {
    int rows;
    int cols;
    int max_value;
    int **data;
} PGM;
    
char** get_metadata(PGM *pgm) 
{
    char **metadata = malloc(3 * sizeof(char *));
    for (int i = 0; i < 3; i++) {
        metadata[i] = malloc(20 * sizeof(char));
    }
    sprintf(metadata[0], "%d", pgm->rows);
    sprintf(metadata[1], "%d", pgm->cols);
    sprintf(metadata[2], "%d", pgm->max_value);

    // hmm how handle comment
    return metadata;
}

int ** create_2d_array(int rows, int cols) 
{
    int **array = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        array[i] = malloc(cols * sizeof(int));
    }
    return array;
}

int * compress_line(int *line, int size, int *compressed_size) 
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
            compressed_line[index++] = current_value;
            compressed_line[index++] = count + 1; // +1 to include the first occurrence
            current_value = line[i];
            count = 0;
        }
    }

    // FLush the last value and its count
    compressed_line[index++] = current_value;
    compressed_line[index++] = count + 1; // +1 to include the first occurrence
    // We want the caller to know the size of the compressed line, so we set the value of compressed_size
    *compressed_size = index;
    return compressed_line;
}

char ** compress_lines(int **data, int rows, int cols) 
{
    char ** compressed = malloc(rows * sizeof(char *));
    for (int i = 0; i < rows; i++) {
        compressed[i] = malloc(cols * sizeof(char));
    }

    return compressed;
}

int main(int argc, char *argv[]) 
{   
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        return 1;
    }
    fscanf(file, "%*s"); // Skip the first word in the file
    printf("Hello, World!\n");
    fclose(file);
    return 0;
}
