#include <iostream>
using namespace std;

class Logger{
private:
    static Logger *instance;
    Logger(){
        cout << "Logger Created" << endl;
    }
public:
    static Logger *getInstance(){
        if (instance == nullptr){
            instance = new Logger();
        }
        return instance;
    }
    void log(string msg){
        cout << "LOG: " << msg << endl;
    }
};

Logger *Logger::instance = nullptr;
int main(){
    Logger *l1 = Logger::getInstance();
    Logger *l2 = Logger::getInstance();
    cout << l1 << endl;
    cout << l2 << endl;
}