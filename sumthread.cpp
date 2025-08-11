#include"temp.h"

void * routine(void * arg){
    int *arr=(int*) arg;
    int *sum=new int(0);
    for(int i=0;i<5;i++)
    {
        *sum+=arr[i];
    }
    return (void*) sum;
}

int main()
{
    int prime[10]={2,3,5,7,11,13,17,19,23,29};
    int* sum[2];
    pthread_t th[10];

    for(int i=0; i<2;i++)
    {
        if(pthread_create(th+i,NULL,&routine,(void*)&prime[i*5])!=0){
            perror("Error creating the thread!!!\n");
            return 1 ;
        }
    }
    int result=0;
    for(int i=0; i<2;i++)
    {
        if(pthread_join(th[i],(void**) &sum[i])!=0){
            perror("Error to join the thread!!!\n");
            return 2;
        }
        result+=*sum[i];
        cout<<"sum :"<<*sum[i]<<endl;
        free(sum[i]);
    }
    cout<<"Result :"<<result<<endl;
    return 0;
}