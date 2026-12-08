#include "inc\main.h"
#include "inc\natives.h"
#include "inc\types.h"
#include "inc\enums.h"
#include <string>

const float GARAGE_X = 442.5f;
const float GARAGE_Y = -1017.8f;
const float GARAGE_Z = 28.6f;

const float SPAWN_X = 436.2f;
const float SPAWN_Y = -1015.5f;
const float SPAWN_Z = 28.7f;
const float SPAWN_HEADING = 90.0f;

Vehicle lastSpawnedCar = 0;
DWORD lastSpawnTime = 0;

int GetPoliceRank() {
    Ped playerPed = PLAYER::PLAYER_PED_ID();
    Hash currentModel = ENTITY::GET_ENTITY_MODEL(playerPed);

    if (currentModel == GAMEPLAY::GET_HASH_KEY("a_m_y_business_02") ||
        currentModel == GAMEPLAY::GET_HASH_KEY("s_m_y_sheriff_01")) {
        return 3;
    }

    if (currentModel == GAMEPLAY::GET_HASH_KEY("u_m_m_fibarchitect") ||
        currentModel == GAMEPLAY::GET_HASH_KEY("ig_bankman")) {
        return 2;
    }

    if (currentModel == GAMEPLAY::GET_HASH_KEY("a_m_m_business_01") ||
        currentModel == GAMEPLAY::GET_HASH_KEY("a_m_y_business_03") ||
        currentModel == GAMEPLAY::GET_HASH_KEY("s_m_m_highsec_01") ||
        currentModel == GAMEPLAY::GET_HASH_KEY("s_m_y_cop_01") ||
        currentModel == GAMEPLAY::GET_HASH_KEY("s_m_y_hwaycop_01")) {
        return 1;
    }

    return 0;
}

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

void AutoSpawnForRank(int rank) {
    const char* primaryModel = "";
    const char* fallbackModel = "";
    const char* notifyMsg = "";
    bool isVIP = false;

    if (rank == 3) {
        primaryModel = "baller6";
        fallbackModel = "fbi2";
        notifyMsg = "~b~Barewbar: ~g~Baller Armored amadaya!";
        isVIP = true;
    } else if (rank == 2) {
        primaryModel = "fbi";
        fallbackModel = "police3";
        notifyMsg = "~b~Jegri Police: ~g~FIB Buffalo amadaya!";
        isVIP = false;
    } else if (rank == 1) {
        primaryModel = "poldorado";
        fallbackModel = "sheriff2";
        notifyMsg = "~b~Afsari Police: ~g~Dorado Cruiser amadaya!";
        isVIP = false;
    } else {
        return;
    }

    Hash vehHash = GAMEPLAY::GET_HASH_KEY((char*)primaryModel);

    if (!STREAMING::IS_MODEL_IN_CDIMAGE(vehHash) || !STREAMING::IS_MODEL_A_VEHICLE(vehHash)) {
        vehHash = GAMEPLAY::GET_HASH_KEY((char*)fallbackModel);
        if (!STREAMING::IS_MODEL_IN_CDIMAGE(vehHash) || !STREAMING::IS_MODEL_A_VEHICLE(vehHash)) {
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

        if (isVIP) {
            VEHICLE::SET_VEHICLE_COLOURS(veh, 12, 12);
            VEHICLE::SET_VEHICLE_WINDOW_TINT(veh, 1);
            VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
            VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(veh, false);
        }

        Ped playerPed = PLAYER::PLAYER_PED_ID();
        PED::SET_PED_INTO_VEHICLE(playerPed, veh, -1);

        AUDIO::PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(vehHash);
        ShowNotification(notifyMsg);
    }
}

void ScriptMain() {
    while (true) {
        Ped playerPed = PLAYER::PLAYER_PED_ID();
        Vector3 playerPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);

        float dist = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(playerPos.x, playerPos.y, playerPos.z, GARAGE_X, GARAGE_Y, GARAGE_Z, true);

        if (dist < 40.0f) {
            GRAPHICS::DRAW_MARKER(1, GARAGE_X, GARAGE_Y, GARAGE_Z - 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f, 3.0f, 1.0f, 0, 110, 255, 160, false, true, 2, false, false, false, false);
        }

        if (dist < 2.2f && !PED::IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
            int rank = GetPoliceRank();

            if (rank > 0) {
                if (GAMEPLAY::GET_GAME_TIMER() - lastSpawnTime > 3000) {
                    lastSpawnTime = GAMEPLAY::GET_GAME_TIMER();
                    AutoSpawnForRank(rank);
                }
            } else {
                DrawText2D("~r~Am garaja tanha bo Police-a!", 0.5f, 0.82f, 0.45f, 255, 80, 80, 255);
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
