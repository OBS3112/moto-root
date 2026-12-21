#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <errno.h>

/* Binder IOCTLs */
#define BINDER_WRITE_READ 0x40046200
#define BINDER_SET_CONTEXTS 0x40046201

int main() {
    int fd = open("/dev/binder", O_RDWR);
    if (fd < 0) {
        perror("[-] Failed to open /dev/binder");
        return 1;
    }

    printf("[+] Successfully opened /dev/binder. Testing basic IOCTLs...\n");

    uint64_t dummy = 0;
    if (ioctl(fd, BINDER_WRITE_READ, &dummy) < 0) {
        printf("[-] BINDER_WRITE_READ failed: %s\n", strerror(errno));
    } else {
        printf("[+] BINDER_WRITE_READ responded!\n");
    }

    close(fd);
    printf("[+] Probe complete.\n");
    return 0;
}