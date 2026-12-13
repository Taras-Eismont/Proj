#include "rank_contr.h"
void rank_control(vector<Member *> &guild, int &selectedMemberIndex)
{
    static char newTitleBuffer[128] = "";
    static char deleteTitleBuffer[128] = "";
    if (selectedMemberIndex >= 0 && selectedMemberIndex < guild.size())
    {
        ImGui::Text("Гравець: %s", guild[selectedMemberIndex]->getName().c_str());
        ImGui::Text("Поточні звання: %s", guild[selectedMemberIndex]->getTitlesString().c_str());
        ImGui::Separator();

        ImGui::InputText("Нове звання", newTitleBuffer, IM_ARRAYSIZE(newTitleBuffer));
        ImGui::InputText("Прибрати звання", deleteTitleBuffer, IM_ARRAYSIZE(deleteTitleBuffer));

        if (ImGui::Button("Додати!", ImVec2(120, 0)))
        {
            string title(newTitleBuffer);
            if (!title.empty())
            {
                guild[selectedMemberIndex]->addTitle(title);
                newTitleBuffer[0] = '\0';
            }
        }
        ImGui::SameLine();

        if (ImGui::Button("Видалити.", ImVec2(120, 0)))
        {
            string title(deleteTitleBuffer);
            if (!title.empty())
            {
                guild[selectedMemberIndex]->deleteTitle(title);
                deleteTitleBuffer[0] = '\0';
            }
        }
        ImGui::SameLine();

        if (ImGui::Button("Закрити", ImVec2(120, 0)))
        {
            ImGui::CloseCurrentPopup();
            selectedMemberIndex = -1;
        }
    }
}
