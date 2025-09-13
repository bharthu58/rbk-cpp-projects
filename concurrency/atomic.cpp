#include <pthread.h>
#include <atomic>
#include <iostream>

std::atomic<int> acnt(0);
int cnt;
void *adding(void *input) {
    for (int i = 0; i < 10000; i++) {
        acnt++;
        cnt++;
    }
    pthread_exit(NULL);
}
int main() {
    pthread_t tid[10];
    for (int i = 0; i < 10; i++)
        pthread_create(&tid[i], NULL, adding, NULL);
    for (int i = 0; i < 10; i++)
        pthread_join(tid[i], NULL);

    std::cout << "the value of acnt is: " << acnt << std::endl;
    std::cout << "the value of cnt is: " << cnt << std::endl;
        return 0;
}