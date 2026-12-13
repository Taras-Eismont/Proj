#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "../Players/Member/Member.h"
#include "..\mysql\include\mysql\jdbc.h"

using namespace std;

class DatabaseManager
{
private:
    sql::Driver *driver;
    sql::Connection *con;

public:
    DatabaseManager();
    ~DatabaseManager();

    bool Connect();
    void Disconnect();
    bool LoadGuildData(std::vector<Member *> &guild);
    bool AddAttendance(const string &nickname, string date);
    bool AddMember(const string &nickname, const string &role);
    bool LogAttendance(const string &nickname);
    bool LoadAttendanceData(vector<Member *> &guild);
    bool LoadPointsData(vector<Member *> &guild);
    bool RemoveMember(const string &nickname);
    bool AddPoints(const string &nickname, string date, int points);
    bool dellAttendance(const string &nickname, string date);
};