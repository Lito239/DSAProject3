#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <cctype>
#include <queue>
#include <unordered_set>
#include "graph.h"
#include "student.h"

bool loadEdges(const std::string& filename, Graph& graph)
{
    std::ifstream file(filename);
    if(file.is_open() == false)
    {
        return false;
    }
    std::string line;
    getline(file, line);

    while(getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }
        std::stringstream ss(line);
        std::string fromStr;
        std::string toStr;
        std::string wtStr;
        getline(ss,fromStr, ',');
        getline(ss,toStr, ',');
        getline(ss,wtStr, ',');

        int from = std::stoi(fromStr);
        int to = std::stoi(toStr);
        int wt = std::stoi(wtStr);
        graph.addEdge(from, to, wt);
    }
    file.close();
    return true;
}

bool loadClasses(const std::string& filename, std::unordered_map<std::string, int>& classLocations)
{
    std::ifstream file(filename);
    if(file.is_open() == false)
    {
        return false;
    }

    std::string line;
    getline(file, line);
    while(getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }
        std::stringstream ss(line);
        std::string classCode;
        std::string locationStr;

        getline(ss,classCode, ',');
        getline(ss,locationStr, ',');
        int location = std::stoi(locationStr);
        classLocations[classCode] = location;
    }
    file.close();
    return true;
}
bool validUfid(const std::string& ufid)
{
    if(ufid.length() != 8)
    {
        return false;
    }
    for (int i = 0; i< static_cast<int>(ufid.length()); i++)
    {
        if(isdigit(ufid[i])== false)
        {
            return false;
        }
    }
    return true;
}

bool validName(const std::string& name)
{
    if(name.empty())
    {
        return false;
    }
    for (int i = 0; i< static_cast<int>(name.length()); i++)
    {
        if (isalpha(name[i]) == false && name[i] != ' ')
        {
            return false;
        }
    }
    return true;
}

bool validClassCode(const std::string& code)
{
    if(code.length() != 7)
    {
        return false;
    }
    for(int i = 0; i<3; i ++)
    {
        if (isupper(code[i]) == false)
        {
            return false;
        }
    }
    for (int i = 3; i<7; i++)
    {
        if (isdigit(code[i]) == false)
        {
            return false;
        }
    }
    return true;
}

bool allClassesExist(const std::vector<std::string>& classList, const std::unordered_map<std::string, int>& classLocations)
{
    for ( int i = 0; i < static_cast<int>(classList.size());i++)
    {
        if(classLocations.find(classList[i]) == classLocations.end())
            return false;
    }
    return true;
}

bool handleInsert(const std::string& line, std::unordered_map<std::string, Student>& students, const std::unordered_map<std::string, int>& classLocations)
{
    std::size_t firstQ = line.find('"');
    std::size_t secondQ = line.find('"', firstQ + 1);
    if (firstQ == std::string::npos || secondQ == std::string::npos)
        return false;
    std::string name = line.substr(firstQ + 1, secondQ - firstQ - 1);
    std::string beforeName = line.substr(0, firstQ);
    std::string afterName = line.substr(secondQ + 1);

    std::stringstream beforeSS(beforeName);
    std::string command;
    std::string ufid;
    beforeSS >> command >> ufid;

    std::stringstream afterSS(afterName);
    int residenceID;
    if (!(afterSS>> residenceID))
        return false;

    std::vector<std::string> classList;
    std::string classCode;
    while (afterSS >> classCode)
    {
        classList.push_back(classCode);
    }
    if (command != "insert")
        return false;
    if (!validUfid(ufid))
        return false;
    if (!validName(name))
        return false;
    if (students.find(ufid) != students.end())
        return false;
    if(classList.size() <1|| classList.size()>6)
        return false;
    for (int i = 0; i < static_cast<int>(classList.size()); i++)
    {
        if (!validClassCode(classList[i]))
            return false;
    }
    if (!allClassesExist(classList, classLocations))
        return false;
    
    Student newStudent(name, ufid, residenceID);
    for(int i = 0; i <static_cast<int>(classList.size());i++)
    {
        newStudent.addClass(classList[i]);
    }
    students[ufid] = newStudent;
    return true;
}

bool handleRemove(const std::string& line, std::unordered_map<std::string, Student>& students)
{
    std::stringstream ss(line);
    std::string command;
    std::string ufid;
    ss>> command >>ufid;

    if(command != "remove")
        return false;
    if (!validUfid(ufid))
        return false;
    if (students.find(ufid)==students.end())
        return false;
    students.erase(ufid);
    return true;
}

bool handleDropClass(const std::string& line, std::unordered_map<std::string, Student>& students)
{
    std::stringstream ss(line);
    std::string command;
    std::string ufid;
    std::string classCode;
    ss>> command >>ufid;
    if(command != "dropClass")
        return false;
    if (!validUfid(ufid))
        return false;
    if (!validClassCode(classCode))
        return false;
    std::unordered_map<std::string, Student>::iterator it = students.find(ufid);
    if(it ==students.end())
        return false;
    if(!it->second.dropClass(classCode))
        return false;
    if (it-> second.getClasses().size() == 0)
        students.erase(it);
    return true;

}

bool handleReplaceClass(const std::string& line, std::unordered_map<std::string, Student>& students, const std::unordered_map<std::string, int>& classLocations)
{
    std::stringstream ss(line);
    std::string command;
    std::string ufid;
    std::string oldClass;
    std::string newClass;
    ss>>command>>ufid>> oldClass>> newClass;

    if(command != "replaceClass")
        return false;
    if (!validUfid(ufid))
        return false;
    if(!validClassCode(oldClass)|| !validClassCode(newClass))
        return false;
    if(classLocations.find(newClass)== classLocations.end())
        return false;
    std::unordered_map<std::string, Student>::iterator it = students.find(ufid);
    if(it == students.end())
        return false;
    if (!it->second.replaceClass(oldClass, newClass))
        return false;
    return true;
}

bool handleRemoveClass(const std::string& line, std::unordered_map<std::string, Student>& students, const std::unordered_map<std::string, int>& classLocations, int& removedCount)
{
    std::stringstream ss(line);
    std::string command;
    std::string classCode;
    ss >> command >> classCode;
    
    if( command!= "removeClass")
        return false;
    if(!validClassCode(classCode))
        return false;
    if(classLocations.find(classCode) == classLocations.end())
        return false;
    removedCount = 0;
    std::vector<std::string> studentsToErase;
    std::unordered_map<std::string, Student>::iterator it;
    for(it = students.begin(); it!=students.end(); it++)
    {
        if(it->second.hasClass(classCode))
        {
            it->second.dropClass(classCode);
            removedCount++;
            if(it -> second.getClasses().size() ==0)
            {
                studentsToErase.push_back(it->first);
            }
        }
    }
    for(int i = 0; i<static_cast<int> (studentsToErase.size()); i++)
    {
        students.erase(studentsToErase[i]);
    }
    if(removedCount == 0)
        return false;
    return true;
}
bool handleToggleEdgesClosure(const std::string& line, Graph& graph)
{
    std::stringstream ss(line);
    std::string command;
    int N;
    ss>> command>> N;
    if(command != "toggleEdgesClosure")
        return false;
    int from, to;
    for(int i = 0; i<N; i++)
    {
        if(!(ss>>from>>to))
            return false;
        graph.toggleEdge(from, to);
    }
    return true;
}
bool handleCheckEdgeStatus(const std::string& line, Graph& graph, std::string& result)
{
    std::stringstream ss(line);
    std::string command;
    int from, to;
    ss>>command>>from >>to;
    if(command != "checkEdgeStatus")
        return false;
    result = graph.checkEdgeStatus(from, to);
    return true;
}
bool handleIsConnected(const std::string& line, Graph& graph, std::string& result)
{
    std::stringstream ss(line);
    std::string command;
    int start, target;
    ss>>command >>start>> target;
    if(command !="isConnected")
        return false;
    std::queue<int> q;
    std::unordered_set<int> visited;
    q.push(start);
    visited.insert(start);
    while(!q.empty())
    {
        int current = q.front();
        q.pop();
        if(current == target)
        {
            result = "connected";
            return true;
        }
        std::vector<int> neighbors = graph.getOpenNeighbors(current);
        for(int i = 0; i<static_cast<int>(neighbors.size()); i++)
        {
            int next = neighbors[i];
            if(visited.find(next) == visited.end())
            {
                visited.insert(next);
                q.push(next);
            }
        }
    }
    result = "not connected";
    return true;
}
int main()
{
    Graph campusGraph;
    std::unordered_map<std::string, int> classLocations;
    std::unordered_map<std::string, Student> students;
    bool edgesLoaded= loadEdges("edges.csv", campusGraph);
    bool classesLoaded = loadClasses("classes.csv", classLocations);

    if(!edgesLoaded || !classesLoaded)
    {
        std::cout<<"unsuccessful"<<std::endl;
        return 0;
    }
    std::string line;
    while(getline(std::cin, line))
    {
        if(line.empty())
            continue;
        if(line.substr(0,6) == "insert")
        {
            if(handleInsert(line, students, classLocations))
            {
                std::cout<<"successful"<<std::endl;
            }
            else
            {
                std::cout <<"unsuccessful"<<std::endl;
            }
        }
        else if (line.substr(0,6) == "remove")
        {
            if(handleRemove(line, students))
            {
                std::cout <<"successful" << std::endl;
            }
            else
            {
                std::cout<<"unsuccessful"<<std::endl;
            }
        }
        else if (line.substr(0,9) == "dropClass")
        {
            if (handleDropClass(line, students))
            {
                std::cout<<"successful"<<std::endl;
            }
            else
            {
                std::cout <<"unsuccessful"<<std::endl;
            }
        }
        else if(line.substr(0,12) == "replaceClass")
        {
            if(handleReplaceClass(line, students, classLocations))
            {
                std::cout<<"successful" << std::endl;
            }
            else
            {
                std::cout<<"unsuccessful"<<std::endl;
            }
        }
        else if (line.substr(0,11) == "removeClass")
        {
            int removedCount = 0;
            if (handleRemoveClass(line, students, classLocations, removedCount))
            {
                std::cout << removedCount << std::endl;
            }
            else
            {
                std::cout<<"unsuccessful" << std::endl;
            }
        }
        else if (line.substr(0,18)== "toggleEdgesClosure")
        {
            if(handleToggleEdgesClosure(line,campusGraph))
            {
                std::cout<<"successful"<<std::endl;
            }
            else
            {
                std::cout<<"unsuccessful"<<std::endl;
            }
        }
        else if(line.substr(0,15) == "checkEdgeStatus")
        {
            std::string result;
            if(handleCheckEdgeStatus(line, campusGraph, result))
            {
                std::cout << result<<std::endl;
            }
            else
            {
                std::cout <<"unsuccessful"<<std::endl;
            }
        }
        else if(line.substr(0, 11) == "isConnected")
        {
            std::string result;
            if(handleIsConnected(line, campusGraph, result))
            {
                std::cout << result << std::endl;
            }
            else
            {
                std::cout<<"unsuccessful"<<std::endl;
            }
        }
    }
    return 0;
}
