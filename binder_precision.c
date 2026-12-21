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
    uint32_t out_buf_size;
    uint32_t in_buf_size;
    uint32_t write_size;
    uint32_t read_size;
};

/* Use the actual numeric value for BINDER_WRITE_READ to avoid macro expansion issues in some toolchains */
#define BINDER_WRITE_READ 0x40046200

int main() {
    int fd = open("/dev/binder", O_RDWR);
    if (fd < 0) {
        perror("[-] Failed to open /dev/binder");
        return 1;
    }

    printf("[+] Successfully opened /dev/binder. Testing with correct struct...\n");

    struct binder_write_// Corrected struct definition
    struct binder_write_read brw = {0};
    brw.out_buf_size = 1024;
    brw.in_buf_size = 1024;
    brw.write_size = 0;
    brw.read_size = 0;

    if (ioctl(fd, BINDER_WRITE_READ, &brw) < 0) {
        printf("[-] BINDER_WRITE_READ failed: %s (errno: %d)\n", strerror(errno), errno);
    } else {
        printf("[+] BINDER_WRITE_READ responded successfully!\n");
    }

    close(fd);
    printf("[+] Probe complete.\n");
    return 0;
}