#include <stdio.h>

#define BUFFER_SIZE 1024

void cat(const char *path);

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("Usage: %s <file_path> [<more_files>]...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        const char *path = argv[i];
        cat(path);
    }

    return 0;
}

void cat(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror(path);
        return;
    }
    
    printf("================= %s ===================\n", path);

    char buffers[BUFFER_SIZE];
    size_t nitems;

    while ((nitems = fread(buffers, 1, BUFFER_SIZE, file)))
        fwrite(buffers, 1, nitems, stdout);
    
    printf("\n");
    fclose(file);
}

