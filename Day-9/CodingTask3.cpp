#include <iostream>
using namespace std;
class Document{
public:
    virtual void open() = 0;
};
class EditableDocs : public Document{
    public:
    virtual void write() = 0;
};
class WordDocument : public EditableDocs{
    public:
    void open() override{
        cout<<"Opening the Word Document..."<<endl;
    }
    void write() override{
        cout<<"Writing in the Word Document..."<<endl;
    }
};
class ExcelDocument : public EditableDocs{
    public:
    void open() override{
        cout<<"Opening the Excel Document..."<<endl;
    }
    void write() override{
        cout<<"Writing in the Excel Document..."<<endl;
    }
};
class ReadOnly : public Document{
    public:
    void open() override{
        cout<<"Opening the ReadOnly Document..."<<endl;
    }
};
void run(Document* doc){
    doc->open();
};
void editDocument(EditableDocs* doc){
    doc->open();
    doc->write();
};
int main() {
    EditableDocs* doc1(new WordDocument());
    editDocument(doc1);
    EditableDocs* doc2(new ExcelDocument());
    editDocument(doc2);
    Document* doc(new ReadOnly());
    run(doc);
    return 0;
}