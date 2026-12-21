#include <stdio.h>
#include <string.h>
#include <syslog.h>

int main(int argc, char *argv[])
{
    FILE *file;

    openlog("writer", LOG_PID, LOG_USER);

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <writefile> <writestr>\n", argv[0]);
        syslog(LOG_ERR, "Invalid number of arguments");
        closelog();
        return 1;
    }

    file = fopen(argv[1], "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not write to %s\n", argv[1]);
        syslog(LOG_ERR, "Could not open %s for writing", argv[1]);
        closelog();
        return 1;
    }

    if (fputs(argv[2], file) == EOF || fputc('\n', file) == EOF) {
        fclose(file);
        fprintf(stderr, "Error: Could not write to %s\n", argv[1]);
        syslog(LOG_ERR, "Could not write to %s", argv[1]);
        closelog();
        return 1;
    }

    if (fclose(file) != 0) {
        fprintf(stderr, "Error: Could not write to %s\n", argv[1]);
        syslog(LOG_ERR, "Could not write to %s", argv[1]);
        closelog();
        return 1;
    }

    syslog(LOG_DEBUG, "Writing %s to %s", argv[2], argv[1]);
    closelog();
    return 0;
}