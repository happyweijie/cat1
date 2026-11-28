#include <stdio.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("Usage: %s <file_path> [<more_files>]...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");
        if (file == NULL) {
            perror(argv[i]);
            continue;
        }
        
        printf("================= %s ===================\n", argv[i]);

        char buffers[BUFFER_SIZE];
        size_t nitems;

        while ((nitems = fread(buffers, 1, BUFFER_SIZE, file)))
            fwrite(buffers, 1, nitems, stdout);
        
        fclose(file);
        if (i != argc - 1)
            printf("\n");
    }

    return 0;
}
