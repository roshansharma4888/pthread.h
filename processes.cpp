#include<iostream>
#include<pthread.h>
#include<sys/wait.h>
#include<unistd.h>
#include<sys/types.h>

using namespace std;
int main(int argc,char* argv[])
{
    int x=2;
    int pid=fork();
    cout<<"PID="<<pid<<endl;
    if(pid==-1) {
        return 1;
    }

    if(pid==0)
    {
        x++;
    }

    if (pid>0)
    {
        sleep(2);
    }

    cout<<"Value of x = "<<x<<endl;

    if(pid!=0){
        int err=wait(NULL);
        cout<<"Error code ="<<err<<endl;
    }

    if(pid==0){
        cout<<"Terminating from child process!!!"<<endl;
    }

    return 0;
}
