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

int main() {
    int fd = open("/dev/binder", O_RDWR);
    if (fd < 0) {
        perror("[-] Failed to open /dev/binder");
        return 1;
    }

    printf("[+] Successfully opened /dev/binder. Testing with official struct...\n");

    struct binder_write_read brw;
    memset(&brw, 0, sizeof(brw));

    if (ioctl(fd, BINDER_WRITE_READ, &brw) < 0) {
        printf("[-] BINDER_WRITE_READ failed: %s (errno: %d)\n", strerror(errno), errno);
    } else {
        printf("[+] BINDER_WRITE_READ responded successfully!\n");
    }

    close(fd);
    printf("[+] Probe complete.\n");
    return 0;
}