// class MultiFunctionPrinter{
// public:
//     virtual void print() = 0;
//     virtual void scan() = 0;
//     virtual void fax() = 0;
// };
//Refactor this so that the ISP is not violated.
//Requirements: BasicPrinter → print only
             // OfficePrinter → print, scan, fax

#include <iostream>
using namespace std;
class Print{
    public:
    virtual void print() = 0;
};
class Scan{
    public: 
    virtual void scan() = 0;
};
class Fax{
    public:
    virtual void fax() = 0;
};
class BasicPrinter: public Print{
    public:
    void print() override{
        cout<<"Printing the Page..."<<endl;
    }
};
class OfficePrinter: public Print, public Scan, public Fax{
    public:
    void print() override{
        cout<<"Printing the Page..."<<endl;
    }
    void scan() override{
        cout<<"Scaning the Page..."<<endl;
    }
    void fax() override{
        cout<<"Sending the Page via Fax..."<<endl;
    }
};
void doPrint(Print* p){
    p->print();
}
void doScan(Scan* s){
    s->scan();
}
void doFax(Fax* f){
    f->fax();
}
int main() {
    BasicPrinter bp;
    OfficePrinter op;
    cout<<"<---------Normal Printer----------->"<<endl;
    cout<<endl;
    doPrint(&bp);
    cout<<endl;
    cout<<"<---------Office Printer----------->"<<endl;
    cout<<endl;
    doPrint(&op);
    doScan(&op);
    doFax(&op);
    return 0;
};