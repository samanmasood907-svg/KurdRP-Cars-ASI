#include <windows.h>
#include <winhttp.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "user32.lib")

using Hash = DWORD;
using Entity = int;
using Ped = int;
using Vehicle = int;
using Blip = int;

struct Vector3 {
    alignas(8) float x;
    alignas(8) float y;
    alignas(8) float z;
};

extern "C" {
    __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    __declspec(dllimport) void scriptUnregister(HMODULE module);
    __declspec(dllimport) void scriptWait(DWORD time);
    __declspec(dllimport) void nativeInit(UINT64 hash);
    __declspec(dllimport) void nativePush64(UINT64 val);
    __declspec(dllimport) PUINT64 nativeCall();
}

static inline void WAIT(DWORD ms) { scriptWait(ms); }

template <typename T>
static inline void PushArg(T v) {
    UINT64 raw = 0;
    std::memcpy(&raw, &v, sizeof(T) <= sizeof(UINT64) ? sizeof(T) : sizeof(UINT64));
    nativePush64(raw);
}

template <typename R, typename... Args>
static inline R Invoke(UINT64 hash, Args... args) {
    nativeInit(hash);
    (PushArg(args), ...);
    PUINT64 res = nativeCall();
    R out{};
    if (res) std::memcpy(&out, res, sizeof(R));
    return out;
}

template <typename... Args>
static inline void InvokeVoid(UINT64 hash, Args... args) {
    nativeInit(hash);
    (PushArg(args), ...);
    nativeCall();
}
namespace UI {
    inline void _SET_NOTIFICATION_TEXT_ENTRY(const char* t) { InvokeVoid(0x202709F4C58A0424ULL, t); }
    inline void _ADD_TEXT_COMPONENT_STRING(const char* s) { InvokeVoid(0x6C188BE134E074AAULL, s); }
    inline int _DRAW_NOTIFICATION(bool blink, bool p1) { return Invoke<int>(0x2ED7843F8F801023ULL, (int)blink, (int)p1); }
    inline void SET_TEXT_FONT(int font) { InvokeVoid(0x66E0276CC5F6B9DAULL, font); }
    inline void SET_TEXT_SCALE(float sx, float sy) { InvokeVoid(0x07C837F9A01C34C9ULL, sx, sy); }
    inline void SET_TEXT_COLOUR(int r, int g, int b, int a) { InvokeVoid(0xBE6B23FFA53FB442ULL, r, g, b, a); }
    inline void SET_TEXT_OUTLINE() { InvokeVoid(0x2513DFB0FB8400FEULL); }
    inline void _SET_TEXT_ENTRY(const char* t) { InvokeVoid(0x25FBB336DF1804CBULL, t); }
    inline void _DRAW_TEXT(float x, float y) { InvokeVoid(0xCD015E5BB0D96A57ULL, x, y); }
    inline Blip ADD_BLIP_FOR_COORD(float x, float y, float z) { return Invoke<Blip>(0x5A039BB0BCA604B6ULL, x, y, z); }
    inline void SET_BLIP_SPRITE(Blip b, int sprite) { InvokeVoid(0xDF735600A4696DAFULL, b, sprite); }
    inline void SET_BLIP_COLOUR(Blip b, int colour) { InvokeVoid(0x03D7FB09E75D6B7EULL, b, colour); }
    inline void SET_BLIP_AS_SHORT_RANGE(Blip b, bool v) { InvokeVoid(0xBE8BE4FE60E27B72ULL, b, (int)v); }
    inline void BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const char* t) { InvokeVoid(0xF9113A30DE5C6670ULL, t); }
    inline void END_TEXT_COMMAND_SET_BLIP_NAME(Blip b) { InvokeVoid(0xBC38B49BCB83BC9BULL, b); }
}

namespace GRAPHICS {
    inline void DRAW_RECT(float x, float y, float w, float h, int r, int g, int b, int a) {
        InvokeVoid(0x3A618A217E5154F0ULL, x, y, w, h, r, g, b, a);
    }
    inline void DRAW_MARKER(int type, float x, float y, float z,
                            float dx, float dy, float dz,
                            float rx, float ry, float rz,
                            float sx, float sy, float sz,
                            int r, int g, int b, int a,
                            bool bob, bool faceCam, int p19, bool rotate) {
        InvokeVoid(0x28477EC23D892089ULL, type, x, y, z, dx, dy, dz, rx, ry, rz,
                   sx, sy, sz, r, g, b, a, (int)bob, (int)faceCam, p19, (int)rotate, 0, 0, 0);
    }
}

namespace PAD {
    inline bool IS_CONTROL_JUST_PRESSED(int padIndex, int control) {
        return Invoke<int>(0x580417101DDB492FULL, padIndex, control) != 0;
    }
}

namespace GAMEPLAY {
    inline Hash GET_HASH_KEY(const char* s) { return Invoke<Hash>(0xD24D37CC275948CCULL, s); }
}

namespace STATS {
    inline bool STAT_GET_INT(Hash statHash, int* outVal, int p2) { return Invoke<int>(0x767FBC2AC802EF3DULL, statHash, outVal, p2) != 0; }
    inline bool STAT_SET_INT(Hash statHash, int val, bool save) { return Invoke<int>(0xB3271D7AB655B441ULL, statHash, val, (int)save) != 0; }
}

namespace PLAYER {
    inline Ped PLAYER_PED_ID() { return Invoke<Ped>(0xD80958FC74E988A6ULL); }
}

namespace PED {
    inline bool IS_PED_IN_VEHICLE(Ped ped, Vehicle veh, bool atGetIn) { return Invoke<int>(0xA3EE4A07279BB9DBULL, ped, veh, (int)atGetIn) != 0; }
    inline bool IS_PED_IN_ANY_VEHICLE(Ped ped, bool atGetIn) { return Invoke<int>(0x997ABD671D25CA0BULL, ped, (int)atGetIn) != 0; }
    inline Vehicle GET_VEHICLE_PED_IS_IN(Ped ped, bool last) { return Invoke<Vehicle>(0x9A9112A0FE9A4713ULL, ped, (int)last); }
    inline void SET_PED_INTO_VEHICLE(Ped ped, Vehicle veh, int seat) { InvokeVoid(0xF75B0D629E1C063DULL, ped, veh, seat); }
}

namespace TASK {
    inline void TASK_LEAVE_VEHICLE(Ped ped, Vehicle veh, int flags) { InvokeVoid(0xD3DBCE61A490BE02ULL, ped, veh, flags); }
}

namespace ENTITY {
    inline bool DOES_ENTITY_EXIST(Entity e) { return Invoke<int>(0x7239B21A38F536BAULL, e) != 0; }
    inline Hash GET_ENTITY_MODEL(Entity e) { return Invoke<Hash>(0x9F47B058362C84B5ULL, e); }
    inline Vector3 GET_ENTITY_COORDS(Entity e, bool alive) { return Invoke<Vector3>(0x3FEF770D40960D5AULL, e, (int)alive); }
    inline float GET_ENTITY_HEADING(Entity e) { return Invoke<float>(0xE83D4F9BA2A38914ULL, e); }
    inline void SET_ENTITY_AS_MISSION_ENTITY(Entity e, bool p1, bool p2) { InvokeVoid(0xAD738C3085FE7E11ULL, e, (int)p1, (int)p2); }
}

namespace STREAMING {
    inline void REQUEST_MODEL(Hash h) { InvokeVoid(0x963D27A58DF860ACULL, h); }
    inline bool HAS_MODEL_LOADED(Hash h) { return Invoke<int>(0x98A4EB5D89A0C952ULL, h) != 0; }
    inline void SET_MODEL_AS_NO_LONGER_NEEDED(Hash h) { InvokeVoid(0xE532F5D78798DAABULL, h); }
}

namespace VEHICLE {
    inline Vehicle CREATE_VEHICLE(Hash h, float x, float y, float z, float heading, bool isNet, bool netMission) {
        return Invoke<Vehicle>(0xAF35D0D2583051B0ULL, h, x, y, z, heading, (int)isNet, (int)netMission);
    }
    inline void DELETE_VEHICLE(Vehicle* veh) { InvokeVoid(0xEA386986E786A54FULL, veh); }
    inline Vehicle GET_CLOSEST_VEHICLE(float x, float y, float z, float radius, Hash modelHash, int flags) {
        return Invoke<Vehicle>(0xF73EB622C4F1689BULL, x, y, z, radius, modelHash, flags);
    }
    inline float GET_VEHICLE_MODEL_ESTIMATED_MAX_SPEED(Hash h) { return Invoke<float>(0x53AF99BAA671CA47ULL, h); }
    inline float GET_VEHICLE_MODEL_ACCELERATION(Hash h) { return Invoke<float>(0x8C044C5C84505B6AULL, h); }
    inline float GET_VEHICLE_MODEL_MAX_BRAKING(Hash h) { return Invoke<float>(0xDC53FD41B4ED944CULL, h); }
    inline float GET_VEHICLE_MODEL_MAX_TRACTION(Hash h) { return Invoke<float>(0x539DE94D44FDFD0DULL, h); }
}
struct VehicleCatalogItem {
    const char* modelName;
    const char* displayName;
    int basePrice;
};

static const VehicleCatalogItem kCatalog[] = {
    {"blista", "Blista (Compact)", 15000},
    {"brioso", "Brioso R/A (Compact)", 18000},
    {"issi2", "Issi (Compact)", 16000},
    {"panto", "Panto (Compact)", 12000},
    {"asea", "Asea (Sedan)", 14000},
    {"asterope", "Asterope (Sedan)", 17000},
    {"fugitive", "Fugitive (Sedan)", 22000},
    {"kuruma", "Kuruma (Sedan)", 45000},
    {"schafter2", "Schafter (Sedan)", 35000},
    {"tailgater", "Tailgater (Sedan)", 32000},
    {"exemplar", "Exemplar (Coupe)", 55000},
    {"felon", "Felon (Coupe)", 42000},
    {"sentinel", "Sentinel (Coupe)", 38000},
    {"zion", "Zion (Coupe)", 36000},
    {"buccaneer", "Buccaneer (Muscle)", 24000},
    {"dominator", "Dominator (Muscle)", 30000},
    {"dukes", "Dukes (Muscle)", 28000},
    {"gauntlet", "Gauntlet (Muscle)", 29000},
    {"sabregt", "Sabre Turbo (Muscle)", 26000},
    {"baller", "Baller (SUV)", 48000},
    {"cavalcade", "Cavalcade (SUV)", 40000},
    {"dubsta", "Dubsta (SUV)", 44000},
    {"granger", "Granger (SUV)", 34000},
    {"huntley", "Huntley S (SUV)", 52000},
    {"bfinjection", "BF Injection (Offroad)", 20000},
    {"bifta", "Bifta (Offroad)", 25000},
    {"kamacho", "Kamacho (Offroad)", 60000},
    {"sandking", "Sandking XL (Offroad)", 33000},
    {"banshee", "Banshee (Sports)", 75000},
    {"carbonizzare", "Carbonizzare (Sports)", 85000},
    {"comet2", "Comet (Sports)", 72000},
    {"coquette", "Coquette (Sports)", 78000},
    {"elegy2", "Elegy RH8 (Sports)", 68000},
    {"feltzer2", "Feltzer (Sports)", 74000},
    {"jester", "Jester (Sports)", 82000},
    {"massacro", "Massacro (Sports)", 88000},
    {"ninef", "9F (Sports)", 80000},
    {"sultan", "Sultan (Sports)", 46000},
    {"adder", "Adder (Super)", 180000},
    {"bullet", "Bullet (Super)", 120000},
    {"cheetah", "Cheetah (Super)", 145000},
    {"entityxf", "Entity XF (Super)", 160000},
    {"infernus", "Infernus (Super)", 130000},
    {"osiris", "Osiris (Super)", 190000},
    {"t20", "T20 (Super)", 200000},
    {"turismor", "Turismo R (Super)", 150000},
    {"vacca", "Vacca (Super)", 125000},
    {"zentorno", "Zentorno (Super)", 170000},
    {"akuma", "Akuma (Bike)", 14000},
    {"bati", "Bati 801 (Bike)", 22000},
    {"hakuchou", "Hakuchou (Bike)", 32000},
    {"sanchez", "Sanchez (Bike)", 11000},
    {"bison", "Bison (Pickup)", 27000},
    {"rumpo", "Rumpo (Van)", 19000},
    {"speedo", "Speedo (Van)", 18000}
};

static const int kCatalogCount = (int)(sizeof(kCatalog) / sizeof(kCatalog[0]));
struct OwnedCar {
    int catalogIndex;
    int price;
};

struct MarketEntry {
    std::string listingId;
    int catalogIndex;
    int price;
    std::string sellerId;
};

struct ActiveSpawn {
    Vehicle handle = 0;
    int catalogIndex = -1;
    Hash modelHash = 0;
};

enum MenuMode {
    MENU_NONE = 0,
    MENU_GARAGE,
    MENU_PARKING,
    MENU_BAZAR_HOME,
    MENU_BAZAR_BUY,
    MENU_BAZAR_SELL
};

static const char* kAccountFile = "kurdrp_account.txt";
static const char* kOwnedFile   = "kurdrp_owned_v2.txt";

static const wchar_t* kBazarApiHost = L"example.com";
static const wchar_t* kBazarApiPath = L"/market";
static const INTERNET_PORT kBazarApiPort = INTERNET_DEFAULT_HTTPS_PORT;

static const Vector3 kGarageSpot  = {-44.0f, -1097.0f, 26.4f};
static const Vector3 kParkingSpot = {-36.0f, -1092.0f, 26.4f};
static const Vector3 kBazarSpot   = {-28.0f, -1087.0f, 26.4f};

static std::string g_accountId;
static std::vector<OwnedCar> g_owned;
static std::vector<MarketEntry> g_market;
static std::vector<ActiveSpawn> g_spawned;

static MenuMode g_menu = MENU_NONE;
static int g_sel = 0;
static int g_sellAskPrice = 0;
static ULONGLONG g_lastMarketSyncMs = 0;
static ULONGLONG g_lastPayoutCheckMs = 0;
static ULONGLONG g_lastKeyMs = 0;

static void Notify(const char* text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(text);
    UI::_DRAW_NOTIFICATION(false, false);
}

static void DrawText2D(const char* text, float x, float y, float scale, int r, int g, int b, int a) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(text);
    UI::_DRAW_TEXT(x, y);
}

static bool AcceptPressed() {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastKeyMs < 160) return false;
    if (PAD::IS_CONTROL_JUST_PRESSED(0, 21) ||
        (GetAsyncKeyState(VK_RETURN) & 0x8000) ||
        (GetAsyncKeyState('E') & 0x8000)) {
        g_lastKeyMs = now;
        return true;
    }
    return false;
}

static bool ClosePressed() {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastKeyMs < 160) return false;
    if (PAD::IS_CONTROL_JUST_PRESSED(0, 22) ||
        (GetAsyncKeyState(VK_BACK) & 0x8000)) {
        g_lastKeyMs = now;
        return true;
    }
    return false;
}

static bool NavPressed(int controlId, int vk) {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastKeyMs < 150) return false;
    if (PAD::IS_CONTROL_JUST_PRESSED(0, controlId) ||
        (GetAsyncKeyState(vk) & 0x8000)) {
        g_lastKeyMs = now;
        return true;
    }
    return false;
}

static bool KeyPressed(int vk) {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastKeyMs < 160) return false;
    if (GetAsyncKeyState(vk) & 0x8000) {
        g_lastKeyMs = now;
        return true;
    }
    return false;
}
static Hash ModelHashOf(int catalogIndex) {
    if (catalogIndex < 0 || catalogIndex >= kCatalogCount) return 0;
    return GAMEPLAY::GET_HASH_KEY(kCatalog[catalogIndex].modelName);
}

static int MinPriceFor(int catalogIndex) {
    int base = kCatalog[catalogIndex].basePrice;
    int minP = (base * 5000) / 22000;
    return (minP < 1000) ? 1000 : minP;
}

static int MaxPriceFor(int catalogIndex) {
    int base = kCatalog[catalogIndex].basePrice;
    return (base * 33000) / 22000;
}

static Hash CashStatHash() {
    int mpChar = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("MPPLY_LAST_MP_CHAR"), &mpChar, -1);
    if (mpChar < 0 || mpChar > 1) mpChar = 0;
    char statName[32];
    std::snprintf(statName, sizeof(statName), "MP%d_WALLET_BALANCE", mpChar);
    return GAMEPLAY::GET_HASH_KEY(statName);
}

static int GetPlayerCash() {
    int cash = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH"), &cash, -1);
    return cash;
}

static void SetPlayerCash(int newCash) {
    if (newCash < 0) newCash = 0;
    STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH"), newCash, true);
    STATS::STAT_SET_INT(CashStatHash(), newCash, true);
}

static void AddPlayerCash(int delta) {
    long long updated = (long long)GetPlayerCash() + (long long)delta;
    if (updated < 0) updated = 0;
    if (updated > 2147483000LL) updated = 2147483000LL;
    SetPlayerCash((int)updated);
}

static void EnsureAccountId() {
    std::ifstream in(kAccountFile);
    if (in && std::getline(in, g_accountId)) {
        while (!g_accountId.empty() && (g_accountId.back() == '\r' || g_accountId.back() == '\n')) {
            g_accountId.pop_back();
        }
        if (!g_accountId.empty()) return;
    }
    char buf[64];
    std::snprintf(buf, sizeof(buf), "ACC_%lu_%lu",
                  (unsigned long)GetCurrentProcessId(),
                  (unsigned long)GetTickCount64());
    g_accountId = buf;
    std::ofstream out(kAccountFile, std::ios::trunc);
    out << g_accountId << "\n";
}

static std::string MakeUniqueListingId(int catalogIndex) {
    static unsigned long seq = 0;
    ++seq;
    char buf[96];
    std::snprintf(buf, sizeof(buf), "LST_%s_%d_%lu_%lu",
                  g_accountId.c_str(), catalogIndex,
                  (unsigned long)GetTickCount64(), seq);
    return std::string(buf);
}

static void SaveOwned() {
    std::string tmp = std::string(kOwnedFile) + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        for (const auto& c : g_owned) {
            out << c.catalogIndex << "|" << c.price << "\n";
        }
    }
    MoveFileExA(tmp.c_str(), kOwnedFile, MOVEFILE_REPLACE_EXISTING);
}

static void LoadOwned() {
    g_owned.clear();
    std::ifstream in(kOwnedFile);
    std::string line;
    while (std::getline(in, line)) {
        int idx = -1, price = 0;
        if (std::sscanf(line.c_str(), "%d|%d", &idx, &price) == 2 &&
            idx >= 0 && idx < kCatalogCount) {
            g_owned.push_back({idx, price});
        }
    }
}

static std::string HttpRequest(const wchar_t* method,
                               const std::wstring& path,
                               const std::string& body) {
    std::string response;
    HINTERNET hSession = WinHttpOpen(L"KurdRP-Bazar/1.0",
                                     WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                     WINHTTP_NO_PROXY_NAME,
                                     WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return response;

    HINTERNET hConnect = WinHttpConnect(hSession, kBazarApiHost, kBazarApiPort, 0);
    if (hConnect) {
        HINTERNET hRequest = WinHttpOpenRequest(hConnect, method, path.c_str(),
                                                NULL, WINHTTP_NO_REFERER,
                                                WINHTTP_DEFAULT_ACCEPT_TYPES,
                                                WINHTTP_FLAG_SECURE);
        if (hRequest) {
            const wchar_t* headers = L"Content-Type: text/plain; charset=utf-8\r\n";
            BOOL sent = WinHttpSendRequest(
                hRequest, headers, (DWORD)-1,
                body.empty() ? WINHTTP_NO_REQUEST_DATA : (LPVOID)body.data(),
                (DWORD)body.size(), (DWORD)body.size(), 0);
            if (sent && WinHttpReceiveResponse(hRequest, NULL)) {
                DWORD avail = 0;
                while (WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0) {
                    std::string chunk(avail, '\0');
                    DWORD read = 0;
                    if (WinHttpReadData(hRequest, &chunk[0], avail, &read) && read > 0) {
                        response.append(chunk.data(), read);
                    }
                }
            }
            WinHttpCloseHandle(hRequest);
        }
        WinHttpCloseHandle(hConnect);
    }
    WinHttpCloseHandle(hSession);
    return response;
}
static void RefreshGlobalMarket(bool forceNow) {
    ULONGLONG now = GetTickCount64();
    if (!forceNow && (now - g_lastMarketSyncMs < 1500)) return;
    g_lastMarketSyncMs = now;

    std::string raw = HttpRequest(L"GET", std::wstring(kBazarApiPath) + L"/listings", "");
    std::vector<MarketEntry> items;
    std::size_t start = 0;
    while (start < raw.size()) {
        std::size_t end = raw.find('\n', start);
        std::string line = (end == std::string::npos) ? raw.substr(start) : raw.substr(start, end - start);
        start = (end == std::string::npos) ? raw.size() : end + 1;

        std::size_t p1 = line.find('|');
        if (p1 == std::string::npos) continue;
        std::size_t p2 = line.find('|', p1 + 1);
        if (p2 == std::string::npos) continue;
        std::size_t p3 = line.find('|', p2 + 1);
        if (p3 == std::string::npos) continue;

        MarketEntry m;
        m.listingId = line.substr(0, p1);
        m.catalogIndex = std::atoi(line.substr(p1 + 1, p2 - p1 - 1).c_str());
        m.price = std::atoi(line.substr(p2 + 1, p3 - p2 - 1).c_str());
        m.sellerId = line.substr(p3 + 1);
        while (!m.sellerId.empty() && (m.sellerId.back() == '\r' || m.sellerId.back() == '\n')) {
            m.sellerId.pop_back();
        }
        if (!m.listingId.empty() && m.catalogIndex >= 0 && m.catalogIndex < kCatalogCount && !m.sellerId.empty()) {
            items.push_back(m);
        }
    }
    g_market = std::move(items);
}

static int CountOwnedOfModel(int catalogIndex) {
    int count = 0;
    for (const auto& c : g_owned) {
        if (c.catalogIndex == catalogIndex) ++count;
    }
    return count;
}

static int CountSpawnedOfModel(int catalogIndex) {
    int count = 0;
    for (auto it = g_spawned.begin(); it != g_spawned.end(); ) {
        if (it->handle == 0 || !ENTITY::DOES_ENTITY_EXIST(it->handle)) {
            it = g_spawned.erase(it);
            continue;
        }
        if (it->catalogIndex == catalogIndex) ++count;
        ++it;
    }
    return count;
}

static void ForceDeleteVehicle(Vehicle veh) {
    if (veh == 0 || !ENTITY::DOES_ENTITY_EXIST(veh)) return;
    Ped ped = PLAYER::PLAYER_PED_ID();
    if (PED::IS_PED_IN_VEHICLE(ped, veh, false)) {
        TASK::TASK_LEAVE_VEHICLE(ped, veh, 16);
        WAIT(50);
    }
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, true, true);
    VEHICLE::DELETE_VEHICLE(&veh);
}

static void RemoveListedVehicleFromWorld(int catalogIndex) {
    Hash targetHash = ModelHashOf(catalogIndex);
    int remainingOwned = CountOwnedOfModel(catalogIndex);

    for (auto it = g_spawned.begin(); it != g_spawned.end(); ) {
        if (it->handle == 0 || !ENTITY::DOES_ENTITY_EXIST(it->handle)) {
            it = g_spawned.erase(it);
            continue;
        }
        if (it->catalogIndex == catalogIndex) {
            ForceDeleteVehicle(it->handle);
            it = g_spawned.erase(it);
            if (remainingOwned <= 0 || CountSpawnedOfModel(catalogIndex) <= remainingOwned) {
                return;
            }
            continue;
        }
        ++it;
    }

    Ped ped = PLAYER::PLAYER_PED_ID();
    if (PED::IS_PED_IN_ANY_VEHICLE(ped, false)) {
        Vehicle cur = PED::GET_VEHICLE_PED_IS_IN(ped, false);
        if (cur != 0 && ENTITY::GET_ENTITY_MODEL(cur) == targetHash) {
            ForceDeleteVehicle(cur);
            return;
        }
    }

    Vector3 pos = ENTITY::GET_ENTITY_COORDS(ped, true);
    Vehicle nearVeh = VEHICLE::GET_CLOSEST_VEHICLE(pos.x, pos.y, pos.z, 120.0f, targetHash, 70);
    if (nearVeh != 0 && ENTITY::DOES_ENTITY_EXIST(nearVeh)) {
        ForceDeleteVehicle(nearVeh);
    }
}

static bool SpawnFromParking(int ownedSlot) {
    LoadOwned();
    if (ownedSlot < 0 || ownedSlot >= (int)g_owned.size()) return false;
    int catIdx = g_owned[ownedSlot].catalogIndex;
    if (CountSpawnedOfModel(catIdx) >= CountOwnedOfModel(catIdx)) return false;

    Hash hash = ModelHashOf(catIdx);
    STREAMING::REQUEST_MODEL(hash);
    int tries = 0;
    while (!STREAMING::HAS_MODEL_LOADED(hash) && tries < 100) {
        WAIT(10);
        ++tries;
    }
    if (!STREAMING::HAS_MODEL_LOADED(hash)) {
        Notify("~r~[CAR] ~w~Model load nabu, dubara bka!");
        return false;
    }

    Ped ped = PLAYER::PLAYER_PED_ID();
    Vector3 pos = ENTITY::GET_ENTITY_COORDS(ped, true);
    float heading = ENTITY::GET_ENTITY_HEADING(ped);
    Vehicle veh = VEHICLE::CREATE_VEHICLE(hash, pos.x, pos.y, pos.z + 0.5f, heading, true, false);
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(hash);
    if (veh != 0) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, true, true);
        PED::SET_PED_INTO_VEHICLE(ped, veh, -1);
        g_spawned.push_back({veh, catIdx, hash});
        Notify("~b~[PARKING] ~w~Sayarakat yakjar spawn kra!");
        return true;
    }
    return false;
}
static bool OneState_ListCar(int ownedSlot, int askPrice) {
    LoadOwned();
    if (ownedSlot < 0 || ownedSlot >= (int)g_owned.size()) return false;

    int catIdx = g_owned[ownedSlot].catalogIndex;
    int minP = MinPriceFor(catIdx);
    int maxP = MaxPriceFor(catIdx);
    if (askPrice < minP) askPrice = minP;
    if (askPrice > maxP) askPrice = maxP;

    std::string id = MakeUniqueListingId(catIdx);
    std::string payload = id + "|" + std::to_string(catIdx) + "|" +
                          std::to_string(askPrice) + "|" + g_accountId + "\n";

    std::string res = HttpRequest(L"POST", std::wstring(kBazarApiPath) + L"/list", payload);
    if (res.find("OK") != 0) return false;

    g_owned.erase(g_owned.begin() + ownedSlot);
    SaveOwned();
    RemoveListedVehicleFromWorld(catIdx);
    RefreshGlobalMarket(true);
    Notify("~g~[ONLINE BAZAR] ~w~Sayarakat danra bo froshtn, la account-akat labra!");
    return true;
}

static bool OneState_BuyOrCancel(const MarketEntry& entry) {
    LoadOwned();
    std::string body = entry.listingId + "|" + g_accountId + "\n";

    if (entry.sellerId == g_accountId) {
        std::string res = HttpRequest(L"POST", std::wstring(kBazarApiPath) + L"/cancel", body);
        if (res.find("OK") != 0) return false;
        g_owned.push_back({entry.catalogIndex, entry.price});
        SaveOwned();
        RefreshGlobalMarket(true);
        Notify("~g~[ONLINE BAZAR] ~w~Pashgaz buitawa, sayarakay to garayawa account-akat!");
        return true;
    }

    if (GetPlayerCash() < entry.price) {
        Notify("~r~[ONLINE BAZAR] ~w~Paray girfant tawaw niya!");
        return false;
    }

    std::string res = HttpRequest(L"POST", std::wstring(kBazarApiPath) + L"/buy", body);
    if (res.find("OK") != 0) {
        RefreshGlobalMarket(true);
        return false;
    }

    AddPlayerCash(-entry.price);
    g_owned.push_back({entry.catalogIndex, entry.price});
    SaveOwned();
    RefreshGlobalMarket(true);
    Notify("~g~[ONLINE BAZAR] ~w~Sayarakat kri, la account-akat xazn bu!");
    return true;
}

static void OneState_ClaimPayouts() {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastPayoutCheckMs < 1500) return;
    g_lastPayoutCheckMs = now;

    std::string res = HttpRequest(L"POST", std::wstring(kBazarApiPath) + L"/claim", g_accountId + "\n");
    int total = std::atoi(res.c_str());
    if (total > 0) {
        AddPlayerCash(total);
        char msg[128];
        std::snprintf(msg, sizeof(msg), "~g~[ONLINE BAZAR] ~w~+$%d hatwa sar cash-akat!", total);
        Notify(msg);
    }
}

static float DistSq(const Vector3& a, const Vector3& b) {
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

static void CreateMapBlip(const Vector3& p, int sprite, int color, const char* label) {
    Blip b = UI::ADD_BLIP_FOR_COORD(p.x, p.y, p.z);
    UI::SET_BLIP_SPRITE(b, sprite);
    UI::SET_BLIP_COLOUR(b, color);
    UI::SET_BLIP_AS_SHORT_RANGE(b, false);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(label);
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(b);
}

static void DrawStatsCard(int catIdx) {
    if (catIdx < 0 || catIdx >= kCatalogCount) return;
    Hash h = ModelHashOf(catIdx);
    GRAPHICS::DRAW_RECT(0.76f, 0.34f, 0.24f, 0.22f, 12, 16, 22, 220);
    DrawText2D(kCatalog[catIdx].displayName, 0.65f, 0.25f, 0.34f, 255, 190, 60, 255);

    auto drawBar = [](const char* name, float ratio, float y) {
        if (ratio < 0.05f) ratio = 0.05f;
        if (ratio > 1.0f) ratio = 1.0f;
        DrawText2D(name, 0.65f, y, 0.28f, 220, 225, 235, 255);
        GRAPHICS::DRAW_RECT(0.79f, y + 0.012f, 0.14f, 0.012f, 45, 55, 70, 220);
        GRAPHICS::DRAW_RECT(0.72f + 0.07f * ratio, y + 0.012f, 0.14f * ratio, 0.012f, 65, 185, 255, 255);
    };
    drawBar("Top Speed", VEHICLE::GET_VEHICLE_MODEL_ESTIMATED_MAX_SPEED(h) / 55.0f, 0.295f);
    drawBar("Acceleration", VEHICLE::GET_VEHICLE_MODEL_ACCELERATION(h) / 0.45f, 0.330f);
    drawBar("Braking", VEHICLE::GET_VEHICLE_MODEL_MAX_BRAKING(h) / 1.4f, 0.365f);
    drawBar("Traction", VEHICLE::GET_VEHICLE_MODEL_MAX_TRACTION(h) / 3.0f, 0.400f);
}
static void RenderMenu() {
    if (g_menu == MENU_NONE) return;
    GRAPHICS::DRAW_RECT(0.42f, 0.45f, 0.38f, 0.42f, 10, 14, 20, 220);

    if (ClosePressed()) {
        g_menu = MENU_NONE;
        return;
    }

    char line[192];
    if (g_menu == MENU_GARAGE) {
        if (NavPressed(173, VK_DOWN)) g_sel = (g_sel + 1) % kCatalogCount;
        if (NavPressed(172, VK_UP)) g_sel = (g_sel + kCatalogCount - 1) % kCatalogCount;
        DrawText2D("GARAGE SAYARA (KRIN)", 0.24f, 0.26f, 0.38f, 80, 235, 120, 255);
        int start = (g_sel > 6) ? g_sel - 6 : 0;
        for (int i = 0; i < 8 && (start + i) < kCatalogCount; ++i) {
            int idx = start + i;
            std::snprintf(line, sizeof(line), "%s%s - $%d", (idx == g_sel ? "> " : "  "),
                          kCatalog[idx].displayName, kCatalog[idx].basePrice);
            DrawText2D(line, 0.24f, 0.31f + i * 0.03f, 0.30f, 240, 240, 240, 255);
        }
        std::snprintf(line, sizeof(line), "Cash: $%d | Min: $%d | Max: $%d",
                      GetPlayerCash(), MinPriceFor(g_sel), MaxPriceFor(g_sel));
        DrawText2D(line, 0.24f, 0.57f, 0.28f, 200, 220, 240, 255);
        DrawText2D("[A / ENTER] Krin | [X] Laydan", 0.24f, 0.61f, 0.28f, 180, 255, 180, 255);
        DrawStatsCard(g_sel);
        if (AcceptPressed()) {
            int price = kCatalog[g_sel].basePrice;
            if (GetPlayerCash() < price) {
                Notify("~r~[GARAGE] ~w~Paray girfant tawaw niya!");
            } else {
                AddPlayerCash(-price);
                g_owned.push_back({g_sel, price});
                SaveOwned();
                Notify("~g~[GARAGE] ~w~Sayarakat kri w la account-akat xazn bu!");
            }
        }
    } else if (g_menu == MENU_PARKING) {
        DrawText2D("PARKING (1x SPAWN)", 0.24f, 0.26f, 0.38f, 90, 180, 255, 255);
        if (g_owned.empty()) {
            DrawText2D("Hich sayarayaki amada niya.", 0.24f, 0.33f, 0.31f, 230, 230, 230, 255);
        } else {
            if (g_sel >= (int)g_owned.size()) g_sel = 0;
            if (NavPressed(173, VK_DOWN)) g_sel = (g_sel + 1) % (int)g_owned.size();
            if (NavPressed(172, VK_UP)) g_sel = (g_sel + (int)g_owned.size() - 1) % (int)g_owned.size();
            for (int i = 0; i < (int)g_owned.size() && i < 8; ++i) {
                std::snprintf(line, sizeof(line), "%s#%d %s", (i == g_sel ? "> " : "  "),
                              i + 1, kCatalog[g_owned[i].catalogIndex].displayName);
                DrawText2D(line, 0.24f, 0.31f + i * 0.03f, 0.30f, 240, 240, 240, 255);
            }
            DrawStatsCard(g_owned[g_sel].catalogIndex);
            if (AcceptPressed()) {
                SpawnFromParking(g_sel);
            }
        }
        DrawText2D("[DOWN] Gorin | [A/E] Spawn | [X] Laydan", 0.24f, 0.61f, 0.28f, 180, 220, 255, 255);
    } else if (g_menu == MENU_BAZAR_HOME) {
        if (NavPressed(173, VK_DOWN) || NavPressed(172, VK_UP)) g_sel = 1 - g_sel;
        DrawText2D("ONLINE BAZAR", 0.24f, 0.26f, 0.38f, 80, 235, 120, 255);
        DrawText2D(g_sel == 0 ? "> 1. KRIN (Sayaray Xalk)" : "  1. KRIN (Sayaray Xalk)", 0.24f, 0.33f, 0.32f, 255, 255, 255, 255);
        DrawText2D(g_sel == 1 ? "> 2. FROSHTN (Sayarakani Xot)" : "  2. FROSHTN (Sayarakani Xot)", 0.24f, 0.38f, 0.32f, 255, 255, 255, 255);
        DrawText2D("[A / ENTER] Krdnawa | [X] Laydan", 0.24f, 0.61f, 0.28f, 180, 255, 180, 255);
        if (AcceptPressed()) {
            g_menu = (g_sel == 0) ? MENU_BAZAR_BUY : MENU_BAZAR_SELL;
            g_sel = 0;
            g_sellAskPrice = g_owned.empty() ? 0 : kCatalog[g_owned[0].catalogIndex].basePrice;
            RefreshGlobalMarket(true);
        }
    } else if (g_menu == MENU_BAZAR_BUY) {
        DrawText2D("ONLINE BAZAR - [KRIN]", 0.24f, 0.26f, 0.38f, 80, 235, 120, 255);
        if (g_market.empty()) {
            DrawText2D("Hich sayarayak bo froshtn niya.", 0.24f, 0.33f, 0.31f, 230, 230, 230, 255);
        } else {
            if (g_sel >= (int)g_market.size()) g_sel = 0;
            if (NavPressed(173, VK_DOWN)) g_sel = (g_sel + 1) % (int)g_market.size();
            if (NavPressed(172, VK_UP)) g_sel = (g_sel + (int)g_market.size() - 1) % (int)g_market.size();
            for (int i = 0; i < (int)g_market.size() && i < 8; ++i) {
                const auto& m = g_market[i];
                const char* pfx = (i == g_sel) ? "> " : "  ";
                if (m.sellerId == g_accountId) {
                    std::snprintf(line, sizeof(line), "%s%s - $%d [Sayarakay To]",
                                  pfx, kCatalog[m.catalogIndex].displayName, m.price);
                } else {
                    std::snprintf(line, sizeof(line), "%s%s - $%d (%s)",
                                  pfx, kCatalog[m.catalogIndex].displayName, m.price, m.sellerId.c_str());
                }
                DrawText2D(line, 0.24f, 0.31f + i * 0.03f, 0.30f, 240, 240, 240, 255);
            }
            DrawStatsCard(g_market[g_sel].catalogIndex);
            if (AcceptPressed()) {
                OneState_BuyOrCancel(g_market[g_sel]);
            }
        }
        DrawText2D("[A/ENTER] Krin yan Garanaway Sayarakay To | [X] Laydan", 0.24f, 0.61f, 0.26f, 180, 255, 180, 255);
    } else if (g_menu == MENU_BAZAR_SELL) {
        DrawText2D("ONLINE BAZAR - [FROSHTN]", 0.24f, 0.26f, 0.38f, 80, 235, 120, 255);
        if (g_owned.empty()) {
            DrawText2D("Hich sayarayakt niya bo froshtn.", 0.24f, 0.33f, 0.31f, 230, 230, 230, 255);
        } else {
            if (g_sel >= (int)g_owned.size()) g_sel = 0;
            if (NavPressed(173, VK_DOWN)) {
                g_sel = (g_sel + 1) % (int)g_owned.size();
                g_sellAskPrice = kCatalog[g_owned[g_sel].catalogIndex].basePrice;
            }
            if (NavPressed(172, VK_UP)) {
                g_sel = (g_sel + (int)g_owned.size() - 1) % (int)g_owned.size();
                g_sellAskPrice = kCatalog[g_owned[g_sel].catalogIndex].basePrice;
            }
            int catIdx = g_owned[g_sel].catalogIndex;
            int minP = MinPriceFor(catIdx), maxP = MaxPriceFor(catIdx);
            if (g_sellAskPrice < minP || g_sellAskPrice > maxP) g_sellAskPrice = kCatalog[catIdx].basePrice;
            if (NavPressed(174, VK_LEFT))  g_sellAskPrice = (g_sellAskPrice - 1000 < minP) ? minP : g_sellAskPrice - 1000;
            if (NavPressed(175, VK_RIGHT)) g_sellAskPrice = (g_sellAskPrice + 1000 > maxP) ? maxP : g_sellAskPrice + 1000;

            std::snprintf(line, sizeof(line), "> #%d %s", g_sel + 1, kCatalog[catIdx].displayName);
            DrawText2D(line, 0.24f, 0.32f, 0.31f, 255, 255, 255, 255);
            std::snprintf(line, sizeof(line), "Nrx: $%d [Min $%d - Max $%d]", g_sellAskPrice, minP, maxP);
            DrawText2D(line, 0.24f, 0.53f, 0.29f, 210, 240, 210, 255);
            DrawStatsCard(catIdx);
            if (KeyPressed('F') || AcceptPressed()) {
                OneState_ListCar(g_sel, g_sellAskPrice);
            }
        }
        DrawText2D("[DOWN] Sayara | [LEFT/RIGHT] Nrx", 0.24f, 0.57f, 0.27f, 200, 220, 240, 255);
        DrawText2D("[F / A] Froshtn (1x) | [X] Laydan", 0.24f, 0.61f, 0.27f, 180, 255, 180, 255);
    }
}

void ScriptMain() {
    EnsureAccountId();
    LoadOwned();
    CreateMapBlip(kGarageSpot, 225, 2, "Garage Krin");
    CreateMapBlip(kParkingSpot, 357, 3, "PARKING (1x SPAWN)");
    CreateMapBlip(kBazarSpot, 523, 2, "Bazary Online (Min/Max)");
    RefreshGlobalMarket(true);

    while (true) {
        RefreshGlobalMarket(false);
        OneState_ClaimPayouts();

        GRAPHICS::DRAW_MARKER(1, kGarageSpot.x, kGarageSpot.y, kGarageSpot.z - 1.0f,
                              0, 0, 0, 0, 0, 0, 2.2f, 2.2f, 1.0f, 40, 220, 90, 140, false, false, 2, false);
        GRAPHICS::DRAW_MARKER(1, kParkingSpot.x, kParkingSpot.y, kParkingSpot.z - 1.0f,
                              0, 0, 0, 0, 0, 0, 2.2f, 2.2f, 1.0f, 40, 140, 255, 140, false, false, 2, false);
        GRAPHICS::DRAW_MARKER(1, kBazarSpot.x, kBazarSpot.y, kBazarSpot.z - 1.0f,
                              0, 0, 0, 0, 0, 0, 2.2f, 2.2f, 1.0f, 40, 235, 110, 150, false, false, 2, false);

        Vector3 p = ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), true);
        if (g_menu == MENU_NONE) {
            if (DistSq(p, kGarageSpot) < 9.0f) {
                DrawText2D("~g~[A / E]~w~ Garage Krini Sayara (FiveM View)", 0.35f, 0.85f, 0.34f, 255, 255, 255, 255);
                if (AcceptPressed()) { g_menu = MENU_GARAGE; g_sel = 0; }
            } else if (DistSq(p, kParkingSpot) < 9.0f) {
                DrawText2D("~b~[A / E]~w~ Parking (Sayarakani Xot)", 0.35f, 0.85f, 0.34f, 255, 255, 255, 255);
                if (AcceptPressed()) { LoadOwned(); g_menu = MENU_PARKING; g_sel = 0; }
            } else if (DistSq(p, kBazarSpot) < 9.0f) {
                DrawText2D("~g~[A / E]~w~ Krin/Froshtn | ~g~[RT / GAS]~w~ Froshtn", 0.35f, 0.85f, 0.34f, 255, 255, 255, 255);
                if (AcceptPressed()) { g_menu = MENU_BAZAR_HOME; g_sel = 0; }
            }
        }

        RenderMenu();
        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hInstance);
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
