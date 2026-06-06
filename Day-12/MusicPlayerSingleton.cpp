#include <iostream>
using namespace std;
class MusicPlayerSettings{
    private:
    int volume;
    string theme;
    string playspeed;
    static MusicPlayerSettings* instance;
    MusicPlayerSettings(){
        volume = 50;
        theme = "Relax Mood";
        playspeed = "1x";
    }
    public:
    static MusicPlayerSettings* getinstance(){
        if(instance == nullptr){
            instance = new MusicPlayerSettings();
        }
        return instance;
    }
    void setVolume(int v){
        cout<<"Volume : " << v<<endl;
    }
    void setTheme(string th){
        cout<<"Theme : "<<th<<endl;
    }
    void setSpeed(string s){
        cout<<"Speed : "<<s<<endl;
    }
    void getTheme(){
        cout<<"Theme : "<<theme<<endl;
    }
};
MusicPlayerSettings* MusicPlayerSettings::instance = nullptr;
int main() {
    MusicPlayerSettings* m1 = MusicPlayerSettings::getinstance();
    m1->setVolume(50);
    m1->setTheme("Phonx");
    m1->setSpeed("2x");
    MusicPlayerSettings* m2 = MusicPlayerSettings::getinstance();
    m2->getTheme();
    cout<<(m1==m2)<<endl;
    cout<<m1<<endl;
    cout<<m2<<endl;
    return 0;
}