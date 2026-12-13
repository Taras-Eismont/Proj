#pragma once
#include <vector>
#include "../Players/Member/Member.h"
#include "../vendor/glfw/include/GLFW/glfw3.h"

bool LoginScreen();
void DrawGuildInterface(std::vector<Member *> &guild);
bool LoadTextureFromFile(const char *filename, GLuint *out_texture, int *out_width, int *out_height);