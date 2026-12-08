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
IMPORT PUINT64 getGlobalPtr(int globalId);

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
    static void SET_ENTITY_AS_MISSION_ENTITY(Entity entity, BOOL p1, BOOL p2) { invoke<Void>(0xAD738C3085FE7E11, entity, p1, p2); }
}
namespace NETWORK {
    static void NETWORK_REGISTER_ENTITY_AS_NETWORKED(Entity entity) { invoke<Void>(0x06FAACD625D80CAA, entity); }
    static int VEH_TO_NET(Vehicle vehicle) { return invoke<int>(0xB4C94523F023419C, vehicle); }
    static void SET_NETWORK_ID_EXISTS_ON_ALL_MACHINES(int netId, BOOL toggle) { invoke<Void>(0xE05E81A888FA63C8, netId, toggle); }
}
namespace GAMEPLAY {
    static Hash GET_HASH_KEY(char* string) { return invoke<Hash>(0xD24D37CC275948CC, string); }
    static float GET_DISTANCE_BETWEEN_COORDS(float x1, float y1, float z1, float x2, float y2, float z2, BOOL useZ) { return invoke<float>(0xF1B760881820C952, x1, y1, z1, x2, y2, z2, useZ); }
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
    static void REQUEST_MODEL(Hash model) { invoke<Void>(0x963D27A58DF860AC, model); }
    static BOOL HAS_MODEL_LOADED(Hash model) { return invoke<BOOL>(0x98A4EB5D89A0C952, model); }
    static void SET_MODEL_AS_NO_LONGER_NEEDED(Hash model) { invoke<Void>(0xE532F5D78798DAAB, model); }
}
namespace VEHICLE {
    static void DELETE_VEHICLE(Vehicle* vehicle) { invoke<Void>(0xEA386986E786A54F, vehicle); }
    static Vehicle CREATE_VEHICLE(Hash modelHash, float x, float y, float z, float heading, BOOL isNetwork, BOOL p6) { return invoke<Vehicle>(0xAF35D0D2583051B0, modelHash, x, y, z, heading, isNetwork, p6); }
    static BOOL SET_VEHICLE_ON_GROUND_PROPERLY(Vehicle vehicle) { return invoke<BOOL>(0x49733E92263139D1, vehicle); }
    static void SET_VEHICLE_COLOURS(Vehicle vehicle, int colorPrimary, int colorSecondary) { invoke<Void>(0x4F1D4BE3A7F24601, vehicle, colorPrimary, colorSecondary); }
    static void SET_VEHICLE_WINDOW_TINT(Vehicle vehicle, int tint) { invoke<Void>(0x57C51E6BAD752696, vehicle, tint); }
    static void SET_VEHICLE_IS_STOLEN(Vehicle vehicle, BOOL isStolen) { invoke<Void>(0x67B2C79AA7FF5738, vehicle, isStolen); }
}
namespace DECORATOR {
    static void DECOR_SET_INT(Entity entity, char* propertyName, int value) { invoke<Void>(0x0CE3AA5E1CA19E10, entity, propertyName, value); }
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

    STREAMING::REQUEST_MODEL(vehHash);
    int timeout = 0;
    while (!STREAMING::HAS_MODEL_LOADED(vehHash) && timeout < 120) {
        WAIT(10);
        timeout++;
    }

    // Agar modeli saraky (baller6 yan poldorado) la washanakay toda nabu, yadagaka bakar dahenet
    if (!STREAMING::HAS_MODEL_LOADED(vehHash)) {
        vehHash = GAMEPLAY::GET_HASH_KEY((char*)car.fallbackModel.c_str());
        STREAMING::REQUEST_MODEL(vehHash);
        timeout = 0;
        while (!STREAMING::HAS_MODEL_LOADED(vehHash) && timeout < 120) {
            WAIT(10);
            timeout++;
        }
    }

    if (!STREAMING::HAS_MODEL_LOADED(vehHash)) {
        ShowNotification("~r~Model load nabu!");
        return;
    }

    if (lastSpawnedCar != 0 && ENTITY::DOES_ENTITY_EXIST(lastSpawnedCar)) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(lastSpawnedCar, true, true);
        VEHICLE::DELETE_VEHICLE(&lastSpawnedCar);
    }

    if (getGlobalPtr(4540731) != nullptr) *getGlobalPtr(4540731) = 1;
    if (getGlobalPtr(4268340) != nullptr) *getGlobalPtr(4268340) = 1;

    Ped playerPed = PLAYER::PLAYER_PED_ID();
    Vector3 pos = ENTITY::GET_ENTITY_COORDS(playerPed, true);

    Vehicle veh = VEHICLE::CREATE_VEHICLE(vehHash, pos.x, pos.y, pos.z, 90.0f, true, false);
    if (!ENTITY::DOES_ENTITY_EXIST(veh)) {
        veh = VEHICLE::CREATE_VEHICLE(vehHash, pos.x, pos.y, pos.z, 90.0f, false, false);
        if (ENTITY::DOES_ENTITY_EXIST(veh)) {
            NETWORK::NETWORK_REGISTER_ENTITY_AS_NETWORKED(veh);
        }
    }

    if (ENTITY::DOES_ENTITY_EXIST(veh)) {
        lastSpawnedCar = veh;
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, true, true);

        int netId = NETWORK::VEH_TO_NET(veh);
        NETWORK::SET_NETWORK_ID_EXISTS_ON_ALL_MACHINES(netId, true);

        DECORATOR::DECOR_SET_INT(veh, "MPBitset", 0);
        VEHICLE::SET_VEHICLE_IS_STOLEN(veh, false);
        VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(veh);

        if (car.isVIP) {
            VEHICLE::SET_VEHICLE_COLOURS(veh, 12, 12);
            VEHICLE::SET_VEHICLE_WINDOW_TINT(veh, 1);
        }

        PED::SET_PED_INTO_VEHICLE(playerPed, veh, -1);
        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(vehHash);
        ShowNotification("~g~Sayaray Police bo Online amadaya!");
    } else {
        ShowNotification("~r~Kisha haya la Spawn!");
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

    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.032f, 0.056f, 250, 190, 0, 255);
    GRAPHICS::DRAW_RECT(menuX, topY + (stripeH * 1.5f), 0.042f, 0.032f, 250, 190, 0, 255);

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

    DrawText2D("[Up/Down] Jula | [A / Sprint] Dagrtin | [X / Jump] Daxstn", menuX, topY + (stripeH * 3.0f) + 0.005f, 0.34f, 255, 255, 255, 255);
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
            CONTROLS::DISABLE_CONTROL_ACTION(2, 21, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 22, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 176, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 177, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 201, true);
            CONTROLS::DISABLE_CONTROL_ACTION(2, 202, true);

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
                (GetAsyncKeyState(VK_SPACE) & 1) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 201) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 176) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 21) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 201) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 176) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 21)) {
                AUDIO::PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET", 1);
                SpawnSelectedCar(policeCars[selectedIndex]);
                menuOpen = false;
            }

            if ((GetAsyncKeyState(0x08) & 1) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 202) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 177) ||
                CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 22) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 202) ||
                CONTROLS::IS_CONTROL_JUST_PRESSED(2, 177) ||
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
