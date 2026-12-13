#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
// --- Модулі ---
#include "Players/Member/Member.h"
#include "imgui/GuiManager.h"
#include "funcs/Logg_screen/logg_screen.h"
// --- Бібліотеки для графіки (ImGui + GLFW) ---
#include "vendor/imgui/imgui.h"
#include "vendor/imgui/imgui_impl_glfw.h"
#include "vendor/imgui/imgui_impl_opengl3.h"
#include <GLFW/glfw3.h> // Полотно для вікна

using namespace std;

// Функція, яка ловить помилки створення вікна
static void glfw_error_callback(int error, const char *description)
{
    cerr << "GLFW Error " << error << ": " << description << endl;
}

int main()
{

    setlocale(LC_ALL, "uk_UA.UTF-8");
    // 1.Налаштування вікна (GLFW)
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        return 1;

    // Створюємо вікно 1680x920 з назвою
    GLFWwindow *window = glfwCreateWindow(1680, 920, "G2U Guild Manager", nullptr, nullptr);
    if (window == nullptr)
        return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Вмикаємо вертикальну синхронізацію

    // 2.Налаштування ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 18.0f, nullptr, io.Fonts->GetGlyphRangesCyrillic());

    ImGui::StyleColorsDark();

    // Підключаємо ImGui до нашого вікна GLFW та відеокарти
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Створюємо нашу гільдію
    vector<Member *> guild;
    GLuint my_background_texture = 0;
    int my_image_width = 0;
    int my_image_height = 0;

    // Шлях до твоєї картинки (поклади її поруч з main.exe)
    bool ret = LoadTextureFromFile("icons/idei-dlya-foto-v-pole-2.jpg", &my_background_texture, &my_image_width, &my_image_height);
    if (!ret)
    {
        std::cout << "Не вдалося завантажити картинку фону!" << std::endl;
    }

    // 3. ГОЛОВНИЙ ЦИКЛ ПРОГРАМИ (Працює 60 разів на секунду)
    while (!glfwWindowShouldClose(window))
    {
        // Ловимо рухи мишки та натискання клавіатури
        glfwPollEvents();

        // Кажемо ImGui: "Починаємо малювати новий кадр!"
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        static bool isUserLoggedIn = false;

        if (!isUserLoggedIn)
        {
            // Передача текстури у функцію
            isUserLoggedIn = LoginScreen(my_background_texture);
        }
        else
        {
            DrawGuildInterface(guild);
        }
        // ==========================================
        // ТУТ ЗАКІНЧУЄТЬСЯ ТВІЙ ІНТЕРФЕЙС
        // ==========================================

        // 4.Рендеринг
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.05f, 0.1f, 0.15f, 1.0f); // Колір фону (темно-сірий)
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // 5. ОЧИЩЕННЯ ПАМ'ЯТІ (Коли користувач натиснув хрестик)
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}