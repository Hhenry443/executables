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

        char file_path[PATH_MAX];
        int n = snprintf(file_path, sizeof(file_path), "%s/%s", path, de->d_name);

        // S_IXUSR is a bit flag that we can check to see if the user has execute permissions.
        int status = stat(file_path, &sb);

        if (status == -1) {
            continue;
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
    } else {

        for (int i = 1; i < argc; ++i) {
            char *dir = strtok(argv[i], ":");
            while (dir != NULL) {
                listExecutable(dir);
                dir = strtok(NULL, ":");
            }
        }
    }

    return 0;
}
