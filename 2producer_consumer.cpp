#include<iostream>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>
using namespace std;

#define SIZE 5

sem_t empty1, full;
int buffer[SIZE];

int in=0, out=0;

pthread_mutex_t m;

void* producer(void* arg){
    for(int i=1; i<=5; i++){
        sem_wait(&empty1);
        pthread_mutex_lock(&m);

        buffer[in] = i;

        cout<<"Producer :"<<i<<"\n";
        in = (in+1)%SIZE;

        pthread_mutex_unlock(&m);
        sem_post(&full);
        sleep(1);
    }
}

void* consumer(void* arg){
    for(int i=1; i<=5; i++){
        sem_wait(&full);
        pthread_mutex_lock(&m);

        int item = buffer[out];
        cout<<"consumer: "<<item<<"\n";

        out = (out+1)%SIZE;

        pthread_mutex_unlock(&m);
        sem_post(&empty1);

        sleep(1);
        
    }
}

int main(){
    pthread_t p,c;

    sem_init(&empty1, 0, SIZE);
    sem_init(&full, 0, 0);

    pthread_mutex_init(&m, NULL);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    pthread_mutex_destroy(&m);
    sem_destroy(&empty1);
    sem_destroy(&full);
    return 0;
}