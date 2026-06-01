    #include <iostream>
    using namespace std;
    class vehicle{
        public: 
        string brand;
        void display(){
            cout<<"Brand of the Vehicle is : "<<brand<<endl;
        }
    };
    class Car : public vehicle{
        private:
            int seats;
        public: 
            void setSeats(int s){
                if(s>0){
                    seats = s;
                }
            }
            void display(){
                vehicle::display(); // scope resolution operator 
                cout<<"Seats : " <<seats<<endl;
            }
    };
    int main() {
        Car c1;
        c1.setSeats(4);
        c1.brand = "BMW";
        c1.display();
        return 0;
    }

// Remember : 
// 1. Which data belongs to everyone?
// 2. Which data belongs only to this class?
// 3. What should be private?
// 4. What can become invalid?
// 5. Is this an IS-A relationship or a HAS-A relationship?