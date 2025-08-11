#include"temp.h"
#include<semaphore.h>

#define THREAD_NUM 18
sem_t semaphore;

void* routine(void* args)
{
    printf("(%d) waiting in the login queue\n",*(int*) args);
    sem_wait(&semaphore);
    printf("(%d) Loged in\n",*(int*) args);
    sleep(rand()%6 +1);
    printf("(%d) Loged out\n",*(int*) args); 
    sem_post(&semaphore);
    free(args);
    return NULL;
}

int main()
{
    pthread_t th[THREAD_NUM];
    sem_init(&semaphore,0,9);
    int i;
    for (i=0;i<THREAD_NUM;i++)
    {
        int *a=new int;
        *a=i;
        if(pthread_create(th+i,NULL,&routine,a)){
            perror("Error creating the thread!!!");
            return 1;
        }
    }


    for (i=0;i<THREAD_NUM;i++)
    {
        if(pthread_join(th[i],NULL))
        {
            perror("Error joining the thread!!!");
            return 2;
        }
    }

    sem_destroy(&semaphore);
    return 0;
}