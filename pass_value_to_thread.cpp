#include"temp.h"

void * routine(void * arg){
    int *sum=new int;
    printf("Prime :%d\n",*(int*)arg);
    return NULL;
}
int main()
{
    int prime[10]={2,3,5,7,11,13,17,19,23,29};
    int sum[2];
    pthread_t th[10];
    for(int i=0; i<2;i++)
    {
        if(pthread_create(th+i,NULL,&routine,&prime[4+i*5])!=0){
            perror("Error creating the thread!!!\n");
            return 1 ;
        }
    }
    for(int i=0; i<2;i++)
    {
        if(pthread_join(th[i],(void**) &sum[i])!=0){
            perror("Error to join the thread!!!\n");
            return 2;
        }
    }
    return 0;
}