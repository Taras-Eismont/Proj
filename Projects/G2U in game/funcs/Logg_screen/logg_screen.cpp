#pragma once
#include "logg_screen.h"
bool LoginScreen(GLuint bgTexture)
{
    static char pass[32] = "";
    static char user[32] = "";
    static int SystemBut = 0;
    static bool isAuthenticated = false;
    ImGuiIO &io = ImGui::GetIO();
    if (bgTexture != 0)
    {
        ImGui::GetBackgroundDrawList()->AddImage(
            (void *)(intptr_t)bgTexture,
            ImVec2(0, 0),
            io.DisplaySize);
    }

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(io.DisplaySize);
    ImGuiWindowFlags bg_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBackground;

    ImGui::Begin("Logging in screen", nullptr, bg_flags);
    ImVec2 boxsize(380.0f, 450.0f);
    ImVec2 centerpos;
    centerpos.x = (io.DisplaySize.x - boxsize.x) * 0.5f;
    centerpos.y = (io.DisplaySize.y - boxsize.y) * 0.5f;
    ImGui::SetCursorPos(centerpos);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 15.0f);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.1f, 0.1f, 0.15f, 0.4f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.6f, 0.6f, 0.8f, 0.3f));
    ImGui::BeginChild("LoginBox", boxsize, true, ImGuiWindowFlags_NoScrollbar);
    float windowWidth = ImGui::GetWindowSize().x;
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    const char *title = "Login";
    float titleWidth = ImGui::CalcTextSize(title).x;
    ImGui::SetCursorPosX((windowWidth - titleWidth) * 0.5f);
    ImGui::SetWindowFontScale(1.8f);
    ImGui::Text("%s", title);
    ImGui::SetWindowFontScale(1.0f);
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    float inputWidth = 300.0f;
    ImGui::SetCursorPosX((windowWidth - inputWidth) * 0.5f);
    ImGui::Text("Username");
    ImGui::SetCursorPosX((windowWidth - inputWidth) * 0.5f);
    ImGui::SetNextItemWidth(inputWidth);
    ImGui::InputText("##user", user, IM_ARRAYSIZE(user));
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::SetCursorPosX((windowWidth - inputWidth) * 0.5f);
    ImGui::Text("Password");
    ImGui::SetCursorPosX((windowWidth - inputWidth) * 0.5f);
    ImGui::SetNextItemWidth(inputWidth);
    ImGui::InputText("##pass", pass, IM_ARRAYSIZE(pass), ImGuiInputTextFlags_Password);
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();
    ImVec2 buttonSize(300.0f, 45.0f);
    ImGui::SetCursorPosX((windowWidth - buttonSize.x) * 0.5f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 25.0f);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.95f, 0.95f, 0.95f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.8f, 0.8f, 0.8f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.1f, 0.1f, 0.1f, 1.0f));
    if (ImGui::Button("Login", buttonSize))
    {
        string inputUser(user);
        string InputPass(pass);
        string hashedInput;
        string hashedLogg;
        picosha2::hash256_hex_string(inputUser, hashedLogg);
        picosha2::hash256_hex_string(InputPass, hashedInput);
        string correctHash = "2319f57cfe9e4635372fc24cda0bc7c445e6ce224e4fabb2284669078a83e253";
        string correctHashLog = "8c6976e5b5410415bde908bd4dee15dfb167a9c873fc4bb8a81f6f2ab448a918";
        if (hashedLogg == correctHashLog && hashedInput == correctHash)
        {
            isAuthenticated = true;
        }
        memset(pass, 0, sizeof(pass));
        InputPass.clear();
    }

    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar();
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar();
    ImGui::End();
    return isAuthenticated;
}