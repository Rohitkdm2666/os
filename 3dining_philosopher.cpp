#include <iostream>
#include <pthread>
#include <semaphore.h>
#include <unistd.h>
using namespace std;
#define N 5

sem_t forkSem[N];

pthread_mutex_t = m;

void* philosopher(void* num){
    int id = *(int*)num;

    cout<<"philosopher "<< id<<" is thinking\n";
    sleep(1);

    //leftfork
    sem_wait(&forkSem[id]);
    //rightfork
    sem_wait(&forkSem[(id+1)%N]);

    pthread_mutex_lock(&m);

    cout<<"philosopher "<<id<<"  is eating\n";
    sleep(1);

    pthread_mutex_unlock(&m);

    //realese forks;
    sem_post(forkSem[id]);
    sem_post(forkSem[(id+1)%N]);

    cout<<"philosopher "<<id<<" finished eating\n";
    return NULL;
}

int main(){
    pthread_t p[N];

    int id[N];

    
    pthread_mutex_init(&m, NULL);

    for(int i=1; i<=N; i++){
        sem_init(&forkSem[i], 0, 1);
    }

    for(int i=1; i<=N; i++){
        id[i] = i;
        pthread_create(&p[i], NULL, philosopher, &id[i]);
    }

    for(int i=1; i<=N; i++){
        pthread_join(&p[i], NULL);
    }

    return 0;
    
}