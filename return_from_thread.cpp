#include"temp.h"
void * roll_dice(void *)
{
    int value=(rand()%6)+1;
    int *result= new int;
    *result=value;
    cout<<"Pointer to the head :"<<result<<endl;
    return (void*) result;
}
int main(int argc ,char * argv[])
{
    pthread_t t1,t2;
    int * res;
    
    if(pthread_create(&t1,NULL,&roll_dice,NULL))
    
    {
        cout<<"Error creating the thread!!!"<<endl;
        return 1;
    }

    // if(pthread_create(&t2,NULL,&roll_dice,NULL)!=0)
    
    // {
    //     cout<<"Error creating the thread!!!"<<endl;
    //     return 1;
    // }

    if(pthread_join(t1,(void**) &res)!=0){
        return 1;
    }
    cout<<"Pointer to the head :"<<res<<endl;
    cout<<"Result :"<<*res<<endl;
    free(res);
    return 0;
}