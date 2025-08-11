#include"temp.h"

pthread_barrier_t barrier;
pthread_barrier_t barrier_calc;
#define THREAD_NUM 10

int roll[THREAD_NUM];
int status[THREAD_NUM];


void *routine(void* arg)
{
    int rolled,index;
    while(1)
    {
        rolled=(rand()%6)+1;
        index=* (int*) arg;
        roll[index]=rolled;
        pthread_barrier_wait(&barrier);
        pthread_barrier_wait(&barrier_calc);

        if(status[index]==1)
        {
            printf("%d Thread, Rolled %d,I won!!!\n",index,rolled);
        }
        else{
            printf("%d Thread, Rolled %d,I lost!!!\n",index,rolled);
        }
    }
    free(arg);
    return NULL;
}

int main(int argc,char*argv[])
{
    
    srand(time(NULL));
    pthread_t th[THREAD_NUM];
    pthread_barrier_init(&barrier,NULL,THREAD_NUM+1);
    pthread_barrier_init(&barrier_calc,NULL,THREAD_NUM+1);
    
  
    for(int i=0;i<THREAD_NUM;i++)
    {
        int *a=new int;
        *a=i;
        if(pthread_create(th+i,NULL,&routine,(void*) a)!=0){
        perror("Error creating thread!!!\n");
        return 1;
    }
    }
  while(1)
    {
            pthread_barrier_wait(&barrier);
            int max=0;
            for(int i=0;i<THREAD_NUM;i++){
                if(roll[i]>max)
                {
                    max=roll[i];
                }
            }
            for(int i=0;i<THREAD_NUM;i++){
                if(roll[i]==max)
                {
                    status[i]=1;
                }
                else{
                    status[i]=0;
                }
            }
            cout<<"===New Round Started===\n";
            sleep(1);
            pthread_barrier_wait(&barrier_calc);
}
  
for(int i=0;i<THREAD_NUM;i++)
    {
        if(pthread_join(th[i],NULL)!=0){
        perror("Error joining thread!!!\n");
        return 2;
    }
    }

    pthread_barrier_destroy(&barrier);
    pthread_barrier_destroy(&barrier_calc);
    return 0;
}