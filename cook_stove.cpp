// If we have multiple mutex and we can check on multiple mutex then we can use try_lock.
//pthred_exit(0) exit from the main process where let the child thread to continue. 
#include"temp.h"
pthread_mutex_t stoveMutex[4];
int stoveGas[4]={100,100,100,100};

void * routine(void*)
{
    for(int i=0;i<4;i++)
    {
        if(pthread_mutex_trylock(&stoveMutex[i])==0)
        {
            int gasNeeded=(rand()%20)+1;
            if((stoveGas[i]-gasNeeded)>0)
            {
                stoveGas[i]-=gasNeeded;
                printf("Cooking.... Left:%d\n",stoveGas[i]);
                usleep(50000);
            }
            else{
                cout<<"No gas, Going home....\n";
            }
            pthread_mutex_unlock(&stoveMutex[i]);
            break;
        }
        else{
            if(i==3)
            {
                cout<<"Waiting for turn....\n";
                i=-1; // since it will be updated to 0 before checking the condition in the for loop.
                usleep(20000);
            }
        }
    }
    return NULL;
}
int main(int argc, char * argv[])
{
    pthread_t th[10];
    int i=0;

    for(;i<4;i++)
    {
        pthread_mutex_init(&stoveMutex[i],NULL);
    }

    for(i=0;i<10;i++)
    {
        if(pthread_create(th+i,NULL,&routine,NULL)!=0){
        perror("Error creating thread!!!\n");
        return 1;
    }
    }

    for( i=0;i<10;i++)
    {
        if(pthread_join(th[i],NULL)!=0){
        perror("Error joining thread!!!\n");
        return 2;
    }
    }

    for(i=0;i<4;i++)
    {
        pthread_mutex_destroy(&stoveMutex[i]);
    }
    for(i=0;i<4;i++)
    {
        cout<<"Left :"<<stoveGas[i]<<endl;
    }
    return 0;
}