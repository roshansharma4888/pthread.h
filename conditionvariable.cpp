// Fuel and car problem

#include"temp.h"

int fuel=0;
pthread_mutex_t mutexFuel;
pthread_cond_t cond;
void * fillingFuel(void*)
{
    pthread_mutex_lock(&mutexFuel);
    for(int i=0;i<5;i++)
    {
        fuel+=100;
        printf("Fuel is filling...%d\n",fuel);
        pthread_mutex_unlock(&mutexFuel);
        pthread_cond_broadcast(&cond);
        sleep(1);
    }
    return NULL;
}
void * car(void*)
{
    pthread_mutex_lock(&mutexFuel);
    while(fuel<120)
    {
        cout<<"No fuel, Waiting...\n";
        pthread_cond_wait(&cond,&mutexFuel);
        // unlock the mutex
        // wait for the signal
        // lock the mutex
    }
    fuel-=120;
    printf("Got fuel, Left:%d\n",fuel);
    pthread_mutex_unlock(&mutexFuel);  
    return NULL;
}
int main(int argc, char * argv[])
{
    pthread_t th[10];
    pthread_mutex_init(&mutexFuel,NULL);
    pthread_cond_init(&cond,NULL);
    for(int i=0;i<10;i++)
    {
        if(i==8 || i==9)
        {
            if(pthread_create(th+i,NULL,&fillingFuel,NULL)!=0){
            perror("Error creating thread!!!\n");
            return 1;
        }
        }
        else{
            if(pthread_create(th+i,NULL,&car,NULL)!=0){
            perror("Error creating thread!!!\n");
            return 1;
        }
    }
}
    for(int i=0;i<10;i++)
    {
        if(pthread_join(th[i],NULL)!=0){
        perror("Error joining thread!!!\n");
        return 2;
    }
    }
    pthread_mutex_destroy(&mutexFuel);
    pthread_cond_destroy(&cond);
    cout<<"Fuel in stock :"<<fuel<<endl;
    return 0;
}
