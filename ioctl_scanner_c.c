#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>

#define IOCTL_START 0x40000000
#define IOCTL_END   0x400FFFFF

int main() {
    int fd = open("/dev/kgsl-3d0", O_RDWR);
    if (fd < 0) {
        perror("Failed to open /dev/kgsl-3d0");
        return 1;
    }

    printf("[+] Scanning /dev/kgsl-3d0 from 0x%x to 0x%x...\n", IOCTL_START, IOCTL_END);

    uint64_t dummy_data[16] = {0};
    int found_count = 0;

    for (uint32_t i = IOCTL_START; i < IOCTL_END; i++) {
        if (ioctl(fd, i, dummy_data) >= 0) {
            printf("FOUND: 0x%x\n", i);
            found_count++;
        }
        if (i % 100000 == 0) {
            printf("Progress: 0x%x | Found: %d\n", i, found_count);
        }
    }

    printf("[+] Scan complete. Total valid IOCTLs: %d\n", found_count);
    close(fd);
    return 0;
}