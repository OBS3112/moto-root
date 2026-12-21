#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>

/* Brute-forcing IOCTL codes for KGSL */
#define IOCTL_START 0x40000000
#define IOCTL_END   0x400FFFFF

int main() {
    int fd = open("/dev/kgsl-3d0", O_RDWR);
    if (fd < 0) {
        perror("Failed to open /dev/kgsl-3d0");
        return 1;
    }

    printf("[+] Target acquired: /dev/kgsl-3d0. Starting Brute-Force Spray...\n");

    uint64_t dummy_data[16] = {0};
    int success_count = 0;

    for (uint32_t i = IOCTL_START; i < IOCTL_END; i++) {
        if (ioctl(fd, i, dummy_data) >= 0) {
            success_count++;
            for (int j = 0; j < 100; j++) {
                ioctl(fd, i, dummy_data);
            }
        }
        if (i % 100000 == 0) {
            printf("Testing range... current IOCTL: 0x%x | Valid found: %d\n", i, success_count);
        }
    }

    printf("[+] Brute-force complete. Valid IOCTLs found: %d\n", success_count);
    close(fd);
    return 0;
}