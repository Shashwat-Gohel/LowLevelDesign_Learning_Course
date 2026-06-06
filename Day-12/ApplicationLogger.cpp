#include <iostream>
using namespace std;
class Logger{
    private:
    static Logger* instance;
    Logger(){
        cout << "Logger Created" << endl;
    }
    public:
    static Logger* getInstance(){
        if(instance == nullptr){
            instance = new Logger();
        }
        return instance;
    }
    void log(string message){
        cout<<"[LOG] : " << message <<endl;
    }
};

Logger * Logger :: instance = nullptr;
int main() {
    Logger* l1 = Logger::getInstance();
    Logger* l2 = Logger::getInstance();
    l1->log("User Logged in");
    l2->log("Payment Successfull");
    cout<<(l1==l2)<<endl;
    return 0;
}

// Thread Safer Version
#include <iostream>
#include <string>
using namespace std;

class Loger {
private:
    // Private constructor
    Loger() {}

public:
    // Singleton instance
    static Loger& getInstance() {
        static Loger instance;
        return instance;
    }

    void log(string msg) {
        cout << "[LOG] " << msg << endl;
    }
};

int main() {

    // Get the singleton logger instance
    Loger& loger1 = Loger::getInstance();
    Loger& loger2 = Loger::getInstance();

    loger1.log("Application Started");
    loger2.log("User Logged In");

    // Verify both references point to the same object
    if (&loger1 == &loger2) {
        cout << "Same Logger Instance" << endl;
    }

    return 0;
}