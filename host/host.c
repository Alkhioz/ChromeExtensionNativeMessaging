#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <libgen.h>

#define MAX_MSG 1024 * 1024

static char log_path[4096];

static void log_msg(const char *msg) {
    FILE *f = fopen(log_path, "a");
    if (!f) return;
    fprintf(f, "%s\n", msg);
    fclose(f);
}

static void send_message(const char *json) {
    uint32_t len = (uint32_t)strlen(json);
    fwrite(&len, sizeof(uint32_t), 1, stdout);
    fwrite(json, 1, len, stdout);
    fflush(stdout);
}

int main(int argc, char *argv[]) {
    char *bin_path = realpath(argv[0], NULL);
    char *bin_dir  = dirname(bin_path);
    snprintf(log_path, sizeof(log_path), "%s/logs/nmh.log", bin_dir);
    free(bin_path);
    log_msg("host started");

    uint32_t msg_len;
    while (fread(&msg_len, sizeof(uint32_t), 1, stdin) == 1) {
        if (msg_len > MAX_MSG) {
            log_msg("message too large");
            break;
        }

        char *buf = malloc(msg_len + 1);
        if (!buf) break;

        if (fread(buf, 1, msg_len, stdin) != msg_len) {
            free(buf);
            break;
        }
        buf[msg_len] = '\0';

        log_msg(buf);

        // Echo back for now, replace with your logic
        char response[msg_len + 32];
        snprintf(response, sizeof(response), "{\"reply\": \"ok\"}");
        send_message(response);

        free(buf);
    }

    log_msg("host exiting");
    return 0;
}