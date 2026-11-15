#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

void listExecutable(char *path) {
    struct dirent *de;

    DIR *dr;

    dr = opendir(path);

    if (dr == NULL) {
        printf("Couldn't open current directory\n");
    }

    while ((de = readdir(dr)) != NULL) {
        struct stat sb;

        size_t cwd_buf_len = 128;
        char *cwd_buf = malloc(sizeof(char) * cwd_buf_len);

        getcwd(cwd_buf, cwd_buf_len);

        size_t filepath_len = 256;
        char *filepath = malloc(sizeof(char) * filepath_len);

        snprintf(filepath, filepath_len, "%s/%s", cwd_buf, de->d_name);

        // S_IXUSR is a bit flag that we can check to see if the user as write permissions.
        if (stat(filepath, &sb) == 0 && sb.st_mode & S_IXUSR) {
            printf("%s\n", de->d_name);
        }

    }
}

int main(int argc, char *argv[]) {

    if (argc == 1) {
        listExecutable(".");
    } else {
        // How do we know that we have multiple arguments?
        for (int i = 0; i < argc - 1; ++i) {
            listExecutable(argv[i + 1]);
        }
    }

    return 0;
}
