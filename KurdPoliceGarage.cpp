#include <windows.h>
#include <vector>
#include <string>

#define IMPORT __declspec(dllimport)
IMPORT void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
IMPORT void scriptUnregister(HMODULE module);
IMPORT void scriptWait(DWORD time);
IMPORT void nativeInit(UINT64 hash);
IMPORT void nativePush64(UINT64 val);
IMPORT PUINT64 nativeCall();

typedef DWORD Void;
typedef int Any;
typedef unsigned int uint;
typedef int Hash;
typedef int Entity;
typedef int Player;
typedef int Ped;
typedef int Vehicle;

struct Vector3 {
    alignas(8) float x;
    alignas(8) float y;
    alignas(8) float z;
};

static void WAIT(DWORD time) { scriptWait(time); }

template <typename T>
static void nativePush(T val) {
    UINT64 val64 = 0;
    *reinterpret_cast<T*>(&val64) = val;
    nativePush64(val64);
}

template <typename R, typename... Args>
static R invoke(UINT64 hash, Args... args) {
    nativeInit(hash);
    int dummy[] = { 0, ((void)nativePush(args), 0)... };
    (void)dummy;
    return *reinterpret_cast<R*>(nativeCall());
}

namespace PLAYER {
    static Ped PLAYER_PED_ID() { return invoke<Ped>(0xD80958FC74E988A6); }
}
namespace ENTITY {
    static Vector3 GET_ENTITY_COORDS(Entity entity, BOOL alive) { return invoke<Vector3>(0x3FEF770D40960D5A, entity, alive); }
    static BOOL DOES_ENTITY_EXIST(Entity entity) { return invoke<BOOL>(0x7239B21A38F536BA, entity); }
}
namespace GAMEPLAY {
    static Hash GET_HASH_KEY(char* string) { return invoke<Hash>(0xD24D37CC275948CC, string); }
    static float GET_DISTANCE_BETWEEN_COORDS(float x1, float y1, float z1, float x2, float y2, float z2, BOOL useZ) { return invoke<float>(0xF1B760881820C952, x1, y1, z1, x2, y2, z2, useZ); }
    static void CLEAR_AREA_OF_VEHICLES(float x, float y, float z, float radius, BOOL p4, BOOL p5, BOOL p6, BOOL p7, BOOL p8) { invoke<Void>(0x01C7B9B38428AEB6, x, y, z, radius, p4, p5, p6, p7, p8); }
}
namespace UI {
    static void _SET_NOTIFICATION_TEXT_ENTRY(char* type) { invoke<Void>(0x202709F4C58A0424, type); }
    static void _ADD_TEXT_COMPONENT_STRING(char* text) { invoke<Void>(0x6C188BE134E074AA, text); }
    static int _DRAW_NOTIFICATION(BOOL blink, BOOL p1) { return invoke<int>(0x2ED7843F8F801023, blink, p1); }
    static void SET_TEXT_FONT(int p0) { invoke<Void>(0x66E0276CC5F6B9DA, p0); }
    static void SET_TEXT_SCALE(float p0, float p1) { invoke<Void>(0x07C837F9A01C34C9, p0, p1); }
    static void SET_TEXT_COLOUR(int r, int g, int b, int a) { invoke<Void>(0xBE6B23FFA53FB442, r, g, b, a); }
    static void SET_TEXT_OUTLINE() { invoke<Void>(0x2513DFB0FB8400FE); }
    static void SET_TEXT_CENTRE(BOOL align) { invoke<Void>(0xC02F4DBFB51D988B, align); }
    static void _SET_TEXT_ENTRY(char* text) { invoke<Void>(0x25FBB336DF1804CB, text); }
    static void _DRAW_TEXT(float x, float y) { invoke<Void>(0xCD015E5BB0D96A57, x, y); }
}
namespace STREAMING {
    static BOOL IS_MODEL_IN_CDIMAGE(Hash model) { return invoke<BOOL>(0x35B9E0803292B641, model); }
    static BOOL IS_MODEL_A_VEHICLE(Hash model) { return invoke<BOOL>(0x19AAC8F07BFEC53E, model); }
    static void REQUEST_MODEL(Hash model) { invoke<Void>(0x963D27A58DF860AC, model); }
    static BOOL HAS_MODEL_LOADED(Hash model) { return invoke<BOOL>(0x98A4EB5D89A0C952, model); }
    static void SET_MODEL_AS_NO_LONGER_NEEDED(Hash model) { invoke<Void>(0xE532F5D78798DAAB, model); }
}
namespace VEHICLE {
    static void DELETE_VEHICLE(Vehicle* vehicle) { invoke<Void>(0xEA386986E786A54F, vehicle); }
    static Vehicle CREATE_VEHICLE(Hash modelHash, float x, float y, float z, float heading, BOOL isNetwork, BOOL p6) { return invoke<Vehicle>(0xAF35D0D2583051B0, modelHash, x, y, z, heading, isNetwork, p6); }
    static BOOL SET_VEHICLE_ON_GROUND_PROPERLY(Vehicle vehicle) { return invoke<BOOL>(0x49733E92263139D1, vehicle); }
    static void SET_VEHICLE_DIRT_LEVEL(Vehicle vehicle, float dirtLevel) { invoke<Void>(0x79D3B596FE44EE8B, vehicle, dirtLevel); }
    static void SET_VEHICLE_DOORS_LOCKED(Vehicle vehicle, int doorLockStatus) { invoke<Void>(0xB664292EAECF7FA6, vehicle, doorLockStatus); }
    static void SET_VEHICLE_COLOURS(Vehicle vehicle, int colorPrimary, int colorSecondary) { invoke<Void>(0x4F1D4BE3A7F24601, vehicle, colorPrimary, colorSecondary); }
    static void SET_VEHICLE_WINDOW_TINT(Vehicle vehicle, int tint) { invoke<Void>(0x57C51E6BAD752696, vehicle, tint); }
    static void SET_VEHICLE_MOD_KIT(Vehicle vehicle, int modKit) { invoke<Void>(0x1F2AA07F00B3217A, vehicle, modKit); }
    static void SET_VEHICLE_TYRES_CAN_BURST(Vehicle vehicle, BOOL value) { invoke<Void>(0xEB9DC3C7D8596C46, vehicle, value); }
}
namespace PED {
    static void SET_PED_INTO_VEHICLE(Ped ped, Vehicle vehicle, int seatIndex) { invoke<Void>(0xF75B0D629E1C063D, ped, vehicle, seatIndex); }
    static BOOL IS_PED_IN_ANY_VEHICLE(Ped ped, BOOL atGetIn) { return invoke<BOOL>(0x997ABD671D25CA0B, ped, atGetIn); }
}
namespace AUDIO {
    static void PLAY_SOUND_FRONTEND(int soundId, char* audioName, char* audioRef, BOOL p3) { invoke<Void>(0x67C540AA08E4A6F5, soundId, audioName, audioRef, p3); }
}
namespace GRAPHICS {
    static void DRAW_RECT(float x, float y, float width, float height, int r, int g, int b, int a) { invoke<Void>(0x3A618A217E5154F0, x, y, width, height, r, g, b, a); }
    static void DRAW_MARKER(int type, float posX, float posY, float posZ, float dirX, float dirY, float dirZ, float rotX, float rotY, float rotZ, float scaleX, float scaleY, float scaleZ, int red, int green, int blue, int alpha, BOOL bobUpAndDown, BOOL faceCamera, int p19, BOOL rotate, char* textureDict, char* textureName, BOOL drawOnEnts) { invoke<Void>(0x28477EC23D892089, type, posX, posY, posZ, dirX, dirY, dirZ, rotX, rotY, rotZ, scaleX, scaleY, scaleZ, red, green, blue, alpha, bobUpAndDown, faceCamera, p19, rotate, textureDict, textureName, drawOnEnts); }
}
namespace CONTROLS {
    static void DISABLE_CONTROL_ACTION(int inputGroup, int control, BOOL disable) { invoke<Void>(0xFE99B66D079CF6BC, inputGroup, control, disable); }
    static BOOL IS_CONTROL_JUST_PRESSED(int inputGroup, int control) { return invoke<BOOL>(0x580417101DDB492F, inputGroup, control); }
    static BOOL IS_DISABLED_CONTROL_JUST_PRESSED(int inputGroup, int control) { return invoke<BOOL>(0x91AEF906BCA88877, inputGroup, control); }
}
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

    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 0.5f), menuW, stripeH, 215, 25, 32, 235);
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), menuW, stripeH, 245, 245, 245, 235);
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 2.5f), menuW, stripeH, 35, 155, 65, 235);

    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.036f, 0.056f, 250, 190, 0, 255);
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.048f, 0.028f, 250, 190, 0, 255);
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.022f, 0.072f, 250, 190, 0, 255);

    DrawText2D("GARAJI SAYARAY POLICE", menuX, topY + 0.012f, 0.44f, 255, 255, 255, 255);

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
            CONTROLS::DISABLE_CONTROL_ACTION(2, 27, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 172, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 173, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 188, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 187, true);

            DrawKurdistanMenu();

            int total = (int)policeCars.size();

            if ((GetAsyncKeyState(0x26) & 1) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 172) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 188)) {
                selectedIndex--;
                if (selectedIndex < 0) selectedIndex = total - 1;
                AUDIO::PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
            }

            if ((GetAsyncKeyState(0x28) & 1) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 173) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 187)) {
                selectedIndex++;
                if (selectedIndex >= total) selectedIndex = 0;
                AUDIO::PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
            }

            if ((GetAsyncKeyState(0x0D) & 1) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 201) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 21)) {
                AUDIO::PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
                SpawnSelectedCar(policeCars[selectedIndex]);
                menuOpen = false;
            }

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
