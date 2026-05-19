#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

sem_t wrt;
pthread_mutex_t mutex;
int readcount = 0;

void* reader(void*arg){
    int id = *((int*)arg);
    pthread_mutex_lock(&mutex);

    readcount++;
    if(readcount ==1){
        sem_wait(&wrt);
    }

    pthread_mutex_unlock(&mutex);

    cout<<"reader "<<id<<" is reading\n";

    pthread_mutex_lock(&mutex);

    readcount--;
    if(readcount == 0){
        sem_post(&wrt);
    }

    pthread_mutex_unlock(&mutex);

    return NULL;
}

void* writer(void* arg){
    int id = *((int*)arg);
    sem_wait(&wrt);

    cout<<"writer "<<id<<" is writing...\n";
    sleep(1);

    sem_post(&wrt);
    return NULL;
}

int main(){
    pthread_t r[5], w[5];
    int id[5];

    pthread_mutex_init(&mutex, NULL);
    sem_init(&wrt, 0, 1);

    for(int i=0; i<5; i++){
        id[i] = i+1;
        pthread_create(&r[i], NULL, reader, &id[i]);
        pthread_create(&w[i], NULL, writer, &id[i]);
    }

    for(int i=0; i<5; i++){
        pthread_join(r[i], NULL);
        pthread_join(w[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    sem_destroy(&wrt);
    return 0;

}