#include <iostream>
using namespace std;
class ConfigurationManager{
    private:
    static ConfigurationManager* instance;
    ConfigurationManager(){
        cout<<"Configuration Manager Created"<<endl;
    }
    public:
    static ConfigurationManager* getinstance(){
        if(instance == nullptr){
            instance = new ConfigurationManager;
        }
        return instance;
    }
    void printConfig(string msg){
        cout<<"[config] "<< msg<<endl;
    }
};
ConfigurationManager* ConfigurationManager:: instance = nullptr;
int main() {
    ConfigurationManager* m1 = ConfigurationManager::getinstance();
    ConfigurationManager* m2 = ConfigurationManager::getinstance();
    m1->printConfig("Config 2.3.10.4.");
    m2->printConfig("Config 2.3.11.6.");
    cout<<(m1==m2)<<endl;
    return 0;
}