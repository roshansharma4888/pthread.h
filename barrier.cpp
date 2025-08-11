#include"temp.h"
pthread_barrier_t barrier;

void *routine(void*)
{
    while(1)
    {
        cout<<"Waiting at the barrier...\n";
        sleep(1);
        pthread_barrier_wait(&barrier);
        cout<<"We passed the barrier\n";
        sleep(1);
    }
    return NULL;
}
int main(int argc,char*argv[])
{
    pthread_t th[4];
    pthread_barrier_init(&barrier,NULL,3);
    for(int i=0;i<3;i++)
    {
        if(pthread_create(th+i,NULL,&routine,NULL)!=0){
        perror("Error creating thread!!!\n");
        return 1;
    }
    }
    for(int i=0;i<3;i++)
    {
        if(pthread_join(th[i],NULL)!=0){
        perror("Error joining thread!!!\n");
        return 2;
    }
    }
    pthread_barrier_destroy(&barrier);
    return 0;
}