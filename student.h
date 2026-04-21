#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

class Student
{
    private:
    std::string name;
    std::string ufid;
    int residenceID;
    std::vector<std::string> courses;
    
    public:
    Student();
    Student(std::string name, std::string ufid, int residenceID);
    std::string getName() const;
    std::string getUFID() const;
    int getResidenceID() const;
    std::vector<std::string> getClasses() const;

    bool addClass(std::string classCode);
    bool dropClass(std::string classCode);
    bool hasClass(std::string classCode) const;
    bool replaceClass(std::string oldClass, std::string newClass);
};
#endif