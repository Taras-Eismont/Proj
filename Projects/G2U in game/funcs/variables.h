#pragma once
#include <vector>
#include "../vendor/imgui/imgui.h"
#include "../Database/DatabaseManager.h"
#include "../Players/Member/Member.h"
static char nameBuffer[128] = "";
static char searchBuffer[128] = "";
static char scnameBuffer[128] = "";
static char attendBuffer[128] = "";
static char datebuffer[16] = "";
static bool reclaimFocus = false;
static int levelInput = 1;
static int pointsInput = 1;
static int classChoice = 0;
static bool shouldOpenPopup = false;
static DatabaseManager db;
static bool isDbConnected = false;
static bool isDbLoaded = false;
static char name_attend[128] = "";