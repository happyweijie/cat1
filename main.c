#include <stdio.h>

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
        int c;
        while ((c = fgetc(file)) != EOF)
            putchar(c);
    
        
        fclose(file);
        if (i != argc - 1)
            printf("\n");
    }

    return 0;
}
