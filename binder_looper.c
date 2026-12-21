#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <errno.h>

struct binder_write_read {
    uint32_t write_size;
    uint32_t write_consumed;
    uint64_t write_buffer;
    uint32_t read_size;
    uint32_t read_consumed;
    uint64_t read_buffer;
};

#define BINDER_WRITE_READ 0x40046200
#define BINDER_VERSION    0xc0046209

int main() {
    int fd_real = open("/dev/binder", O_RDWR);
    if (fd_real < 0) {
        perror("[-] Failed to open /dev/binder");
        return 1;
    }

    printf("[+] Opened /dev/binder successfully. Querying protocol version...\n");

    int protocol_version = 0;
    if (ioctl(fd_real, BINDER_VERSION, &protocol_version) < 0) {
        printf("[-] BINDER_VERSION ioctl failed: %s\n", strerror(errno));
    } else {
        printf("[+] Binder protocol version: %d\n", protocol_version);
    }

    uint32_t induce_looper = 0x6304; // BC_ENTER_LOOPER
    struct binder_write_read brw;
    memset(&brw, 0, sizeof(brw));
    brw.write_size = sizeof(induce_looper);
    brw.write_buffer = (uint64_t)&induce_looper;

    if (ioctl(fd_real, BINDER_WRITE_READ, &brw) < 0) {
        printf("[-] BC_ENTER_LOOPER failed: %s (errno: %d)\n", strerror(errno), errno);
    } else {
        printf("[+] BC_ENTER_LOOPER accepted by kernel! Session initialized!\n");
    }

    close(fd_real);
    printf("[+] Looper probe complete.\n");
    return 0;
}