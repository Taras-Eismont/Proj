#pragma once
#include <string>
#include <vector>
#include <map>
using namespace std;
class Member
{
private:
    string name;
    vector<string> titles;
    int points;
    string  date;
public:
    Member();
    Member(string n, vector<string> t);
    map<string, int> attendanceHistory;
    map<string, int> pointHistory;
    string getName() const; 
    virtual string Data() const;
    string Rank() const;
    string getTitlesString() const;
    void addTitle(string NewTitle);
    void addAttendance(string date, int points = 1);
    int getAttendanceDay(string date) const;
    void addPoints(string date, int points); 
    int getPointsDay(string date) const;
    //видалення
    void deleteTitle(string deleteTitle);
    
};