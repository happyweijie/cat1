#include <stdio.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <string.h>
#include <dirent.h>

#define BUFFER_SIZE 1024
#define PATH_HEADER_WIDTH 80

void cat(const char *path);
void walkcat(const char *path);
void print_filename(const char *path);
bool is_ignore(const char *path);

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("Usage: %s <file_path> [<more_files>]...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        const char *path = argv[i];
        walkcat(path);
    }

    return 0;
}

void cat(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror(path);
        return;
    }
    
    print_filename(path);

    char buffers[BUFFER_SIZE];
    size_t nitems;

    while ((nitems = fread(buffers, 1, BUFFER_SIZE, file)))
        fwrite(buffers, 1, nitems, stdout);
    
    printf("\n");
    fclose(file);
}

void walkcat(const char *path) {
    // get file metadata
    struct stat path_stat;
    if (stat(path, &path_stat)) {
        perror(path);
        return;
    }
    
    // if path does not point to
    // directory, run cat on file
    if (!S_ISDIR(path_stat.st_mode)) {
        cat(path);
        return;
    }

    // skip hidden directories
    if (is_ignore(path))
        return;

    // recursively walk down files and subdirectories
    // in the directory
    DIR *dir = opendir(path);
    if (!dir) {
        perror(path);
        return;
    }

    struct dirent *direntry;
    while((direntry = readdir(dir)) != NULL) {
        const char *name = direntry->d_name;
        if (is_ignore(name)) // ignore hidden files/subdirectories
            continue;
        
        // new subpath
        size_t len = strlen(path) + strlen(name) + 2; // includes space for slash and null
                                                      // terminator
        char sub_path[len];
        snprintf(sub_path, len, "%s/%s", path, name);

        if (direntry->d_type == DT_DIR) {
            walkcat(sub_path); // recursively walkcat for directories
        } else {
            cat(sub_path); // print contents for ordinary files
        }
    }

    closedir(dir);
}

//=============== Helper Methods ====================

/**
 * Print filename padded with '=' to make it look prettier.
 */
void print_filename(const char *path) {
    size_t path_len = strlen(path);
    size_t content_len = path_len + 2; // spaces around the filename

    // print long paths with fixed padding
    if (path_len >= PATH_HEADER_WIDTH) { 
        printf("=== %s ===\n", path);
        return;
    }
    
    // print padded filename
    size_t left = (PATH_HEADER_WIDTH - content_len) / 2;
    size_t right = PATH_HEADER_WIDTH - content_len - left;

    for (size_t i = 0; i < left; i++) {
        putchar('=');
    }

    printf(" %s ", path);

    for (size_t i = 0; i < right; i++) {
        putchar('=');
    }

    putchar('\n');
}

bool is_ignore(const char *path) {
    const char *lastslash = strrchr(path, '/');
    const char *fname = (lastslash != NULL) ? lastslash + 1 : path;

    return fname[0] == '.';
}
