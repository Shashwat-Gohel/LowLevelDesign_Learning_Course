#include <iostream>
using namespace std;
class User{
    public:
        void registerUser(){
            cout<<"Registering User...."<<endl;
        }
};
class Email{
    public:
        void sendEmail(){
            cout<<"Sending Email...."<<endl;
        }
};
class Database{
    public:
        void saveToDB(){
            cout<<"Saving the User in the Database...."<<endl;
        }
};
class Report{
    public:
        void generateReport(){
            cout<<"Generating the Report for the User...."<<endl;
        }
};
int main() {
    User user;
    user.registerUser();
    Email email;
    email.sendEmail();
    Database db;
    db.saveToDB();
    Report report;
    report.generateReport();
    return 0;
}