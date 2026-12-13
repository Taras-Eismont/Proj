#include "GuiManager.h"
#include <string>
#include <cctype>
#include <algorithm>
#include <iostream>
#include <ctime>
#define STB_IMAGE_IMPLEMENTATION

#include "../vendor/imgui/imgui.h"
#include "../Database/DatabaseManager.h"
#include "../vendor/glfw/include/GLFW/glfw3.h"
#include "../funcs/texture_logg.cpp"
#include "../funcs/Logg_screen/logg_screen.h"
#include "../funcs/variables.h"
#include "../funcs/Rank_contr/rank_contr.h"

using namespace std;

bool LoadTextureFromFile(const char *filename, GLuint *out_texture, int *out_width, int *out_height);

bool LoginScreen(GLuint bgTexture);

string getCurrentDate()
{
    time_t t = time(nullptr);
    tm *now = localtime(&t);
    char buffer[128];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y", now);
    return string(buffer);
}
vector<string> GetCurrentWeekDates()
{
    vector<string> weekDates;
    time_t now = time(nullptr);
    tm *timeinfo = localtime(&now);
    int currentDay = timeinfo->tm_wday;
    int offsetToMonday = (currentDay == 0) ? 6 : (currentDay - 1);
    time_t mondayTime = now - (offsetToMonday * 86400);
    char buffer[128];
    for (int i = 0; i < 7; i++)
    {
        time_t dayTime = mondayTime + (i * 86400);
        tm *dayInfo = localtime(&dayTime);
        strftime(buffer, sizeof(buffer), "%d-%m-%Y", timeinfo);
        weekDates.push_back(string(buffer));
    }
    return weekDates;
}
vector<string> GenerateWeekHeaders(const vector<string> &activeWeekDates)
{
    vector<string> days = {"Пн\n", "Вт\n", "Ср\n", "Чт\n", "Пт\n", "Сб\n", "Нд\n"};
    vector<string> headers(7);

    for (int i = 0; i < 7; i++)
    {
        headers[i] = days[i] + activeWeekDates[i];
    }

    return headers;
}
void DrawGuildInterface(std::vector<Member *> &guild)
{
    static int selectedMemberIndex = -1;
    static char newTitleBuffer[128] = "";
    static char deleteTitleBuffer[128] = "";

    // Підключення бази даних
    if (!isDbConnected)
    {
        if (db.Connect())
        {
            isDbConnected = true;
            std::cout << "[GUI] База MySQL успішно підключена!" << std::endl;
        }
    }
    if (isDbConnected && !isDbLoaded)
    {
        db.LoadGuildData(guild);
        db.LoadAttendanceData(guild);
        db.LoadPointsData(guild);
        isDbLoaded = true;
    }

    // Пошук гравця
    string searchQuery(searchBuffer);

    const ImGuiViewport *viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;

    ImGui::Begin("Головне меню Гільдії", NULL, ImGuiWindowFlags_NoCollapse);

    // --- САЙДБАР ---
    ImGui::BeginChild("Sidebar", ImVec2(200, 0), true);
    ImGui::TextDisabled("Guild Logo");
    ImGui::Text("G2U");
    ImGui::Separator();

    static int currentTab = 0;
    if (ImGui::Button("Список учасників", ImVec2(-1, 40)))
        currentTab = 0;
    if (ImGui::Button("Атенденс", ImVec2(-1, 40)))
        currentTab = 1;
    if (ImGui::Button("Бали", ImVec2(-1, 40)))
        currentTab = 2;
    ImGui::EndChild();

    // --- ГОЛОВНА ПАНЕЛЬ ---
    ImGui::SameLine();
    ImGui::BeginChild("Main Content", ImVec2(0, 0), true);

    if (currentTab == 0)
    {
        ImGui::Text("Вітаємо в системі управління учасників G2U!");
        ImGui::Separator();
        ImGui::Separator();
        ImGui::Text("Додати учасника");

        ImGui::InputText("Ім'я гравця", nameBuffer, IM_ARRAYSIZE(nameBuffer));
        ImGui::InputInt("Рівень", &levelInput);
        ImGui::RadioButton("Учасник", &classChoice, 2);

        if (ImGui::Button("Зареєструвати", ImVec2(200, 30)))
        {
            string newName(nameBuffer);
            if (!newName.empty())
            {
                guild.push_back(new Member(newName, {"G2U"}));
                if (isDbConnected)
                {
                    db.AddMember(newName, "G2U");
                }
                nameBuffer[0] = '\0';
                levelInput = 1;
            }
        }
        ImGui::Separator();
        ImGui::Text("Кількість учасників: %d", (int)guild.size());
        ImGui::Text("Список учасників G2U:");
        ImGui::Separator();

        if (guild.empty())
        {
            ImGui::Text("Гільдія поки що порожня...");
        }
        else
        {
            ImGui::Text("Пошук");
            ImGui::InputText("Ім'я", searchBuffer, IM_ARRAYSIZE(searchBuffer));
            for (int i = 0; i < guild.size(); ++i)
            {
                string playerName = guild[i]->getName();
                std::transform(searchQuery.begin(), searchQuery.end(), searchQuery.begin(), ::tolower);
                std::transform(playerName.begin(), playerName.end(), playerName.begin(), ::tolower);
                if (!searchQuery.empty() && playerName.find(searchQuery) == string::npos)
                {
                    continue;
                }
                ImGui::Separator();
                ImGui::PushID(i);
                ImGui::Text(guild[i]->Data().c_str());
                ImGui::SameLine(ImGui::GetWindowWidth() - 100);

                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.1f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.2f, 0.2f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.6f, 0.0f, 0.0f, 1.0f));

                ImGui::SameLine(ImGui::GetWindowWidth() - 170);
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.1f, 0.4f, 0.8f, 1.0f));

                if (ImGui::Button("Звання", ImVec2(70, 30)))
                {
                    selectedMemberIndex = i;
                    shouldOpenPopup = true;
                }
                ImGui::PopStyleColor();
                ImGui::SameLine();

                if (ImGui::Button("Вигнати", ImVec2(70, 30)))
                {
                    string nameToDelete = guild[i]->getName();
                    if (isDbConnected)
                    {
                        db.RemoveMember(nameToDelete);
                    }
                    delete guild[i];
                    guild.erase(guild.begin() + i);

                    ImGui::PopStyleColor(3);
                    ImGui::PopID();
                    break;
                }
                ImGui::PopStyleColor(3);
                ImGui::PopID();
            }
        }
    }
    else if (currentTab == 1)
    {
        if (ImGui::BeginTabBar("Attendance Tabs"))
        {

            // Вкладка: Щоденна звітність
            if (ImGui::BeginTabItem("Щоденна звітність"))
            {
                string today = getCurrentDate();
                ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Today date: %s", today.c_str());
                ImGui::Separator();
                if (reclaimFocus)
                {
                    ImGui::SetKeyboardFocusHere();
                    reclaimFocus = false;
                }
                if (ImGui::InputText("Відмітити гравця (Enter)", attendBuffer, IM_ARRAYSIZE(attendBuffer), ImGuiInputTextFlags_EnterReturnsTrue))
                {
                    if (strlen(attendBuffer) == 0)
                    {
                        reclaimFocus = true;
                    }
                    else
                    {
                        for (int i = 0; i < guild.size(); ++i)
                        {
                            string inputName = attendBuffer;
                            string srcName = guild[i]->getName();
                            std::transform(inputName.begin(), inputName.end(), inputName.begin(), ::tolower);
                            std::transform(srcName.begin(), srcName.end(), srcName.begin(), ::tolower);
                            if (srcName.find(inputName) != string::npos)
                            {
                                time_t t = time(nullptr);
                                tm *now = localtime(&t);
                                char mysqlDate[16];
                                strftime(mysqlDate, sizeof(mysqlDate), "%Y-%m-%d", now);
                                char localDate[16];
                                strftime(localDate, sizeof(localDate), "%d-%m-%Y", now);


                                guild[i]->addAttendance(string(localDate));

                                if (isDbConnected)
                                {

                                    db.AddAttendance(guild[i]->getName(), string(mysqlDate));
                                }
                                reclaimFocus = true;
                                attendBuffer[0] = '\0';
                                break;
                            }
                        }
                    }
                }
                if (strlen(attendBuffer) > 0)
                {
                    bool found = false;
                    for (int i = 0; i < guild.size(); ++i)
                    {
                        string advicename = attendBuffer;
                        string srcName = guild[i]->getName();
                        std::transform(advicename.begin(), advicename.end(), advicename.begin(), ::tolower);
                        std::transform(srcName.begin(), srcName.end(), srcName.begin(), ::tolower);
                        if (srcName.find(advicename) != string::npos)
                        {
                            ImGui::TextDisabled("Підказка: %s", guild[i]->getName().c_str());
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                    {
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Такого гравця не знайдено!");
                    }
                }
                ImGui::Separator();
                ImGui::InputTextWithHint("Дата", "YYYY-MM-DD", datebuffer, IM_ARRAYSIZE(datebuffer));
                if (ImGui::InputText("Ім'я гравця", name_attend, IM_ARRAYSIZE(name_attend), ImGuiInputTextFlags_EnterReturnsTrue))
                {
                    ImGui::SetKeyboardFocusHere(-1);
                    ImGui::Separator();
                    string inputName = name_attend;
                    if (!inputName.empty())
                    {
                        for (int i = 0; i < guild.size(); ++i)
                        {
                            string srcName = guild[i]->getName();
                            std::transform(inputName.begin(), inputName.end(), inputName.begin(), ::tolower);
                            std::transform(srcName.begin(), srcName.end(), srcName.begin(), ::tolower);
                            if (srcName.find(inputName) != string::npos)
                            {
                                string inputDate(datebuffer);
                                string localDate = inputDate;
                                if (inputDate.length() == 10)
                                {
                                    localDate = inputDate.substr(8, 2) + '-' + inputDate.substr(5, 2) + '-' + inputDate.substr(0, 4);
                                }
                                if (isDbConnected)
                                {
                                    db.AddAttendance(guild[i]->getName(), inputDate);
                                }
                                guild[i]->addAttendance(localDate);
                                name_attend[0] = '\0';
                                pointsInput = 0;
                                break;
                            }
                        }
                    }
                }
                if (strlen(name_attend))
                {
                    bool found = false;
                    for (int i = 0; i < guild.size(); ++i)
                    {
                        string advice = name_attend;
                        string srcName = guild[i]->getName();
                        std::transform(advice.begin(), advice.end(), advice.begin(), ::tolower);
                        std::transform(srcName.begin(), srcName.end(), srcName.begin(), ::tolower);
                        if (srcName.find(advice) != string::npos)
                        {
                            ImGui::TextDisabled("Підказка: %s", guild[i]->getName().c_str());
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                    {
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Такого гравця не знайдено!");
                    }
                }
                ImGui::Separator();
                ImGui::Text("Статистика за сьогодні:");

                // ТАБЛИЦЯ 1
                if (ImGui::BeginTable("AttendTable", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
                {
                    ImGui::TableSetupColumn("Ім'я гравця");
                    ImGui::TableSetupColumn("Звання");
                    ImGui::TableSetupColumn("Атенд (Сьогодні)");
                    ImGui::TableHeadersRow();

                    for (int i = 0; i < guild.size(); ++i)
                    {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::Text("%s", guild[i]->getName().c_str());
                        ImGui::TableNextColumn();
                        ImGui::Text("%s", guild[i]->Rank().c_str());
                        ImGui::TableNextColumn();

                        int todayScore = guild[i]->getAttendanceDay(today);
                        if (todayScore > 0)
                        {
                            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "+%d", todayScore);
                        }
                        else
                        {
                            ImGui::TextDisabled("0");
                        }
                    }
                    ImGui::EndTable();
                }
                ImGui::EndTabItem();
            }

            // Вкладка: Щотижнева активність
            vector<string> activeWeekDates = GetCurrentWeekDates();
            if (ImGui::BeginTabItem("Щотижнева активність"))
            {

                // ТАБЛИЦЯ 2
                if (ImGui::BeginTable("Тижневий звіт", 9, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
                {
                    vector<string> weekHeaders = GenerateWeekHeaders(activeWeekDates);

                    ImGui::TableSetupColumn("Ім'я гравця", ImGuiTableColumnFlags_WidthStretch);
                    for (int i = 0; i < 7; i++)
                    {
                        ImGui::TableSetupColumn(weekHeaders[i].c_str());
                    }
                    ImGui::TableSetupColumn("Загальна");
                    ImGui::TableHeadersRow();

                    for (int i = 0; i < guild.size(); ++i)
                    {
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        int weekly_sum = 0;
                        ImGui::Text("%s", guild[i]->getName().c_str());
                        for (int day = 0; day < 7; day++)
                        {
                            ImGui::TableNextColumn();
                            int dayScore = guild[i]->getAttendanceDay(activeWeekDates[day]);
                            if (dayScore > 0)
                            {
                                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "+%d", dayScore);
                                weekly_sum += dayScore;
                            }
                            else
                            {
                                ImGui::TextDisabled("-");
                            }
                        }
                        ImGui::TableNextColumn();
                        if (weekly_sum > 0)
                        {
                            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "%d", weekly_sum);
                        }
                        else
                        {
                            ImGui::TextDisabled("0");
                        }
                    }
                    ImGui::EndTable();
                }
                ImGui::EndTabItem();
            }

            // Вкладка: Сезонна звітність
            if (ImGui::BeginTabItem("Видалення відвідуваностей"))
            {

                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    else if (currentTab == 2)
    {
        ImGui::InputInt("Кількість балів", &pointsInput);
        ImGui::InputTextWithHint("Дата", "YYYY-MM-DD", datebuffer, IM_ARRAYSIZE(datebuffer));
        if(ImGui::InputText("Ім'я гравця", nameBuffer, IM_ARRAYSIZE(nameBuffer), ImGuiInputTextFlags_EnterReturnsTrue))
        {   
            ImGui::SetKeyboardFocusHere (-1);
            string inputName = nameBuffer;
            if (!inputName.empty())
            {
                for (int i = 0; i < guild.size(); ++i)
                {
                    string srcName = guild[i]->getName();
                    std::transform(inputName.begin(), inputName.end(), inputName.begin(), ::tolower);
                    std::transform(srcName.begin(), srcName.end(), srcName.begin(), ::tolower);
                    if (srcName.find(inputName) != string::npos)
                    {
                        string inputDate(datebuffer);
                        string localDate = inputDate;
                        if (inputDate.length() == 10)
                        {
                            localDate = inputDate.substr(8, 2) + "-" + inputDate.substr(5, 2) + "-" + inputDate.substr(0, 4);
                        }
                        if (isDbConnected)
                        {
                            db.AddPoints(guild[i]->getName(), inputDate, pointsInput);
                        }
                        guild[i]->addPoints(localDate, pointsInput);
                        nameBuffer[0] = '\0';
                        break;
                    }
                }
            }
        }
        if (strlen(nameBuffer))
                {
                    bool found = false;
                    for (int i = 0; i < guild.size(); ++i)
                    {
                        string advice = nameBuffer;
                        string srcName = guild[i]->getName();
                        std::transform(advice.begin(), advice.end(), advice.begin(), ::tolower);
                        std::transform(srcName.begin(), srcName.end(), srcName.begin(), ::tolower);
                        if (srcName.find(advice) != string::npos)
                        {
                            ImGui::TextDisabled("Підказка: %s", guild[i]->getName().c_str());
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                    {
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Такого гравця не знайдено!");
                    }
                }
        vector<string> activeWeekDates = GetCurrentWeekDates();
        if (ImGui::BeginTable("Цьоготижневі показники", 8, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
        {
            vector<string> weekHeaders = GenerateWeekHeaders(activeWeekDates);

            ImGui::TableSetupColumn("Ім'я гравця", ImGuiTableColumnFlags_WidthStretch);
            for (int i = 0; i < 7; i++)
            {
                ImGui::TableSetupColumn(weekHeaders[i].c_str());
            }

            ImGui::TableHeadersRow();
            for (int i = 0; i < guild.size(); ++i)
            {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::Text("%s", guild[i]->getName().c_str());
                for (int day = 0; day < 7; day++)
                {
                    ImGui::TableNextColumn();
                    int dayScore = guild[i]->getPointsDay(activeWeekDates[day]);
                    if (dayScore > 0)
                    {
                        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "+%d", dayScore);
                    }
                    else if (dayScore < 0)
                    {
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%d", dayScore);
                    }
                    else
                    {
                        ImGui::TextDisabled("-");
                    }
                }
            }
            ImGui::EndTable();
        }
    }

    // Закриваємо Main Content
    ImGui::EndChild();

    // Спливаючі вікна
    if (shouldOpenPopup)
    {
        ImGui::OpenPopup("Керування званнями");
        shouldOpenPopup = false;
    }
    ImGui::SetNextWindowSize(ImVec2(520.0f, 300.0f), ImGuiCond_Appearing);
    if (ImGui::BeginPopupModal("Керування званнями", NULL, ImGuiWindowFlags_AlwaysAutoResize))
    {
        rank_control(guild, selectedMemberIndex);
        ImGui::EndPopup();
    }

    ImGui::End();
}
