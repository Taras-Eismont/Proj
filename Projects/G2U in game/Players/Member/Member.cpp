#include "Member.h"
#include <iostream>
#include <algorithm>

using namespace std;

Member::Member() {}
Member::Member(string n, vector<string> t)
{
    name = n;
    titles = t;
}
string Member::getName() const { return name; }
string Member::getTitlesString() const
{
    if (titles.empty())
        return "Без звань";
    string result = "";
    for (size_t i = 0; i < titles.size(); ++i)
    {
        result += titles[i];
        if (i < titles.size() - 1)
            result += ", ";
    }
    return result;
}

void Member::addTitle(string newTitle)
{
    titles.push_back(newTitle);
}
// видалення
void Member::deleteTitle(string deleteTitle)
{
    auto it = find(titles.begin(), titles.end(), deleteTitle);
    if (it != titles.end())
    {
        titles.erase(it);
    }
}

string Member::Data() const
{
    return "Member " + getName() + " " + getTitlesString();
}
string Member::Rank() const
{
    return getTitlesString();
}
void Member::addAttendance(string date, int points)
{
    attendanceHistory[date] += points;
}
int Member::getAttendanceDay(string date) const
{
    auto it = attendanceHistory.find(date);
    if (it != attendanceHistory.end())
    {
        return it->second;
    }
    return 0;
}
void Member::addPoints(string date, int points)
{
    pointHistory[date] += points;
}
int Member::getPointsDay(string date) const
{
    auto it = pointHistory.find(date);
    if (it != pointHistory.end())
    {
        return it->second;
    }
    return 0;
}