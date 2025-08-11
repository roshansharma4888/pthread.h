#include<iostream>
#include<pthread.h>
#include<unistd.h>
#include<fstream>

using namespace std;

void * write_into_file(void*){
    ofstream myFile("new.txt");
    myFile<<"Today is great day!!!\n";
    myFile<<"Today I decided to do some concurrency things!!!\n";
    myFile.close();
    return NULL;
}

void * read_from_file(void*)
{
    string myText;
    sleep(1);
    ifstream myFile("new.txt");
    while(getline(myFile, myText))
    {
        cout<<myText<<endl;
    }
    myFile.close();
    return NULL;
}


int main(int argc,char * argv[])
{
    pthread_t t1,t2;
    if(pthread_create(&t1,NULL,&write_into_file,NULL))
    {
        return 1;
    }
    if(pthread_create(&t2,NULL,&read_from_file,NULL)){
        return 2;
    }
    if(pthread_join(t1,NULL)){
        return 3;
    }
    if(pthread_join(t2,NULL)){
        return 4;
    }
    cout<< "Hello, World! from parent process" << endl;
    return 0;
}

