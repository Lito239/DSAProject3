#include "student.h"

Student::Student()
{
    name = "";
    ufid = "";
    residenceID = 0;
}

Student::Student(std::string name, std::string ufid, int residenceID)
{
    this->name = name;
    this->ufid = ufid;
    this ->residenceID =residenceID;
}
std::string Student::getName() const
{
    return name;
}
std::string Student::getUFID() const
{
    return ufid;
}
int Student::getResidenceID() const
{
    return residenceID;
}

std::vector<std::string> Student::getClasses() const
{
    return classes;
}

bool Student::hasClass(std::string classCode) const
{
    for(int i = 0;i <classses.size();i++)
    {
        if(classes[i] == classCode)
        {
            return true;
        }
    }
    return false;
}

bool Student::addClass(std::string classCode)
{
    if(hasClass(classCode))
    {
        return false;
    }
    classes.push_back(classCode);
    return true;
}

bool Student::dropClass(std::string classCode)
{
    for(int i =0;i < classes.size();i++)
    {
        if(classes[i] == classCode)
        {
            classes.erase(classes.begin() + i);
            return true;
        }
    }
    return false;
}

bool Student::replaceClass(std::string oldClass, std::string newClass)
{
    if(hasClass(oldClass) == false || hasClass(newClass))
    {
        return false;
    }
    for (int i =0; i<classes.size();i++)
    {
        if(classes[i] == oldClass)
        {
            classes[i] = newClass;
            return true;
        }
    }
    return false;
}