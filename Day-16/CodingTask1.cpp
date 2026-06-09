#include <iostream>
using namespace std;
class User
{
public:
    string Name;
    string Email;
    long long int Phone;
    string Address;
    string Bio;
};
class UserBuilder
{
private:
    User u1;

public:
    UserBuilder &setName(string name)
    {
        u1.Name = name;
        return *this;
    }
    UserBuilder &setEmail(string email)
    {
        u1.Email = email;
        return *this;
    }
    UserBuilder &setPhone(long long int ph)
    {
        u1.Phone = ph;
        return *this;
    }
    UserBuilder &setAddress(string add)
    {
        u1.Address = add;
        return *this;
    }
    UserBuilder &setBio(string info)
    {
        u1.Bio = info;
        return *this;
    }
    User build()
    {
        return u1;
    }
};
int main()
{
    User u1 = UserBuilder().setName("Shashwat").setPhone(123456).setEmail("shashwat.g@ahduni.edu.in").setAddress("17 Trilokinath Society").setBio("A young Boy.").build();
    return 0;
}