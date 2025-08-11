#include"temp.h"

void * routine(void*)
{ 
    cout<<"Finished execution!!!\n";
    return NULL;
}

int main()
{
    pthread_t th[2];
    
    pthread_attr_t  detachedThread;
    pthread_attr_init(&detachedThread);
    pthread_attr_setdetachstate(&detachedThread,PTHREAD_CREATE_DETACHED);

    for(int i=0;i<2;i++)
    {
        if(pthread_create(th+i,&detachedThread,&routine,NULL)){
            perror("Error creating the thread!!!\n");
            return 1;
        }
    }
    pthread_attr_destroy(&detachedThread);
    pthread_exit(0);// It is used when there are long running threads but if we don't want the main thread stays until all thread finishes there execution.
    return 0;
}