#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file> <string>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    const char *text = argv[2];

    // Open syslog
    openlog("writer", LOG_PID | LOG_CONS, LOG_USER);

    FILE *fp = fopen(filename, "w");
    if (!fp) {
        syslog(LOG_ERR, "Failed to open file '%s': %s", filename, strerror(errno));
        perror("fopen");
        closelog();
        return EXIT_FAILURE;
    }

    size_t len = strlen(text);
    if (fwrite(text, 1, len, fp) != len) {
        syslog(LOG_ERR, "Failed to write to file '%s': %s", filename, strerror(errno));
        perror("fwrite");
        fclose(fp);
        closelog();
        return EXIT_FAILURE;
    }

    if (fclose(fp) != 0) {
        syslog(LOG_ERR, "Failed to close file '%s': %s", filename, strerror(errno));
        perror("fclose");
        closelog();
        return EXIT_FAILURE;
    }

    syslog(LOG_DEBUG, "Writing '%s' to '%s'", text, filename);
    closelog();

    return EXIT_SUCCESS;
}
