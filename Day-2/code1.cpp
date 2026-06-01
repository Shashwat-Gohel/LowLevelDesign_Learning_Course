#include<iostream>
using namespace std;

class Student{
    private: 
        int marks;
    public:
        // Setter : write access
        void setMarks(int m){
            // Validation so no negative marks 
            if(m>0 && m<=100){
                marks = m;
            }
        }
        // Getter : read access
        int getMarks(){
            return marks;
        }
};