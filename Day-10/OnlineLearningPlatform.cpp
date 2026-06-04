#include <iostream>
using namespace std;
class Videos{
    public:
    virtual void watchVideos() = 0;
};
class Courses{
    public:
    virtual void uploadCourses() = 0;
};
class Assignment{
    public:
    virtual void gradeAssignment() = 0;
};
class Student: public Videos{
    public:
    void watchVideos() override{
        cout<<"The Students is Watching Videos..."<<endl;
    }
};
class TeachingAssistant: public Assignment{
    public:
    void gradeAssignment() override{
        cout<<"The Teaching Assistant is Grading the Students Assignments..."<<endl;
    }
};
class Faculty: public Courses{
    public:
    void uploadCourses() override{
        cout<<"The Faculty is Teaching a course..."<<endl;
    }
};
void watch(Videos* v){
    v->watchVideos();
};
void work(Assignment* a){
    a->gradeAssignment();
}
void teach(Courses* c){
    c->uploadCourses();
}
int main() {
    Student s;
    TeachingAssistant t;
    Faculty f;
    cout<<"----Student----"<<endl;
    watch(&s);
    cout<<"----Teaching Assistant----"<<endl;
    work(&t);
    cout<<"----Faculty----"<<endl;
    teach(&f);
    return 0;
}