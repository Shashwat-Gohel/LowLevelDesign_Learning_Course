#include <iostream>
using namespace std;
class calculator{
    public: 
        int add(int a, int b){
            return a+b;
        }
        int add(int a , int b, int c){
            return a+b+c;
        }
};
int main() {
    calculator c1;
    cout<< c1.add(4,5) << endl;
    cout<<c1.add(4,2,8)<< endl;
    return 0;
}