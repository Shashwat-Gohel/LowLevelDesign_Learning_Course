#include <iostream>
using namespace std;
//Target
class MediaPlayer{
    public:
    virtual void play()= 0;
    virtual ~MediaPlayer()= default;
};
//Adaptee
class LegacyPlayer{
    public:
    void startMedia(){
        cout<<"Legacy Player starting ...."<<endl;
    }
};
//Adapter
class MediaAdapter:public MediaPlayer{
    private:
    LegacyPlayer lp;
    public:
    void play()override{
        lp.startMedia();
    }
};
int main() {
    MediaPlayer* m1 = new MediaAdapter();
    m1->play();
    return 0;
}