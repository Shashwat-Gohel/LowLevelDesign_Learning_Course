#include <iostream>
using namespace std;
class GameSetting{
    private:
    int volume;
    int brightness;
    string Difficulty;
    static GameSetting* instance;
    GameSetting(){
        cout<<"Opening the Game Settings..."<<endl;
        volume=50;
        brightness=50;
        Difficulty="Medium";
    }
    public:
    static GameSetting* getinstance(){
        if(instance == nullptr){
            instance = new GameSetting();
        }
        return instance;
    }
    void setVolume(int v){
        volume = v;
        cout<<"Setting the Volume to : "<<v<<endl;
    }
    int getvolume(){
        return volume;
    }
    void ShowSetings(){
        cout<<"Volume : "<<volume<<endl;
        cout<<"Brightness : "<<brightness<<endl;
        cout<<"Difficulty : "<<Difficulty<<endl;
    }
};
GameSetting* GameSetting::instance = nullptr;
int main() {
    GameSetting* s1 = GameSetting::getinstance();
    s1->setVolume(80);
    s1->getvolume();
    s1->ShowSetings();
    GameSetting* settings2 = GameSetting::getinstance();
    settings2->getvolume();
    return 0;
}