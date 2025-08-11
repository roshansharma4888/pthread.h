#include<iostream>
#include<pthread.h>
#include<unistd.h>

using namespace std;
int mail=0;
pthread_mutex_t mutex;
void * routine(void*)
{
    for(  int i=0;i<1000000;i++)
    {
        pthread_mutex_lock(&mutex);
        mail+=1; // mail should be incremented 2*count times but this does not happens due to race conditions. so it eliminated by using mutex
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}
int main(int argc, char * argv[]){
    pthread_t th[8];
    pthread_mutex_init(&mutex,NULL);
    for(int i=0;i<8;i++)
    {

        if(pthread_create(th+i,NULL,&routine,NULL)!=0){
            cout<<"Faild to create thread!!!"<<endl;
            return 1;
        }
        cout<<"Thread "<<i<<" has started"<<endl;
    }
    for(int i=0;i<8;i++){

        if(pthread_join(th[i],NULL)!=0){
            return 1;
        }
        cout<<"Thread "<<i<<" has finised"<<endl;
    }
    pthread_mutex_destroy(&mutex);
    cout<<"Mail ="<<mail<<endl;
    return 0;
}