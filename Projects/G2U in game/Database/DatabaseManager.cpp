#include "DatabaseManager.h"
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <map>
#include <Windows.h>
#include <fstream>
DatabaseManager::DatabaseManager()
{
    driver = nullptr;
    con = nullptr;
}
map<string, string> LoadEnv(const string& filename= "data.env"){
    map<string, string> env;
    ifstream file(filename);
    if(!file.is_open()){
        cerr << "[DB Помилка] Неможливо знайти файл .env поруч з файлом програми.";
        return env;
    }
    string line;
    while(getline(file, line)){
        if(line.empty() || line[0] == '#') continue;
        size_t delimiterPos = line.find('=');
        if(delimiterPos != string::npos){
            string key = line.substr(0, delimiterPos);
            string value = line.substr(delimiterPos + 1);
            env[key] = value;    
        }
    }
    return env;
}
bool DatabaseManager::Connect()
{
    auto env = LoadEnv("data.env");
    if(env["DB_URL"].empty() || env["DB_USER"].empty() || env["DB_PASS"].empty() || env["DB_SCHEMA"].empty()){
        cout << "[DB Помилка] Неповні або відсутні дані для підлючення бази даних!\n";
    }
    try
    {
        driver = get_driver_instance();

        con = driver->connect(env["DB_URL"], env["DB_USER"], env["DB_PASS"]);

        con->setSchema(env["DB_SCHEMA"]); //Звідки у базі даних будуть братися дані.

        cout << "[DB] Успішно підключено до бази даних!\n";
        SecureZeroMemory(&env["DB_PASS"][0], env["DB_PASS"].size());
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB ПОМИЛКА] Помилка підключення: " << e.what() << endl;
        return false;
    }
}

DatabaseManager::~DatabaseManager()
{
    Disconnect();
}
bool DatabaseManager::LoadAttendanceData(vector<Member *> &guild)
{
    if (con == nullptr)
        return false;

    try
    {
        sql::Statement *stmt = con->createStatement();
        sql::ResultSet *res = stmt->executeQuery("SELECT nickname, DATE_FORMAT(attend_date, '%d-%m-%Y') AS f_date FROM attendance_log");

        while (res->next())
        {
            string nick = res->getString("nickname");
            string dateStr = res->getString("f_date");

            for (auto *m : guild)
            {
                if (m->getName() == nick)
                {
                    m->addAttendance(dateStr);
                }
            }
        }

        delete res;
        delete stmt;
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB ПОМИЛКА] Завантаження відвідуваності: " << e.what() << endl;
        return false;
    }
}
bool DatabaseManager::LoadPointsData(vector<Member *> &guild)
{
    if (con == nullptr)
        return false;

    try
    {
        sql::Statement *stmt = con->createStatement();
        sql::ResultSet *res = stmt->executeQuery("SELECT name, points, DATE_FORMAT(date, '%d-%m-%Y') AS f_date FROM player_points");
        while (res->next())
        {
            string nick = res->getString("name");
            int pts = res->getInt("points");
            string dateStr = res->getString("f_date");

            for (auto *m : guild)
            {
                if (m->getName() == nick)
                {
                    m->addPoints(dateStr, pts);
                }
            }
        }
        delete res;
        delete stmt;
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB Помилка] Неможливе завантаження балів, помилка: " << e.what() << endl;
        return false;
    }
}

bool DatabaseManager::RemoveMember(const string &nickname)
{
    if (con == nullptr)
        return false;

    try
    {
        sql::PreparedStatement *pstmt = con->prepareStatement("DELETE FROM members WHERE nickname = ?");
        pstmt->setString(1, nickname);
        pstmt->executeUpdate();
        delete pstmt;

        cout << "[DB] Гравця " << nickname << " повністю видалено з бази!\n";
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB ПОМИЛКА] Видалення гравця: " << e.what() << "\n";
        return false;
    }
}
void DatabaseManager::Disconnect()
{
    if (con != nullptr)
    {
        delete con;
        con = nullptr;
        cout << "[DB] Відключено від бази даних.\n";
    }
}

bool DatabaseManager::AddAttendance(const string &nickname, string date)
{
    if (con == nullptr)
        return false;

    try
    {
        sql::PreparedStatement *pstmt;
        // Записуємо нікнейм і поточну дату в таблицю attendance_log
        pstmt = con->prepareStatement("INSERT INTO attendance_log (nickname, attend_date) VALUES (?, ?)");

        pstmt->setString(1, nickname);

        pstmt->setString(2, date);

        pstmt->executeUpdate();
        delete pstmt;

        cout << "[DB] Відвідуваність для " << nickname << " успішно записана в базу!" << endl;
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB ПОМИЛКА] Помилка відмітки: " << e.what() << endl;
        return false;
    }
}
bool DatabaseManager::dellAttendance(const string &nickname, string date)
{
    if (con == nullptr)
    {
        return false;
    }
    try
    {
        sql::PreparedStatement *pstmt = con->prepareStatement("DELETE FROM attendance_log WHERE nickname = ? AND attend_date = ?");
        pstmt->setString(1, nickname);
        pstmt->setString(2, date);
        pstmt->executeUpdate();
        delete pstmt;
        cout << "[DB] Відвідуваність успішно видалена.";
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB] ПОмилка видалення: " << e.what() << "\n";
        return false;
    }
}
bool DatabaseManager::AddPoints(const string &nickname, string date, int points)
{
    if (con == nullptr)
        return false;
    try
    {
        sql::PreparedStatement *pstmt;
        pstmt = con->prepareStatement("INSERT INTO player_points (name, points, date) VALUES (?, ?, ?)");
        pstmt->setString(1, nickname);
        pstmt->setInt(2, points);
        pstmt->setString(3, date);
        pstmt->executeUpdate();
        delete pstmt;
        cout << "[DB] Поінти для " << nickname << "успішно нараховано!" << "\n";
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB Помилка] Помилка додавання балів: " << e.what() << "\n";
        return false;
    }
}

bool DatabaseManager::LoadGuildData(std::vector<Member *> &guild)
{
    if (con == nullptr)
    {
        cout << "[DB ПОМИЛКА] Немає підключення до бази при завантаженні!\n";
        return false;
    }
    try
    {
        sql::Statement *stmt = con->createStatement();
        sql::ResultSet *res = stmt->executeQuery("SELECT nickname, role FROM members");
        for (auto *m : guild)
        {
            delete m;
        }
        while (res->next())
        {
            string nick = res->getString("nickname").c_str();
            string role = res->getString("role").c_str();
            guild.push_back(new Member(nick, {role}));
        }
        delete res;
        delete stmt;

        cout << "[DB] Успішно завантажено " << guild.size() << " учасників з бази!\n";
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB ПОМИЛКА] Помилка завантаження даних: " << e.what() << "\n";
        return false;
    }
}
bool DatabaseManager::AddMember(const string &nickname, const string &role)
{
    if (con == nullptr)
    {
        cout << "[DB ПОМИЛКА] Немає підключення до бази даних!";
        return false;
    }
    try
    {
        sql::PreparedStatement *pstmt;
        pstmt = con->prepareStatement("INSERT INTO members(nickname, role) VALUES(?,?)");
        pstmt->setString(1, nickname);
        pstmt->setString(2, role);

        pstmt->executeUpdate();

        delete pstmt;
        cout << "[DB] Гравця " << nickname << " успішно додано до бази!\n";
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB ПОМИЛКА] Помилка реєстрації: " << e.what() << "\n";
        return false;
    }
}
bool DatabaseManager::LogAttendance(const string &nickname)
{
    if (con == nullptr)
        return false;

    try
    {
        sql::PreparedStatement *pstmt;
        // CURDATE() автоматично бере поточну дату на сервері
        pstmt = con->prepareStatement("INSERT INTO attendance_log (nickname, attend_date) VALUES (?, CURDATE())");

        pstmt->setString(1, nickname);

        pstmt->executeUpdate();
        delete pstmt;

        cout << "[DB] Відвідуваність для " << nickname << " успішно записана!\n" ;
        return true;
    }
    catch (sql::SQLException &e)
    {
        cout << "[DB ПОМИЛКА] Помилка відмітки: " << e.what() << "\n";
        return false;
    }
}