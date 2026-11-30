#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void listExecutable(char *path) {
    struct dirent *de;

    DIR *dr = opendir(path);

    if (dr == NULL) {
        perror("Error opening directory");
        exit(1);
    }

    while ((de = readdir(dr)) != NULL) {
        struct stat sb;

        // printf("[%s]\n", de->d_name);
        size_t filepath_len = 256;
        char *filepath = malloc(sizeof(char) * filepath_len);
        snprintf(filepath, filepath_len, "%s/%s", path, de->d_name);

        // S_IXUSR is a bit flag that we can check to see if the user has execute permissions.
        int status = stat(filepath, &sb);

        if (status == -1) {
            perror("Error with stat");
            exit(1);
        }

        if (S_ISREG(sb.st_mode) && (sb.st_mode & S_IXUSR)) {
            printf("%s\n", de->d_name);
        }
    }
}

int main(int argc, char *argv[]) {
    // We can run with either no params (current dir) - argc = 1
    // space separated params - argc > 1
    // semicolon separated params - argc = 2

    if (argc == 1) {
        listExecutable(".");
    } else if (strcmp(argv[1], "$PATH") == 0) {
        char *path = getenv("PATH");

        char *my_ptr = strtok(path, ":");
        while (my_ptr != NULL) {
            listExecutable(my_ptr);
            my_ptr = strtok(NULL, ":");
        }
    } else if (argc == 2) {
        char *my_ptr = strtok(argv[1], ":");
        while (my_ptr != NULL) {
            // printf("%s\n", my_ptr);
            listExecutable(my_ptr);
            my_ptr = strtok(NULL, ":");
        }
    }  else {
        for (int i = 0; i < argc - 1; ++i) {
            listExecutable(argv[i + 1]);
        }
    }

    return 0;
}
