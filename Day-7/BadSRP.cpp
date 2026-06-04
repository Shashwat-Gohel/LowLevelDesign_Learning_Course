#include <iostream>
using namespace std;
class User{
    public:
        void registerUser(){
            cout<<"Registering User ..."<<endl;
        }
        void sendEmail(){
            cout<<"Sending Email to User..."<<endl;
        }
        void savetoDB(){
            cout<<"Saving the User in DB...."<<endl;
        }
        void generatePDF(){
            cout<<"Generating the Report...."<<endl;
        }
};
int main() {
    User* user;
    user->registerUser();
    user->sendEmail();
    user->savetoDB();
    user->generatePDF();
    return 0;
}
//This is an example of Bad SRP design , as one class has 4 reasons to change of 4 responsibilities.