#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

using Hash    = DWORD;
using Entity  = int;
using Ped     = int;
using Vehicle = int;

struct alignas(8) Vector3 {
    float x;
    DWORD _padX;
    float y;
    DWORD _padY;
    float z;
    DWORD _padZ;
};

extern "C" {
    __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    __declspec(dllimport) void scriptUnregister(HMODULE module);
    __declspec(dllimport) void scriptWait(DWORD time);
    __declspec(dllimport) void nativeInit(UINT64 hash);
    __declspec(dllimport) void nativePush64(UINT64 val);
    __declspec(dllimport) PUINT64 nativeCall();
}

template <typename T>
inline void NativePush(T value) {
    UINT64 raw = 0;
    static_assert(sizeof(T) <= sizeof(UINT64), "Native arg too large");
    std::memcpy(&raw, &value, sizeof(T));
    nativePush64(raw);
}

template <typename R, typename... Args>
inline R InvokeNative(UINT64 hash, Args... args) {
    nativeInit(hash);
    int expand[] = { 0, (NativePush(args), 0)... };
    (void)expand;
    PUINT64 res = nativeCall();
    if constexpr (std::is_void_v<R>) {
        return;
    } else {
        R out{};
        std::memcpy(&out, res, sizeof(R));
        return out;
    }
}

namespace CONTROLS {
    inline BOOL IS_CONTROL_JUST_PRESSED(int padIndex, int control) {
        return InvokeNative<BOOL>(0x580417101DDB492FULL, padIndex, control);
    }
    inline BOOL IS_CONTROL_PRESSED(int padIndex, int control) {
        return InvokeNative<BOOL>(0xF3A21BCD95725A4AULL, padIndex, control);
    }
}

namespace PLAYER {
    inline Ped PLAYER_PED_ID() { return InvokeNative<Ped>(0xD80958FC74E988A6ULL); }
}

namespace ENTITY {
    inline Vector3 GET_ENTITY_COORDS(Entity e, BOOL alive) {
        return InvokeNative<Vector3>(0x3FEF770D40960D5AULL, e, alive);
    }
    inline float GET_ENTITY_HEADING(Entity e) {
        return InvokeNative<float>(0xE83D4F9BA2A38914ULL, e);
    }
    inline Vector3 GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(Entity e, float x, float y, float z) {
        return InvokeNative<Vector3>(0x1899F328B0E12848ULL, e, x, y, z);
    }
    inline void SET_VEHICLE_AS_NO_LONGER_NEEDED(Vehicle* v) {
        InvokeNative<void>(0x629BFA74418D6239ULL, v);
    }
}

namespace PED {
    inline void SET_PED_INTO_VEHICLE(Ped ped, Vehicle veh, int seat) {
        InvokeNative<void>(0xF75B0D629E1C063DULL, ped, veh, seat);
    }
}

namespace VEHICLE {
    inline Vehicle CREATE_VEHICLE(Hash h, float x, float y, float z, float heading, BOOL net, BOOL mission) {
        return InvokeNative<Vehicle>(0xAF35D0D2583051B0ULL, h, x, y, z, heading, net, mission);
    }
    inline BOOL SET_VEHICLE_ON_GROUND_PROPERLY(Vehicle v) {
        return InvokeNative<BOOL>(0x49733E92263139D1ULL, v);
    }
}

namespace STREAMING {
    inline BOOL IS_MODEL_IN_CDIMAGE(Hash m) { return InvokeNative<BOOL>(0x35B9E0803292B641ULL, m); }
    inline BOOL IS_MODEL_A_VEHICLE(Hash m) { return InvokeNative<BOOL>(0x19AAC8F07BFEC53EULL, m); }
    inline void REQUEST_MODEL(Hash m) { InvokeNative<void>(0x963D27A58DF860ACULL, m); }
    inline BOOL HAS_MODEL_LOADED(Hash m) { return InvokeNative<BOOL>(0x98A4EB5D89A0C952ULL, m); }
    inline void SET_MODEL_AS_NO_LONGER_NEEDED(Hash m) { InvokeNative<void>(0xE532F5D78798DAABULL, m); }
}

namespace GAMEPLAY {
    inline Hash GET_HASH_KEY(char* s) { return InvokeNative<Hash>(0xD24D37CC275948CCULL, s); }
}

namespace STATS {
    inline BOOL STAT_GET_INT(Hash h, int* outVal, int p2) {
        return InvokeNative<BOOL>(0x767FBC2AC802EF3DULL, h, outVal, p2);
    }
    inline BOOL STAT_SET_INT(Hash h, int val, BOOL save) {
        return InvokeNative<BOOL>(0xB3271D7AB655B441ULL, h, val, save);
    }
}

namespace NETWORK {
    inline BOOL NETWORK_IS_SESSION_STARTED() { return InvokeNative<BOOL>(0x9DE624D2FC4B603FULL); }
}

namespace GRAPHICS {
    inline void DRAW_MARKER(int type, float px, float py, float pz, float dx, float dy, float dz,
                            float rx, float ry, float rz, float sx, float sy, float sz,
                            int r, int g, int b, int a, BOOL bob, BOOL face, int p19, BOOL rot,
                            char* txd, char* txn, BOOL drawOnEnts) {
        InvokeNative<void>(0x28477EC23D892089ULL, type, px, py, pz, dx, dy, dz,
                           rx, ry, rz, sx, sy, sz, r, g, b, a, bob, face, p19, rot, txd, txn, drawOnEnts);
    }
    inline void DRAW_RECT(float x, float y, float w, float h, int r, int g, int b, int a) {
        InvokeNative<void>(0x3A618A217E5154F0ULL, x, y, w, h, r, g, b, a);
    }
    inline void REQUEST_STREAMED_TEXTURE_DICT(char* txd, BOOL p1) {
        InvokeNative<void>(0xDFA2EF8E04127DD5ULL, txd, p1);
    }
    inline BOOL HAS_STREAMED_TEXTURE_DICT_LOADED(char* txd) {
        return InvokeNative<BOOL>(0x0145F696AAAAD2E4ULL, txd);
    }
    inline void DRAW_SPRITE(char* txd, char* txn, float x, float y, float w, float h,
                            float heading, int r, int g, int b, int a) {
        InvokeNative<void>(0xE7FFAE5EBF23D890ULL, txd, txn, x, y, w, h, heading, r, g, b, a);
    }
}

namespace UI {
    inline void _SET_NOTIFICATION_TEXT_ENTRY(char* type) {
        InvokeNative<void>(0x202709F4C58A0424ULL, type);
    }
    inline void ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(char* text) {
        InvokeNative<void>(0x6C188BE134E074AAULL, text);
    }
    inline int _DRAW_NOTIFICATION(BOOL blink, BOOL p1) {
        return InvokeNative<int>(0x2ED7843F8F801023ULL, blink, p1);
    }
    inline void BEGIN_TEXT_COMMAND_DISPLAY_HELP(char* type) {
        InvokeNative<void>(0x8509B634FBE7DA11ULL, type);
    }
    inline void END_TEXT_COMMAND_DISPLAY_HELP(int p0, BOOL loop, BOOL beep, int shape) {
        InvokeNative<void>(0x238FFE5C7B0498A6ULL, p0, loop, beep, shape);
    }
    inline void SET_TEXT_FONT(int font) { InvokeNative<void>(0x66E0276CC5F6B9DAULL, font); }
    inline void SET_TEXT_PROPORTIONAL(int p0) { InvokeNative<void>(0x038C1F517D7FDCF8ULL, p0); }
    inline void SET_TEXT_SCALE(float s1, float s2) { InvokeNative<void>(0x07C837F9A01C34C9ULL, s1, s2); }
    inline void SET_TEXT_COLOUR(int r, int g, int b, int a) {
        InvokeNative<void>(0xBE6B23FFA53FB442ULL, r, g, b, a);
    }
    inline void SET_TEXT_OUTLINE() { InvokeNative<void>(0x2513DFB0FB8400FEULL); }
    inline void BEGIN_TEXT_COMMAND_DISPLAY_TEXT(char* t) {
        InvokeNative<void>(0x25FBB336DF1804CBULL, t);
    }
    inline void END_TEXT_COMMAND_DISPLAY_TEXT(float x, float y) {
        InvokeNative<void>(0xCD015E5BB0D96A57ULL, x, y);
    }
}
namespace {

struct Vec3 {
    float x;
    float y;
    float z;
};

struct CarDef {
    const char* model;
    const char* label;
    const char* txd;
    int price;
    int minPrice;
    int maxPrice;
    float speed;
    float accel;
    float braking;
    float traction;
};

struct OwnedCar {
    uint64_t uid = 0;
    std::string model;
    std::string label;
};

struct MarketListing {
    uint64_t id = 0;
    std::string sellerAcc;
    std::string model;
    std::string label;
    int price = 0;
};

struct PayoutEntry {
    uint64_t id = 0;
    std::string targetAcc;
    int amount = 0;
};

enum class MenuMode {
    None,
    GarageShop,
    Parking,
    BazarRoot,
    BazarBuy,
    BazarSell
};

static Vec3 POS_GARAGE_SHOP  = { -33.7f, -1102.0f, 26.4f };
static Vec3 POS_ONLINE_BAZAR = { -45.2f, -1097.6f, 26.4f };
static Vec3 POS_PARKING      = { -56.8f, -1093.2f, 26.4f };

static const CarDef kCars[] = {
    { "blista",       "Blista (Compact)",        "sssa_default",  16000,  11000,  24000, 0.56f, 0.54f, 0.45f, 0.62f },
    { "brioso",       "Brioso R/A (Compact)",    "sssa_default",  22000,  15000,  33000, 0.60f, 0.62f, 0.48f, 0.66f },
    { "issi2",        "Issi (Compact)",          "sssa_default",  18000,  12000,  27000, 0.55f, 0.56f, 0.46f, 0.63f },
    { "panto",        "Panto (Compact)",         "sssa_default",  14000,   9000,  21000, 0.52f, 0.60f, 0.44f, 0.60f },
    { "asea",         "Asea (Sedan)",            "sssa_default",  15000,  10000,  23000, 0.54f, 0.50f, 0.42f, 0.60f },
    { "asterope",     "Asterope (Sedan)",        "sssa_default",  20000,  14000,  30000, 0.58f, 0.52f, 0.45f, 0.63f },
    { "fugitive",     "Fugitive (Sedan)",        "sssa_default",  26000,  18000,  39000, 0.64f, 0.58f, 0.50f, 0.66f },
    { "kuruma",       "Kuruma (Sedan)",          "sssa_default",  95000,  65000, 140000, 0.74f, 0.72f, 0.60f, 0.78f },
    { "schafter2",    "Schafter (Sedan)",        "sssa_default",  65000,  45000,  95000, 0.70f, 0.66f, 0.55f, 0.72f },
    { "tailgater",    "Tailgater (Sedan)",       "sssa_default",  55000,  38000,  82000, 0.68f, 0.64f, 0.54f, 0.71f },
    { "exemplar",     "Exemplar (Coupe)",        "lgm_default",  110000,  75000, 165000, 0.76f, 0.71f, 0.62f, 0.76f },
    { "felon",        "Felon (Coupe)",           "sssa_default",  75000,  52000, 112000, 0.71f, 0.65f, 0.56f, 0.71f },
    { "sentinel",     "Sentinel (Coupe)",        "sssa_default",  62000,  42000,  92000, 0.69f, 0.64f, 0.55f, 0.72f },
    { "zion",         "Zion (Coupe)",            "sssa_default",  60000,  40000,  90000, 0.69f, 0.63f, 0.54f, 0.71f },
    { "buccaneer",    "Buccaneer (Muscle)",      "sssa_default",  34000,  23000,  51000, 0.66f, 0.64f, 0.44f, 0.58f },
    { "dominator",    "Dominator (Muscle)",      "sssa_default",  48000,  33000,  72000, 0.74f, 0.70f, 0.48f, 0.61f },
    { "dukes",        "Dukes (Muscle)",          "sssa_default",  54000,  37000,  81000, 0.72f, 0.71f, 0.47f, 0.59f },
    { "gauntlet",     "Gauntlet (Muscle)",       "sssa_default",  46000,  31000,  69000, 0.72f, 0.68f, 0.49f, 0.62f },
    { "sabregt",      "Sabre Turbo (Muscle)",    "sssa_default",  42000,  29000,  63000, 0.70f, 0.69f, 0.46f, 0.60f },
    { "baller",       "Baller (SUV)",            "sssa_default",  85000,  58000, 128000, 0.68f, 0.62f, 0.52f, 0.70f },
    { "cavalcade",    "Cavalcade (SUV)",         "sssa_default",  65000,  45000,  98000, 0.64f, 0.58f, 0.49f, 0.67f },
    { "dubsta",       "Dubsta (SUV)",            "sssa_default",  90000,  62000, 135000, 0.67f, 0.61f, 0.51f, 0.72f },
    { "granger",      "Granger (SUV)",           "sssa_default",  58000,  40000,  87000, 0.62f, 0.55f, 0.48f, 0.68f },
    { "huntley",      "Huntley S (SUV)",         "lgm_default",  125000,  85000, 188000, 0.74f, 0.69f, 0.57f, 0.74f },
    { "bfinjection",  "BF Injection (Offroad)",  "sssa_default",  28000,  19000,  42000, 0.62f, 0.60f, 0.46f, 0.70f },
    { "bifta",        "Bifta (Offroad)",         "sssa_default",  52000,  36000,  78000, 0.70f, 0.72f, 0.52f, 0.76f },
    { "kamacho",      "Kamacho (Offroad)",       "sssa_default", 145000, 100000, 218000, 0.73f, 0.74f, 0.58f, 0.84f },
    { "sandking",     "Sandking XL (Offroad)",   "sssa_default",  48000,  33000,  72000, 0.62f, 0.58f, 0.47f, 0.75f },
    { "banshee",      "Banshee (Sports)",        "lgm_default",  135000,  92000, 202000, 0.82f, 0.80f, 0.64f, 0.76f },
    { "carbonizzare", "Carbonizzare (Sports)",   "lgm_default",  195000, 135000, 290000, 0.85f, 0.83f, 0.68f, 0.80f },
    { "comet2",       "Comet (Sports)",          "lgm_default",  140000,  95000, 210000, 0.81f, 0.82f, 0.66f, 0.79f },
    { "coquette",     "Coquette (Sports)",       "lgm_default",  155000, 105000, 232000, 0.83f, 0.81f, 0.66f, 0.79f },
    { "elegy2",       "Elegy RH8 (Sports)",      "lgm_default",  160000, 110000, 240000, 0.82f, 0.84f, 0.70f, 0.86f },
    { "feltzer2",     "Feltzer (Sports)",        "lgm_default",  145000, 100000, 218000, 0.81f, 0.80f, 0.67f, 0.82f },
    { "jester",       "Jester (Sports)",         "lgm_default",  210000, 145000, 315000, 0.84f, 0.84f, 0.71f, 0.86f },
    { "massacro",     "Massacro (Sports)",       "lgm_default",  225000, 155000, 338000, 0.86f, 0.84f, 0.70f, 0.84f },
    { "ninef",        "9F (Sports)",             "lgm_default",  165000, 115000, 248000, 0.83f, 0.81f, 0.66f, 0.81f },
    { "sultan",       "Sultan (Sports)",         "sssa_default",  75000,  52000, 112000, 0.74f, 0.73f, 0.58f, 0.79f },
    { "adder",        "Adder (Super)",           "lgm_default",  650000, 450000, 975000, 0.96f, 0.89f, 0.76f, 0.88f },
    { "bullet",       "Bullet (Super)",          "lgm_default",  240000, 165000, 360000, 0.86f, 0.84f, 0.72f, 0.85f },
    { "cheetah",      "Cheetah (Super)",         "lgm_default",  480000, 330000, 720000, 0.91f, 0.88f, 0.76f, 0.90f },
    { "entityxf",     "Entity XF (Super)",       "lgm_default",  560000, 390000, 840000, 0.92f, 0.90f, 0.78f, 0.94f },
    { "infernus",     "Infernus (Super)",        "lgm_default",  410000, 285000, 615000, 0.89f, 0.87f, 0.73f, 0.86f },
    { "osiris",       "Osiris (Super)",          "lgm_default",  780000, 540000,1170000, 0.94f, 0.93f, 0.82f, 0.95f },
    { "t20",          "T20 (Super)",             "lgm_default",  850000, 590000,1275000, 0.95f, 0.95f, 0.84f, 0.96f },
    { "turismor",     "Turismo R (Super)",       "lgm_default",  490000, 340000, 735000, 0.91f, 0.91f, 0.80f, 0.93f },
    { "vacca",        "Vacca (Super)",           "lgm_default",  290000, 200000, 435000, 0.88f, 0.85f, 0.74f, 0.88f },
    { "zentorno",     "Zentorno (Super)",        "lgm_default",  620000, 430000, 930000, 0.93f, 0.93f, 0.81f, 0.94f },
    { "akuma",        "Akuma (Bike)",            "sssa_default",  24000,  16000,  36000, 0.78f, 0.88f, 0.62f, 0.78f },
    { "bati",         "Bati 801 (Bike)",         "sssa_default",  32000,  22000,  48000, 0.84f, 0.86f, 0.64f, 0.80f },
    { "hakuchou",     "Hakuchou (Bike)",         "sssa_default",  68000,  47000, 102000, 0.90f, 0.89f, 0.65f, 0.79f },
    { "sanchez",      "Sanchez (Bike)",          "sssa_default",  16000,  11000,  24000, 0.62f, 0.74f, 0.54f, 0.76f },
    { "bison",        "Bison (Pickup)",          "sssa_default",  35000,  24000,  52000, 0.58f, 0.52f, 0.44f, 0.65f },
    { "rumpo",        "Rumpo (Van)",             "sssa_default",  26000,  18000,  39000, 0.52f, 0.46f, 0.40f, 0.58f },
    { "speedo",       "Speedo (Van)",            "sssa_default",  24000,  16000,  36000, 0.51f, 0.45f, 0.39f, 0.57f }
};

static const int kCarCount = static_cast<int>(sizeof(kCars) / sizeof(kCars[0]));

std::string g_localDir;
std::string g_sharedDir;
std::string g_accountId;
std::vector<OwnedCar> g_owned;
std::vector<MarketListing> g_market;

MenuMode g_mode = MenuMode::None;
int g_idx = 0;
int g_sellPrice = 0;
uint64_t g_lastSyncTick = 0;
uint64_t g_lastInputTick = 0;
std::string g_loadedTxd;
std::string Trim(std::string s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n' || s.back() == ' ' || s.back() == '\t')) {
        s.pop_back();
    }
    size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) ++i;
    return s.substr(i);
}

std::string JoinPath(const std::string& dir, const std::string& file) {
    if (dir.empty()) return file;
    char c = dir.back();
    return (c == '\\' || c == '/') ? (dir + file) : (dir + "\\" + file);
}

std::string GetDllDirectory() {
    HMODULE mod = nullptr;
    GetModuleHandleExA(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCSTR>(&GetDllDirectory),
        &mod
    );
    char buf[MAX_PATH] = {};
    GetModuleFileNameA(mod, buf, MAX_PATH);
    std::string path(buf);
    size_t slash = path.find_last_of("\\/");
    return (slash == std::string::npos) ? "." : path.substr(0, slash);
}

bool AtomicWriteFile(const std::string& fullPath, const std::string& content) {
    std::string tmpPath = fullPath + "." + std::to_string(GetCurrentProcessId()) + "." + std::to_string(GetTickCount64()) + ".tmp";
    HANDLE h = CreateFileA(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    BOOL ok = WriteFile(h, content.data(), static_cast<DWORD>(content.size()), &written, nullptr);
    FlushFileBuffers(h);
    CloseHandle(h);
    if (!ok || written != content.size()) {
        DeleteFileA(tmpPath.c_str());
        return false;
    }
    if (!MoveFileExA(tmpPath.c_str(), fullPath.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileA(tmpPath.c_str());
        return false;
    }
    return true;
}

uint64_t NextUniqueId() {
    static uint64_t seq = 1;
    return (GetTickCount64() << 16) ^ (static_cast<uint64_t>(GetCurrentProcessId() & 0xFFFF) << 8) ^ (seq++);
}

const CarDef* FindCarDef(const std::string& model) {
    for (int i = 0; i < kCarCount; ++i) {
        if (model == kCars[i].model) return &kCars[i];
    }
    return &kCars[0];
}

void ShowNotification(const std::string& msg) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY(const_cast<char*>("STRING"));
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(const_cast<char*>(msg.c_str()));
    UI::_DRAW_NOTIFICATION(FALSE, TRUE);
}

void DrawHelpText(const char* text) {
    UI::BEGIN_TEXT_COMMAND_DISPLAY_HELP(const_cast<char*>("STRING"));
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(const_cast<char*>(text));
    UI::END_TEXT_COMMAND_DISPLAY_HELP(0, FALSE, FALSE, -1);
}

Hash GetCashStatHash() {
    int mpChar = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY(const_cast<char*>("MPPLY_LAST_MP_CHAR")), &mpChar, -1);
    if (mpChar < 0 || mpChar > 1) mpChar = 0;
    char mpKey[64] = {};
    std::snprintf(mpKey, sizeof(mpKey), "MP%d_WALLET_BALANCE", mpChar);
    if (NETWORK::NETWORK_IS_SESSION_STARTED()) return GAMEPLAY::GET_HASH_KEY(mpKey);
    return GAMEPLAY::GET_HASH_KEY(const_cast<char*>("SP0_TOTAL_CASH"));
}

int GetPlayerCash() {
    int val = 0;
    if (STATS::STAT_GET_INT(GetCashStatHash(), &val, -1)) return val;
    if (STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY(const_cast<char*>("MP0_WALLET_BALANCE")), &val, -1)) return val;
    return 0;
}

void SetPlayerCash(int amount) {
    if (amount < 0) amount = 0;
    STATS::STAT_SET_INT(GetCashStatHash(), amount, TRUE);
    STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(const_cast<char*>("SP0_TOTAL_CASH")), amount, TRUE);
    STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(const_cast<char*>("MP0_WALLET_BALANCE")), amount, TRUE);
}
void LoadConfigAndAccount() {
    g_localDir = GetDllDirectory();
    g_sharedDir = g_localDir;

    std::ifstream cfg(JoinPath(g_localDir, "kurdrp_sync.cfg"));
    std::string line;
    if (std::getline(cfg, line)) {
        line = Trim(line);
        if (!line.empty()) {
            g_sharedDir = line;
            CreateDirectoryA(g_sharedDir.c_str(), nullptr);
        }
    }

    std::ifstream coords(JoinPath(g_localDir, "kurdrp_coords.cfg"));
    while (std::getline(coords, line)) {
        line = Trim(line);
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        std::string tag;
        float x = 0.0f, y = 0.0f, z = 0.0f;
        if (iss >> tag >> x >> y >> z) {
            if (tag == "SHOP") POS_GARAGE_SHOP = { x, y, z };
            else if (tag == "BAZAR") POS_ONLINE_BAZAR = { x, y, z };
            else if (tag == "PARKING") POS_PARKING = { x, y, z };
        }
    }

    std::string accPath = JoinPath(g_localDir, "kurdrp_account.txt");
    std::ifstream in(accPath);
    std::getline(in, g_accountId);
    g_accountId = Trim(g_accountId);
    if (g_accountId.empty()) {
        char buf[64] = {};
        std::snprintf(buf, sizeof(buf), "ACC_%lu_%lu",
                      static_cast<unsigned long>(GetCurrentProcessId()),
                      static_cast<unsigned long>(GetTickCount64() & 0xFFFFFFFFUL));
        g_accountId = buf;
        AtomicWriteFile(accPath, g_accountId + "\n");
    }
}

void LoadOwnedCars() {
    g_owned.clear();
    std::ifstream in(JoinPath(g_localDir, "kurdrp_owned_v2.txt"));
    std::string line;
    while (std::getline(in, line)) {
        line = Trim(line);
        if (line.empty()) continue;
        std::vector<std::string> p;
        std::stringstream ss(line);
        std::string item;
        while (std::getline(ss, item, '|')) p.push_back(item);
        if (p.size() >= 3) {
            g_owned.push_back({ std::strtoull(p[0].c_str(), nullptr, 10), p[1], p[2] });
        }
    }
}

void SaveOwnedCars() {
    std::ostringstream out;
    for (const auto& c : g_owned) out << c.uid << "|" << c.model << "|" << c.label << "\n";
    AtomicWriteFile(JoinPath(g_localDir, "kurdrp_owned_v2.txt"), out.str());
}

void LoadMarket() {
    g_market.clear();
    std::ifstream in(JoinPath(g_sharedDir, "kurdrp_market.txt"));
    std::string line;
    while (std::getline(in, line)) {
        line = Trim(line);
        if (line.empty()) continue;
        std::vector<std::string> p;
        std::stringstream ss(line);
        std::string item;
        while (std::getline(ss, item, '|')) p.push_back(item);
        if (p.size() >= 5) {
            int price = std::atoi(p[4].c_str());
            if (price > 0) {
                g_market.push_back({ std::strtoull(p[0].c_str(), nullptr, 10), p[1], p[2], p[3], price });
            }
        }
    }
}

void SaveMarket() {
    std::ostringstream out;
    for (const auto& m : g_market) {
        out << m.id << "|" << m.sellerAcc << "|" << m.model << "|" << m.label << "|" << m.price << "\n";
    }
    AtomicWriteFile(JoinPath(g_sharedDir, "kurdrp_market.txt"), out.str());
}

std::vector<PayoutEntry> ReadPayouts() {
    std::vector<PayoutEntry> list;
    std::ifstream in(JoinPath(g_sharedDir, "kurdrp_payouts.txt"));
    std::string line;
    while (std::getline(in, line)) {
        line = Trim(line);
        if (line.empty()) continue;
        std::vector<std::string> p;
        std::stringstream ss(line);
        std::string item;
        while (std::getline(ss, item, '|')) p.push_back(item);
        if (p.size() >= 3) {
            int amt = std::atoi(p[2].c_str());
            if (amt > 0) list.push_back({ std::strtoull(p[0].c_str(), nullptr, 10), p[1], amt });
        }
    }
    return list;
}

void WritePayouts(const std::vector<PayoutEntry>& list) {
    std::ostringstream out;
    for (const auto& p : list) out << p.id << "|" << p.targetAcc << "|" << p.amount << "\n";
    AtomicWriteFile(JoinPath(g_sharedDir, "kurdrp_payouts.txt"), out.str());
}

void AddPayoutForSeller(const std::string& sellerAcc, int amount) {
    auto list = ReadPayouts();
    list.push_back({ NextUniqueId(), sellerAcc, amount });
    WritePayouts(list);
}

void ProcessIncomingPayouts() {
    auto list = ReadPayouts();
    if (list.empty()) return;
    std::vector<PayoutEntry> rem;
    int gained = 0;
    for (const auto& p : list) {
        if (p.targetAcc == g_accountId) gained += p.amount;
        else rem.push_back(p);
    }
    if (gained > 0) {
        SetPlayerCash(GetPlayerCash() + gained);
        WritePayouts(rem);
        char msg[128] = {};
        std::snprintf(msg, sizeof(msg), "~g~[ONLINE BAZAR] ~w~+$%d hatwa sar cash-akat!", gained);
        ShowNotification(msg);
    }
}
bool SpawnOwnedVehicle(const std::string& modelName) {
    Hash hash = GAMEPLAY::GET_HASH_KEY(const_cast<char*>(modelName.c_str()));
    if (!STREAMING::IS_MODEL_IN_CDIMAGE(hash) || !STREAMING::IS_MODEL_A_VEHICLE(hash)) {
        ShowNotification("~r~[CAR] ~w~Model load nabu, dubara bka!");
        return false;
    }
    STREAMING::REQUEST_MODEL(hash);
    uint64_t start = GetTickCount64();
    while (!STREAMING::HAS_MODEL_LOADED(hash)) {
        if (GetTickCount64() - start > 5000) {
            ShowNotification("~r~[CAR] ~w~Model load nabu, dubara bka!");
            return false;
        }
        scriptWait(10);
    }
    Ped ped = PLAYER::PLAYER_PED_ID();
    Vector3 c = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(ped, 0.0f, 5.0f, 0.5f);
    Vehicle veh = VEHICLE::CREATE_VEHICLE(hash, c.x, c.y, c.z, ENTITY::GET_ENTITY_HEADING(ped), TRUE, FALSE);
    VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(veh);
    PED::SET_PED_INTO_VEHICLE(ped, veh, -1);
    ENTITY::SET_VEHICLE_AS_NO_LONGER_NEEDED(&veh);
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(hash);
    return true;
}

float DistTo(const Vector3& a, const Vec3& b) {
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

void DrawMarkerAt(const Vec3& p, int r, int g, int b) {
    GRAPHICS::DRAW_MARKER(1, p.x, p.y, p.z - 1.0f, 0, 0, 0, 0, 0, 0,
                          2.2f, 2.2f, 0.9f, r, g, b, 155, FALSE, FALSE, 2, FALSE, nullptr, nullptr, FALSE);
}

void DrawText2D(const char* text, float x, float y, float scale, int r, int g, int b, int a = 255) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_PROPORTIONAL(1);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_OUTLINE();
    UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT(const_cast<char*>("STRING"));
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(const_cast<char*>(text));
    UI::END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
}

void DrawStatBar(const char* label, float val, float x, float y, float w) {
    float c = std::max(0.0f, std::min(1.0f, val));
    DrawText2D(label, x, y, 0.25f, 225, 225, 225);
    GRAPHICS::DRAW_RECT(x + w * 0.5f, y + 0.025f, w, 0.009f, 45, 45, 45, 220);
    GRAPHICS::DRAW_RECT(x + (w * c) * 0.5f, y + 0.025f, w * c, 0.009f, 46, 204, 113, 240);
}

void DrawPreviewCard(const CarDef* def, float x, float y) {
    GRAPHICS::DRAW_RECT(x, y, 0.22f, 0.27f, 14, 18, 24, 225);
    GRAPHICS::DRAW_RECT(x, y - 0.135f, 0.22f, 0.004f, 46, 204, 113, 255);
    std::string txd = def->txd;
    if (g_loadedTxd != txd) {
        GRAPHICS::REQUEST_STREAMED_TEXTURE_DICT(const_cast<char*>(txd.c_str()), FALSE);
        g_loadedTxd = txd;
    }
    if (GRAPHICS::HAS_STREAMED_TEXTURE_DICT_LOADED(const_cast<char*>(txd.c_str()))) {
        GRAPHICS::DRAW_SPRITE(const_cast<char*>(txd.c_str()), const_cast<char*>(def->model),
                              x, y - 0.065f, 0.19f, 0.105f, 0.0f, 255, 255, 255, 255);
    } else {
        DrawText2D("Loading image...", x - 0.055f, y - 0.075f, 0.28f, 180, 180, 180);
    }
    float bx = x - 0.095f;
    DrawStatBar("Top Speed", def->speed, bx, y - 0.002f, 0.19f);
    DrawStatBar("Acceleration", def->accel, bx, y + 0.030f, 0.19f);
    DrawStatBar("Braking", def->braking, bx, y + 0.062f, 0.19f);
    DrawStatBar("Traction", def->traction, bx, y + 0.094f, 0.19f);
}

void DrawPanelBase(const char* title, float x, float y, float w, float h) {
    GRAPHICS::DRAW_RECT(x, y, w, h, 12, 16, 22, 225);
    GRAPHICS::DRAW_RECT(x, y - h * 0.5f + 0.022f, w, 0.044f, 32, 150, 95, 240);
    DrawText2D(title, x - w * 0.46f, y - h * 0.5f + 0.008f, 0.36f, 255, 255, 255);
}

bool KeyDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }
bool BtnUp()     { return KeyDown(VK_UP) || CONTROLS::IS_CONTROL_PRESSED(0, 188); }
bool BtnDown()   { return KeyDown(VK_DOWN) || CONTROLS::IS_CONTROL_PRESSED(0, 187); }
bool BtnLeft()   { return KeyDown(VK_LEFT) || CONTROLS::IS_CONTROL_PRESSED(0, 189); }
bool BtnRight()  { return KeyDown(VK_RIGHT) || CONTROLS::IS_CONTROL_PRESSED(0, 190); }
bool BtnAccept() { return KeyDown(VK_RETURN) || KeyDown('E') || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 201) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 38); }
bool BtnBack()   { return KeyDown('X') || KeyDown(VK_BACK) || KeyDown(VK_ESCAPE) || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 202); }
bool BtnGas()    { return KeyDown('W') || CONTROLS::IS_CONTROL_JUST_PRESSED(0, 71); }

bool CanInput() {
    uint64_t now = GetTickCount64();
    if (now - g_lastInputTick < 165) return false;
    g_lastInputTick = now;
    return true;
}
void UpdateMenuUI() {
    const float px = 0.17f, py = 0.34f, pw = 0.29f, ph = 0.44f;
    char buf[256] = {};

    if (g_mode == MenuMode::GarageShop) {
        if (g_idx < 0) g_idx = kCarCount - 1;
        if (g_idx >= kCarCount) g_idx = 0;
        DrawPanelBase("GARAGE SAYARA (KRIN)", px, py, pw, ph);
        int ws = std::max(0, g_idx - 4), we = std::min(kCarCount, ws + 9);
        float ry = py - 0.155f;
        for (int i = ws; i < we; ++i) {
            bool s = (i == g_idx);
            std::snprintf(buf, sizeof(buf), "%s%s - $%d", s ? "> " : "  ", kCars[i].label, kCars[i].price);
            DrawText2D(buf, px - 0.132f, ry, 0.27f, s ? 85 : 225, s ? 245 : 225, s ? 150 : 225);
            ry += 0.029f;
        }
        const CarDef& cur = kCars[g_idx];
        std::snprintf(buf, sizeof(buf), "Cash: $%d | Min: $%d | Max: $%d", GetPlayerCash(), cur.minPrice, cur.maxPrice);
        DrawText2D(buf, px - 0.132f, py + 0.145f, 0.24f, 240, 220, 130);
        DrawText2D("[A / ENTER] Krin | [X] Laydan", px - 0.132f, py + 0.180f, 0.24f, 190, 200, 210);
        DrawPreviewCard(&cur, 0.44f, 0.26f);

        if (BtnUp() && CanInput()) --g_idx;
        else if (BtnDown() && CanInput()) ++g_idx;
        else if (BtnAccept() && CanInput()) {
            int cash = GetPlayerCash();
            if (cash >= cur.price) {
                SetPlayerCash(cash - cur.price);
                g_owned.push_back({ NextUniqueId(), cur.model, cur.label });
                SaveOwnedCars();
                ShowNotification("~g~[GARAGE] ~w~Sayarakat kri w la account-akat xazn bu!");
            } else {
                ShowNotification("~r~[GARAGE] ~w~Paray girfant tawaw niya!");
            }
        } else if (BtnBack() && CanInput()) {
            g_mode = MenuMode::None;
        }
        return;
    }

    if (g_mode == MenuMode::Parking) {
        DrawPanelBase("PARKING (1x SPAWN)", px, py, pw, ph);
        if (g_owned.empty()) {
            DrawText2D("Hich sayarayaki amada niya.", px - 0.132f, py - 0.04f, 0.28f, 220, 220, 220);
            DrawText2D("[X] Laydan", px - 0.132f, py + 0.180f, 0.24f, 190, 200, 210);
        } else {
            int n = static_cast<int>(g_owned.size());
            if (g_idx < 0) g_idx = n - 1;
            if (g_idx >= n) g_idx = 0;
            int ws = std::max(0, g_idx - 4), we = std::min(n, ws + 9);
            float ry = py - 0.155f;
            for (int i = ws; i < we; ++i) {
                bool s = (i == g_idx);
                std::snprintf(buf, sizeof(buf), "%s#%d %s", s ? "> " : "  ", i + 1, g_owned[i].label.c_str());
                DrawText2D(buf, px - 0.132f, ry, 0.27f, s ? 100 : 225, s ? 200 : 225, s ? 255 : 225);
                ry += 0.029f;
            }
            DrawText2D("[DOWN] Gorin | [A/E] Spawn | [X] Laydan", px - 0.132f, py + 0.180f, 0.23f, 190, 200, 210);
            DrawPreviewCard(FindCarDef(g_owned[g_idx].model), 0.44f, 0.26f);

            if (BtnUp() && CanInput()) --g_idx;
            else if (BtnDown() && CanInput()) ++g_idx;
            else if (BtnAccept() && CanInput()) {
                if (SpawnOwnedVehicle(g_owned[g_idx].model)) {
                    g_owned.erase(g_owned.begin() + g_idx);
                    SaveOwnedCars();
                    ShowNotification("~b~[PARKING] ~w~Sayarakat yakjar spawn kra!");
                    g_mode = MenuMode::None;
                }
            }
        }
        if (BtnBack() && CanInput()) g_mode = MenuMode::None;
        return;
    }

    if (g_mode == MenuMode::BazarRoot) {
        g_idx = (g_idx % 2 + 2) % 2;
        DrawPanelBase("ONLINE BAZAR", px, py, pw, 0.25f);
        DrawText2D(g_idx == 0 ? "> 1. KRIN (Sayaray Xalk)" : "  1. KRIN (Sayaray Xalk)",
                   px - 0.132f, py - 0.045f, 0.29f, g_idx == 0 ? 85 : 225, g_idx == 0 ? 245 : 225, g_idx == 0 ? 150 : 225);
        DrawText2D(g_idx == 1 ? "> 2. FROSHTN (Sayarakani Xot)" : "  2. FROSHTN (Sayarakani Xot)",
                   px - 0.132f, py + 0.005f, 0.29f, g_idx == 1 ? 85 : 225, g_idx == 1 ? 245 : 225, g_idx == 1 ? 150 : 225);
        DrawText2D("[A / ENTER] Krdnawa | [X] Laydan", px - 0.132f, py + 0.085f, 0.24f, 190, 200, 210);

        if ((BtnUp() || BtnDown()) && CanInput()) g_idx = 1 - g_idx;
        else if (BtnAccept() && CanInput()) {
            if (g_idx == 0) {
                LoadMarket();
                g_mode = MenuMode::BazarBuy;
                g_idx = 0;
            } else {
                g_mode = MenuMode::BazarSell;
                g_idx = 0;
                if (!g_owned.empty()) g_sellPrice = FindCarDef(g_owned[0].model)->price;
            }
        } else if (BtnBack() && CanInput()) {
            g_mode = MenuMode::None;
        }
        return;
    }

    if (g_mode == MenuMode::BazarBuy) {
        DrawPanelBase("ONLINE BAZAR - [KRIN]", px, py, pw + 0.04f, ph);
        if (g_market.empty()) {
            DrawText2D("Hich sayarayak bo froshtn niya.", px - 0.15f, py - 0.04f, 0.27f, 220, 220, 220);
            DrawText2D("[X] Laydan", px - 0.15f, py + 0.180f, 0.24f, 190, 200, 210);
        } else {
            int n = static_cast<int>(g_market.size());
            if (g_idx < 0) g_idx = n - 1;
            if (g_idx >= n) g_idx = 0;
            int ws = std::max(0, g_idx - 4), we = std::min(n, ws + 9);
            float ry = py - 0.155f;
            for (int i = ws; i < we; ++i) {
                const auto& m = g_market[i];
                bool s = (i == g_idx);
                if (m.sellerAcc == g_accountId) {
                    std::snprintf(buf, sizeof(buf), "%s%s - $%d [Sayarakay To]", s ? "> " : "  ", m.label.c_str(), m.price);
                } else {
                    std::snprintf(buf, sizeof(buf), "%s%s - $%d (%s)", s ? "> " : "  ", m.label.c_str(), m.price, m.sellerAcc.c_str());
                }
                DrawText2D(buf, px - 0.15f, ry, 0.24f, s ? 85 : 225, s ? 245 : 225, s ? 150 : 225);
                ry += 0.029f;
            }
            DrawText2D("[A/ENTER] Krin yan Garanaway Sayarakay To | [X] Laydan", px - 0.15f, py + 0.180f, 0.21f, 190, 200, 210);
            DrawPreviewCard(FindCarDef(g_market[g_idx].model), 0.46f, 0.26f);

            if (BtnUp() && CanInput()) --g_idx;
            else if (BtnDown() && CanInput()) ++g_idx;
            else if (BtnAccept() && CanInput()) {
                LoadMarket();
                if (g_idx < static_cast<int>(g_market.size())) {
                    MarketListing ch = g_market[g_idx];
                    if (ch.sellerAcc == g_accountId) {
                        g_market.erase(g_market.begin() + g_idx);
                        SaveMarket();
                        g_owned.push_back({ NextUniqueId(), ch.model, ch.label });
                        SaveOwnedCars();
                        ShowNotification("~g~[ONLINE BAZAR] ~w~Pashgaz buitawa, sayarakay to garayawa account-akat!");
                    } else if (GetPlayerCash() >= ch.price) {
                        SetPlayerCash(GetPlayerCash() - ch.price);
                        g_market.erase(g_market.begin() + g_idx);
                        SaveMarket();
                        AddPayoutForSeller(ch.sellerAcc, ch.price);
                        g_owned.push_back({ NextUniqueId(), ch.model, ch.label });
                        SaveOwnedCars();
                        ShowNotification("~g~[ONLINE BAZAR] ~w~Sayarakat kri, la account-akat xazn bu!");
                    } else {
                        ShowNotification("~r~[ONLINE BAZAR] ~w~Paray girfant tawaw niya!");
                    }
                }
            }
        }
        if (BtnBack() && CanInput()) {
            g_mode = MenuMode::BazarRoot;
            g_idx = 0;
        }
        return;
    }

    if (g_mode == MenuMode::BazarSell) {
        DrawPanelBase("ONLINE BAZAR - [FROSHTN]", px, py, pw + 0.02f, ph);
        if (g_owned.empty()) {
            DrawText2D("Hich sayarayakt niya bo froshtn.", px - 0.14f, py - 0.04f, 0.27f, 220, 220, 220);
            DrawText2D("[X] Laydan", px - 0.14f, py + 0.180f, 0.24f, 190, 200, 210);
        } else {
            int n = static_cast<int>(g_owned.size());
            g_idx = (g_idx % n + n) % n;
            const OwnedCar& oc = g_owned[g_idx];
            const CarDef* def = FindCarDef(oc.model);
            g_sellPrice = std::max(def->minPrice, std::min(def->maxPrice, g_sellPrice));

            DrawText2D(oc.label.c_str(), px - 0.14f, py - 0.09f, 0.31f, 85, 245, 150);
            std::snprintf(buf, sizeof(buf), "Nrx: $%d [Min $%d - Max $%d]", g_sellPrice, def->minPrice, def->maxPrice);
            DrawText2D(buf, px - 0.14f, py - 0.02f, 0.26f, 245, 225, 130);
            DrawText2D("[DOWN] Sayara | [LEFT/RIGHT] Nrx", px - 0.14f, py + 0.135f, 0.23f, 200, 210, 220);
            DrawText2D("[F / A] Froshtn (1x) | [X] Laydan", px - 0.14f, py + 0.175f, 0.23f, 190, 200, 210);
            DrawPreviewCard(def, 0.45f, 0.26f);

            int step = std::max(500, (def->maxPrice - def->minPrice) / 25);
            if ((BtnUp() || BtnDown()) && CanInput()) {
                g_idx = (g_idx + (BtnDown() ? 1 : n - 1)) % n;
                g_sellPrice = FindCarDef(g_owned[g_idx].model)->price;
            } else if (BtnLeft() && CanInput()) {
                g_sellPrice = std::max(def->minPrice, g_sellPrice - step);
            } else if (BtnRight() && CanInput()) {
                g_sellPrice = std::min(def->maxPrice, g_sellPrice + step);
            } else if ((KeyDown('F') || BtnAccept()) && CanInput()) {
                LoadMarket();
                g_market.push_back({ NextUniqueId(), g_accountId, oc.model, oc.label, g_sellPrice });
                SaveMarket();
                g_owned.erase(g_owned.begin() + g_idx);
                SaveOwnedCars();
                ShowNotification("~g~[ONLINE BAZAR] ~w~Sayarakat danra bo froshtn, la account-akat labra!");
                if (!g_owned.empty()) {
g_idx %= static_cast(g_owned.size());
g_sellPrice = FindCarDef(g_owned[g_idx].model)->price;
}
}
}
if (BtnBack() && CanInput()) {
g_mode = MenuMode::BazarRoot;
g_idx = 1;
}
}
}
                    g_idx %= static_cast<int>(g_owned.size());
                    g_sellPrice = FindCarDef(g_owned[g_idx].model)->price;
                }
            }
        }
        if (BtnBack() && CanInput()) {
            g_mode = MenuMode::BazarRoot;
            g_idx = 1;
        }
    }
}

void ScriptMain() {
    LoadConfigAndAccount();
    LoadOwnedCars();
    LoadMarket();
    ProcessIncomingPayouts();

    while (true) {
        uint64_t now = GetTickCount64();
        if (now - g_lastSyncTick >= 1500) {
            g_lastSyncTick = now;
            LoadMarket();
            ProcessIncomingPayouts();
        }

        DrawMarkerAt(POS_GARAGE_SHOP, 46, 204, 113);
        DrawMarkerAt(POS_ONLINE_BAZAR, 241, 196, 15);
        DrawMarkerAt(POS_PARKING, 52, 152, 219);

        Vector3 pos = ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), TRUE);

        if (g_mode == MenuMode::None) {
            if (DistTo(pos, POS_GARAGE_SHOP) < 2.6f) {
                DrawHelpText("~g~[A / E]~w~ Garage Krini Sayara (FiveM View)");
                if (BtnAccept() && CanInput()) {
                    g_mode = MenuMode::GarageShop;
                    g_idx = 0;
                }
            } else if (DistTo(pos, POS_ONLINE_BAZAR) < 2.6f) {
                DrawHelpText("~g~[A / E]~w~ Krin/Froshtn | ~g~[RT / GAS]~w~ Froshtn");
                if (BtnAccept() && CanInput()) {
                    LoadMarket();
                    g_mode = MenuMode::BazarRoot;
                    g_idx = 0;
                } else if (BtnGas() && CanInput()) {
                    g_mode = MenuMode::BazarSell;
                    g_idx = 0;
                    if (!g_owned.empty()) {
                        g_sellPrice = FindCarDef(g_owned[0].model)->price;
                    }
                }
            } else if (DistTo(pos, POS_PARKING) < 2.6f) {
                DrawHelpText("~b~[A / E]~w~ Parking (Sayarakani Xot)");
                if (BtnAccept() && CanInput()) {
                    LoadOwnedCars();
                    g_mode = MenuMode::Parking;
                    g_idx = 0;
                }
            }
        } else {
            UpdateMenuUI();
        }

        scriptWait(0);
    }
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        scriptRegister(hModule, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(hModule);
    }
    return TRUE;
}
