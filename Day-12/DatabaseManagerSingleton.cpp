#include <iostream>
using namespace std;
class DatabaseConnectionManager{
    private:
    static DatabaseConnectionManager* instance;
    DatabaseConnectionManager(){
        cout<<"Database Connection Manager Created"<<endl;
    }
    public:
    static DatabaseConnectionManager* getinstance(){
        if(instance == nullptr){
            instance = new DatabaseConnectionManager;
        }
        return instance;
    }
    void Connect(){
        cout<<"Manager1 Connected...."<<endl;
    }
    void Disconnect(){
        cout<<"Manager2 Disconnected...."<<endl;
    }
};
DatabaseConnectionManager* DatabaseConnectionManager:: instance = nullptr;
int main() {
    DatabaseConnectionManager* d1 = DatabaseConnectionManager::getinstance();
    DatabaseConnectionManager* d2 = DatabaseConnectionManager::getinstance();
    cout<<"-------------Manager 1-----------"<<endl;
    d1->Connect();
    d1->Disconnect();
    cout<<"-------------Manager 2-----------"<<endl;
    d2->Connect();
    d2->Disconnect();
    cout<<(d1==d2)<<endl;
    return 0;
}