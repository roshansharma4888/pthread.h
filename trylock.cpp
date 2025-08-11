#include"temp.h"


pthread_mutex_t mutex;
void * routine(void*)
{
    if(pthread_mutex_trylock(&mutex)==0){
        sleep(1);
        cout<<"Got the lock!!!"<<endl;
        pthread_mutex_unlock(&mutex);
    }
    else{
        cout<<"Countn't get the lock!!!\n";
    }
    return NULL;
}
int main(int argc, char * argv[])
{
    pthread_t th[4];
    pthread_mutex_init(&mutex,NULL);
    for(int i=0;i<4;i++)
    {
        if(pthread_create(th+i,NULL,&routine,NULL)!=0){
        perror("Error creating thread!!!\n");
        return 1;
    }
    }
    for(int i=0;i<4;i++)
    {
        if(pthread_join(th[i],NULL)!=0){
        perror("Error joining thread!!!\n");
        return 2;
    }
    }
    pthread_mutex_destroy(&mutex);
    return 0;
}