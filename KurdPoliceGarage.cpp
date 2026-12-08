#include "inc\main.h"
#include "inc\natives.h"
#include "inc\types.h"
#include "inc\enums.h"
#include <vector>
#include <string>

struct PoliceCar {
    std::string displayName;
    std::string primaryModel;
    std::string fallbackModel;
    bool isVIP;
};

const float GARAGE_X = 442.5f;
const float GARAGE_Y = -1017.8f;
const float GARAGE_Z = 28.6f;

const float SPAWN_X = 436.2f;
const float SPAWN_Y = -1015.5f;
const float SPAWN_Z = 28.7f;
const float SPAWN_HEADING = 90.0f;

bool menuOpen = false;
bool wasInCircle = false;
int selectedIndex = 0;
Vehicle lastSpawnedCar = 0;

std::vector<PoliceCar> policeCars = {
    {"1. Baller Armored (Barewbar)", "baller6", "fbi2", true},
    {"2. FIB Buffalo (Jegri Police)", "fbi", "police3", false},
    {"3. Dorado Cruiser (Afsari Police)", "poldorado", "sheriff2", false}
};

void ShowNotification(const char* msg) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)msg);
    UI::_DRAW_NOTIFICATION(false, false);
}

void DrawText2D(const char* text, float x, float y, float scale, int r, int g, int b, int a) {
    UI::SET_TEXT_FONT(4);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_OUTLINE();
    UI::SET_TEXT_CENTRE(true);
    UI::_SET_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text);
    UI::_DRAW_TEXT(x, y);
}

void SpawnSelectedCar(PoliceCar car) {
    Hash vehHash = GAMEPLAY::GET_HASH_KEY((char*)car.primaryModel.c_str());

    if (!STREAMING::IS_MODEL_IN_CDIMAGE(vehHash) || !STREAMING::IS_MODEL_A_VEHICLE(vehHash)) {
        vehHash = GAMEPLAY::GET_HASH_KEY((char*)car.fallbackModel.c_str());
        if (!STREAMING::IS_MODEL_IN_CDIMAGE(vehHash) || !STREAMING::IS_MODEL_A_VEHICLE(vehHash)) {
            ShowNotification("~r~Kisha haya la modeli sayaraka!");
            return;
        }
    }

    STREAMING::REQUEST_MODEL(vehHash);
    int timeout = 0;
    while (!STREAMING::HAS_MODEL_LOADED(vehHash) && timeout < 150) {
        WAIT(10);
        timeout++;
    }

    if (!STREAMING::HAS_MODEL_LOADED(vehHash)) {
        ShowNotification("~r~Sayaraka load nabu!");
        return;
    }

    if (lastSpawnedCar != 0 && ENTITY::DOES_ENTITY_EXIST(lastSpawnedCar)) {
        VEHICLE::DELETE_VEHICLE(&lastSpawnedCar);
    }

    GAMEPLAY::CLEAR_AREA_OF_VEHICLES(SPAWN_X, SPAWN_Y, SPAWN_Z, 5.0f, false, false, false, false, false);

    Vehicle veh = VEHICLE::CREATE_VEHICLE(vehHash, SPAWN_X, SPAWN_Y, SPAWN_Z, SPAWN_HEADING, true, false);
    if (ENTITY::DOES_ENTITY_EXIST(veh)) {
        lastSpawnedCar = veh;
        VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(veh);
        VEHICLE::SET_VEHICLE_DIRT_LEVEL(veh, 0.0f);
        VEHICLE::SET_VEHICLE_DOORS_LOCKED(veh, 1);

        if (car.isVIP) {
            VEHICLE::SET_VEHICLE_COLOURS(veh, 12, 12);
            VEHICLE::SET_VEHICLE_WINDOW_TINT(veh, 1);
            VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
            VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(veh, false);
        }

        Ped playerPed = PLAYER::PLAYER_PED_ID();
        PED::SET_PED_INTO_VEHICLE(playerPed, veh, -1);

        AUDIO::PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(vehHash);
        ShowNotification("~g~Sayaray Police amadaya!");
    }
}

void DrawKurdistanMenu() {
    float menuX = 0.5f;
    float menuW = 0.36f;
    float stripeH = 0.068f;
    float topY = 0.22f;

    // Rangi Sur (Red)
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 0.5f), menuW, stripeH, 215, 25, 32, 235);
    // Rangi Spi (White)
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), menuW, stripeH, 245, 245, 245, 235);
    // Rangi Sawz (Green)
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 2.5f), menuW, stripeH, 35, 155, 65, 235);

    // Xori Zard la nawarast (Yellow Sun)
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.036f, 0.056f, 250, 190, 0, 255);
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.048f, 0.028f, 250, 190, 0, 255);
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.022f, 0.072f, 250, 190, 0, 255);

    // Nawnishani Sarawa
    DrawText2D("GARAJI SAYARAY POLICE", menuX, topY + 0.012f, 0.44f, 255, 255, 255, 255);

    // Listi Sayarakan
    int total = (int)policeCars.size();
    for (int i = 0; i < total; i++) {
        float itemY = topY + 0.055f + (i * 0.043f);
        if (i == selectedIndex) {
            std::string activeText = "> " + policeCars[i].displayName + " <";
            DrawText2D(activeText.c_str(), menuX, itemY, 0.40f, 255, 230, 0, 255);
        } else {
            DrawText2D(policeCars[i].displayName.c_str(), menuX, itemY, 0.37f, 255, 255, 255, 255);
        }
    }

    // Renmayi Xwarawa
    DrawText2D("[Up/Down] Jula | [A] Dagrtin | [X] Daxstn", menuX, topY + (stripeH * 3.0f) + 0.005f, 0.34f, 255, 255, 255, 255);
}

void ScriptMain() {
    while (true) {
        Ped playerPed = PLAYER::PLAYER_PED_ID();
        Vector3 playerPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);

        float dist = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(playerPos.x, playerPos.y, playerPos.z, GARAGE_X, GARAGE_Y, GARAGE_Z, true);

        if (dist < 40.0f) {
            GRAPHICS::DRAW_MARKER(1, GARAGE_X, GARAGE_Y, GARAGE_Z - 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f, 3.0f, 1.0f, 0, 110, 255, 160, false, true, 2, false, false, false, false);
        }

        // Har ka chwa naw baznaka ba pyada, menu-yaka bkatawa
        if (dist < 2.3f && !PED::IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
            if (!wasInCircle) {
                wasInCircle = true;
                menuOpen = true;
                selectedIndex = 0;
            }
        } else {
            wasInCircle = false;
            menuOpen = false;
        }

        if (menuOpen) {
            // Qflkrdni telefon w jula ta dugmay Up/Down bcheta naw menu-yaka
            CONTROLS::DISABLE_CONTROL_ACTION(2, 27, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 172, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 173, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 188, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 187, true);

            DrawKurdistanMenu();

            int total = (int)policeCars.size();

            // Dugmay Sarawa (Keyboard Up 0x26 yan Controller D-Pad Up 172/188)
            if ((GetAsyncKeyState(0x26) & 1) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 172) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 188)) {
                selectedIndex--;
                if (selectedIndex < 0) selectedIndex = total - 1;
                AUDIO::PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
            }

            // Dugmay Xwarawa (Keyboard Down 0x28 yan Controller D-Pad Down 173/187)
            if ((GetAsyncKeyState(0x28) & 1) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 173) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 187)) {
                selectedIndex++;
                if (selectedIndex >= total) selectedIndex = 0;
                AUDIO::PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
            }

            // Dugmay Halbzhardn (Enter 0x0D yan Controller A 201 / Sprint 21)
            if ((GetAsyncKeyState(0x0D) & 1) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 201) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 21)) {
                AUDIO::PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
                SpawnSelectedCar(policeCars[selectedIndex]);
                menuOpen = false;
            }

            // Dugmay Daxstn (Backspace 0x08 yan Controller X 202 / Jump 22)
            if ((GetAsyncKeyState(0x08) & 1) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 202) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 22)) {
                AUDIO::PLAY_SOUND_FRONTEND(-1, "BACK", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
                menuOpen = false;
            }
        }

        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
