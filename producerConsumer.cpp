#include"temp.h"
#include<semaphore.h>
#define THREAD_COUNT 10
pthread_mutex_t mutex;
sem_t bufferFull;
sem_t bufferEmpty;
int buffer[THREAD_COUNT];
int count=0;

void * producer(void* args)
{
    int a=rand()%9 +1;
    while(1)
    {
        sem_wait(&bufferEmpty);
        pthread_mutex_lock(&mutex);
        buffer[count++]=a;
       // printf("(%d) Produced %d\n",*(int*) args,a);
        pthread_mutex_unlock(&mutex);
        sem_post(&bufferFull);
    }
    return NULL;
}

void * consumer(void* args)
{
    int a;
    while(1)
    {
        sleep(1);
        sem_wait(&bufferFull);
        pthread_mutex_lock(&mutex);
        a=buffer[count--];
        printf("(%d) Consumed %d\n",*(int*)args,a);
        pthread_mutex_unlock(&mutex);
        sem_post(&bufferEmpty);
    }
    return NULL;
}

int main()
{
    srand(time(NULL));
    pthread_t th[THREAD_COUNT];
    pthread_mutex_init(&mutex,NULL);
    sem_init(&bufferEmpty,0,THREAD_COUNT);
    sem_init(&bufferFull,0,0);
    int i;
    for(i=0; i<THREAD_COUNT;i++)
    {
        int * a=new int(0);
        *a=i;
        if(i%2==0)
        {
            if(pthread_create(th+i,NULL,&producer,a)!=0){
                perror("Error creating the thread!!!\n");
                return 1 ;
            }
        }
        else{
            if(pthread_create(th+i,NULL,&consumer,a)!=0){
                perror("Error creating the thread!!!\n");
                return 1 ;
            }
        }
    }
    for(i=0; i<2;i++)
    {
        if(pthread_join(th[i],NULL)!=0){
            perror("Error to join the thread!!!\n");
            return 2;
        }
    }
    pthread_mutex_destroy(&mutex);
    sem_destroy(&bufferEmpty);
    sem_destroy(&bufferFull);
    return 0;
}