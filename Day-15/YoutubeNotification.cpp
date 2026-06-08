#include <iostream>
#include <vector>
using namespace std;
class Subscriber{
    public:
    virtual void update() = 0;
};
class User : public Subscriber{
    private:
    string name;
    public:
    User(string name){
        this->name= name;
    }
    void update() override{
        cout<<name<<" Received Notification"<<endl;
    }
};
class YtChannel {
    private:
    vector<Subscriber*> Subscribers;
    public:
    void subscribe(Subscriber* sub){
        Subscribers.push_back(sub);
    }
    void notifyAll(){
        for(auto sub : Subscribers){
            sub->update();
        }
    }
    void uploadVideo(){
        cout<<"Video Uploaded"<<endl;
        notifyAll();
    }
};
int main() {
    YtChannel BGMI;
    User u1("Shashwat");
    User u2("Nihar");
    BGMI.subscribe(&u1);
    BGMI.subscribe(&u2);
    BGMI.uploadVideo();
    return 0;
}