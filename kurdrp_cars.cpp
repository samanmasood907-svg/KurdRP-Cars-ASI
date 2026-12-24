#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <climits>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <type_traits>

using Hash = std::uint32_t;
using Entity = std::int32_t;
using Player = std::int32_t;
using Ped = std::int32_t;
using Vehicle = std::int32_t;
using Blip = std::int32_t;

extern "C" {
    __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    __declspec(dllimport) void scriptUnregister(HMODULE module);
    __declspec(dllimport) void scriptWait(DWORD time);
    __declspec(dllimport) void nativeInit(std::uint64_t hash);
    __declspec(dllimport) void nativePush64(std::uint64_t val);
    __declspec(dllimport) std::uint64_t* nativeCall();
}

template <typename T>
static inline std::uint64_t ToArg(T v) {
    std::uint64_t out = 0;
    std::memcpy(&out, &v, sizeof(T) < sizeof(out) ? sizeof(T) : sizeof(out));
    return out;
}

template <typename R, typename... Args>
static inline R Invoke(std::uint64_t hash, Args... args) {
    nativeInit(hash);
    int dummy[] = { 0, (nativePush64(ToArg(args)), 0)... };
    (void)dummy;
    std::uint64_t* res = nativeCall();
    if constexpr (std::is_void_v<R>) {
        return;
    } else {
        R out{};
        if (res) std::memcpy(&out, res, sizeof(R));
        return out;
    }
}

struct Vec3 { float x, y, z; };
struct PaddedVec3 {
    float x; std::uint32_t p0;
    float y; std::uint32_t p1;
    float z; std::uint32_t p2;
};

static inline float Dist(const Vec3& a, const Vec3& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

static Hash Joaat(const char* str) {
    Hash hash = 0;
    while (*str) {
        char c = *str++;
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
        hash += static_cast<unsigned char>(c);
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }
    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);
    return hash;
}

static Ped PlayerPedId() { return Invoke<Ped>(0xD80958FC74E988A6ULL); }
static Player PlayerId() { return Invoke<Player>(0x4F8644AF03D0E0D6ULL); }
static const char* GetPlayerNameStr(Player p) { return Invoke<const char*>(0x6D0DE6A7B5DA71F8ULL, p); }
static Vec3 GetEntityCoords(Entity e) {
    PaddedVec3 v = Invoke<PaddedVec3>(0x3FEF770D40960D5AULL, e, 1);
    return { v.x, v.y, v.z };
}
static Vec3 GetEntityForwardVector(Entity e) {
    PaddedVec3 v = Invoke<PaddedVec3>(0x0A794A5A57F8DF91ULL, e);
    return { v.x, v.y, v.z };
}
static void SetEntityCoordsNoOffset(Entity e, float x, float y, float z) {
    Invoke<void>(0x239A3351AC1DA385ULL, e, x, y, z, 0, 0, 1);
}
static void SetEntityHeading(Entity e, float heading) { Invoke<void>(0x8E2530AA8ADA980EULL, e, heading); }
static void FreezeEntityPosition(Entity e, int toggle) { Invoke<void>(0x428CA6DBD1094446ULL, e, toggle); }
static void SetEntityCollision(Entity e, int toggle, int keepPhysics) { Invoke<void>(0x1A9205C1B9EE827FULL, e, toggle, keepPhysics); }
static void SetEntityAsMissionEntity(Entity e, int p1, int p2) { Invoke<void>(0xAD738C3085FE7E11ULL, e, p1, p2); }
static void SetVehicleOnGroundProperly(Vehicle v) { Invoke<int>(0x49733E92263139D1ULL, v, 5.0f); }
static void DeleteVehicle(Vehicle* v) { Invoke<void>(0xEA386986E786A54FULL, v); }
static void SetPedIntoVehicle(Ped ped, Vehicle veh, int seat) { Invoke<void>(0xF75B0D629E1C063DULL, ped, veh, seat); }
static Vehicle GetVehiclePedIsIn(Ped ped, int lastVehicle) {
    return Invoke<Vehicle>(0x9A9112A0FE9A4713ULL, ped, lastVehicle);
}
static void RequestModel(Hash model) { Invoke<void>(0x963D27A58DF860ACULL, model); }
static bool HasModelLoaded(Hash model) { return Invoke<int>(0x98A4EB5D89A0C952ULL, model) != 0; }
static void SetModelAsNoLongerNeeded(Hash model) { Invoke<void>(0xE532F5D78798DAABULL, model); }
static Vehicle CreateVehicle(Hash model, float x, float y, float z, float heading, int isNetwork, int netMission) {
    return Invoke<Vehicle>(0xAF35D0D2583051B0ULL, model, x, y, z, heading, isNetwork, netMission);
}
static float GetModelMaxSpeed(Hash model) { return Invoke<float>(0xF417C2502FFFED43ULL, model); }
static float GetModelAccel(Hash model) { return Invoke<float>(0x8C044C5C84505B6AULL, model); }
static float GetModelMaxBraking(Hash model) { return Invoke<float>(0xDC53FD41B4ED944CULL, model); }
static float GetModelMaxTraction(Hash model) { return Invoke<float>(0x539DE94D44FDFD0DULL, model); }
static bool ControlJustPressed(int group, int control) {
    return Invoke<int>(0x580417101DDB492FULL, group, control) != 0;
}
static Blip AddBlipForCoord(float x, float y, float z) { return Invoke<Blip>(0x5A039BB0BCA604B6ULL, x, y, z); }
static void SetBlipSprite(Blip b, int sprite) { Invoke<void>(0xDF735600A4696DAFULL, b, sprite); }
static void SetBlipColour(Blip b, int color) { Invoke<void>(0x03D7FB09E75D6B7EULL, b, color); }
static void SetBlipAsShortRange(Blip b, int toggle) { Invoke<void>(0xBE8BE4FE60E27B72ULL, b, toggle); }
static void SetBlipName(Blip b, const char* text) {
    Invoke<void>(0xF9113A30DE5C6670ULL, "STRING");
    Invoke<void>(0x6C188BE134E074AAULL, text);
    Invoke<void>(0xBC38B49BCB83BC9BULL, b);
}
static void DrawMarker(int type, float x, float y, float z, float sx, float sy, float sz, int r, int g, int b, int a) {
    Invoke<void>(0x28477EC23D892089ULL,
        type, x, y, z,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        sx, sy, sz,
        r, g, b, a,
        0, 0, 2, 0,
        static_cast<std::uint64_t>(0),
        static_cast<std::uint64_t>(0),
        0);
}
static void DrawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    Invoke<void>(0x3A618A217E5154F0ULL, x, y, w, h, r, g, b, a, 0);
}
static void RequestStreamedTextureDict(const char* dict, int p1) {
    Invoke<void>(0xDFA2EF8E04127DD5ULL, dict, p1);
}
static bool HasStreamedTextureDictLoaded(const char* dict) {
    return Invoke<int>(0x0145F696AAAAD2E4ULL, dict) != 0;
}
static bool HasTextureInDict(const char* dict, const char* name) {
    if (!HasStreamedTextureDictLoaded(dict)) return false;
    PaddedVec3 res = Invoke<PaddedVec3>(0x35736EE65BD00C11ULL, dict, name);
    return res.x > 1.0f;
}
static void DrawSprite(const char* dict, const char* name, float x, float y, float w, float h, float heading, int r, int g, int b, int a) {
    Invoke<void>(0xE7FFAE5EBF23D890ULL, dict, name, x, y, w, h, heading, r, g, b, a, 0);
}
static void DrawText2D(const char* text, float x, float y, float scale, int r, int g, int b, int a) {
    Invoke<void>(0x66E0276CC5F6B9DAULL, 0);
    Invoke<void>(0x07C837F9A01C34C9ULL, scale, scale);
    Invoke<void>(0xBE6B23FFA53FB442ULL, r, g, b, a);
    Invoke<void>(0x25FBB336DF1804CBULL, "STRING");
    Invoke<void>(0x6C188BE134E074AAULL, text);
    Invoke<void>(0xCD015E5BB0D96A57ULL, x, y);
}
static void Notify(const char* msg) {
    Invoke<void>(0x202709F4C58A0424ULL, "STRING");
    Invoke<void>(0x6C188BE134E074AAULL, msg);
    Invoke<int>(0x2ED7843F8F801023ULL, 0, 1);
}
static bool StatGetInt(Hash stat, int* outVal) {
    return Invoke<int>(0x767FBC2AC802EF3DULL, stat, outVal, -1) != 0;
}
static bool StatSetInt(Hash stat, int val) {
    return Invoke<int>(0xB3271D7AB655B441ULL, stat, val, 1) != 0;
}
static HMODULE gSelfModule = nullptr;

static std::string TrimLine(std::string s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n' || s.back() == ' ' || s.back() == '\t')) {
        s.pop_back();
    }
    return s;
}

static std::string DataPath(const char* fileName) {
    char path[MAX_PATH] = {};
    if (gSelfModule && GetModuleFileNameA(gSelfModule, path, MAX_PATH) > 0) {
        std::string full(path);
        std::size_t slash = full.find_last_of("\\/");
        if (slash != std::string::npos) {
            return full.substr(0, slash + 1) + fileName;
        }
    }
    return std::string(fileName);
}

static const char* kSyncConfigFile = "kurdrp_sync.cfg";

static std::string MarketDataPath(const char* fileName) {
    std::ifstream cfg(DataPath(kSyncConfigFile));
    std::string dir;
    if (std::getline(cfg, dir)) {
        dir = TrimLine(dir);
        if (!dir.empty()) {
            char last = dir.back();
            if (last != '\\' && last != '/') dir.push_back('/');
            return dir + fileName;
        }
    }
    return DataPath(fileName);
}

static void WriteFileSafe(const std::string& targetPath, const std::string& content) {
    std::ofstream out(targetPath, std::ios::trunc);
    out << content;
    out.flush();
}

static const char* kAccountFile = "kurdrp_account.txt";

static std::string MyAccountId() {
    static std::string cached;
    if (!cached.empty()) return cached;

    std::string p = DataPath(kAccountFile);
    {
        std::ifstream in(p);
        std::string line;
        if (std::getline(in, line)) {
            line = TrimLine(line);
            if (!line.empty()) {
                cached = line;
                return cached;
            }
        }
    }

    char buf[64];
    unsigned long tick = static_cast<unsigned long>(GetTickCount64());
    unsigned long pid = static_cast<unsigned long>(GetCurrentProcessId());
    std::snprintf(buf, sizeof(buf), "ACC_%lu_%lu", pid, tick);
    cached = buf;

    std::ofstream out(p, std::ios::trunc);
    out << cached << "\n";
    return cached;
}

static Hash GetActiveCashStat() {
    int mpSlot = 0;
    if (StatGetInt(Joaat("MPPLY_LAST_MP_CHAR"), &mpSlot) && (mpSlot == 0 || mpSlot == 1)) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "MP%d_WALLET_BALANCE", mpSlot);
        int tmp = 0;
        if (StatGetInt(Joaat(buf), &tmp)) return Joaat(buf);
    }
    int spCash = 0;
    if (StatGetInt(Joaat("SP0_TOTAL_CASH"), &spCash)) return Joaat("SP0_TOTAL_CASH");
    return Joaat("MP0_WALLET_BALANCE");
}

static int GetCash() {
    int val = 0;
    StatGetInt(GetActiveCashStat(), &val);
    return val;
}

static void SetCash(int val) {
    if (val < 0) val = 0;
    StatSetInt(GetActiveCashStat(), val);
}

static std::string MyPlayerName() {
    const char* n = GetPlayerNameStr(PlayerId());
    return (n && n[0]) ? std::string(n) : std::string("Player");
}

struct CarEntry {
    const char* model;
    const char* label;
    int price;
    int minPrice;
    int maxPrice;
};

static const CarEntry kCatalog[] = {
    { "blista", "Blista (Compact)", 8000, 5000, 12000 },
    { "brioso", "Brioso R/A (Compact)", 12000, 8000, 18000 },
    { "issi2", "Issi (Compact)", 9000, 6000, 14000 },
    { "panto", "Panto (Compact)", 7500, 4500, 11000 },
    { "asea", "Asea (Sedan)", 10000, 6500, 15000 },
    { "asterope", "Asterope (Sedan)", 14000, 9000, 21000 },
    { "fugitive", "Fugitive (Sedan)", 18000, 12000, 26000 },
    { "kuruma", "Kuruma (Sedan)", 45000, 32000, 65000 },
    { "schafter2", "Schafter (Sedan)", 32000, 22000, 46000 },
    { "tailgater", "Tailgater (Sedan)", 28000, 19000, 40000 },
    { "exemplar", "Exemplar (Coupe)", 52000, 36000, 75000 },
    { "felon", "Felon (Coupe)", 38000, 26000, 55000 },
    { "sentinel", "Sentinel (Coupe)", 35000, 24000, 50000 },
    { "zion", "Zion (Coupe)", 30000, 20000, 44000 },
    { "buccaneer", "Buccaneer (Muscle)", 22000, 15000, 33000 },
    { "dominator", "Dominator (Muscle)", 34000, 24000, 50000 },
    { "dukes", "Dukes (Muscle)", 36000, 25000, 52000 },
    { "gauntlet", "Gauntlet (Muscle)", 32000, 22000, 47000 },
    { "sabregt", "Sabre Turbo (Muscle)", 27000, 18000, 40000 },
    { "baller", "Baller (SUV)", 42000, 30000, 60000 },
    { "cavalcade", "Cavalcade (SUV)", 34000, 24000, 49000 },
    { "dubsta", "Dubsta (SUV)", 48000, 34000, 70000 },
    { "granger", "Granger (SUV)", 29000, 20000, 42000 },
    { "huntley", "Huntley S (SUV)", 55000, 38000, 78000 },
    { "bfinjection", "BF Injection (Offroad)", 16000, 11000, 24000 },
    { "bifta", "Bifta (Offroad)", 24000, 16000, 35000 },
    { "kamacho", "Kamacho (Offroad)", 68000, 48000, 95000 },
    { "sandking", "Sandking XL (Offroad)", 38000, 26000, 54000 },
    { "banshee", "Banshee (Sports)", 75000, 55000, 110000 },
    { "carbonizzare", "Carbonizzare (Sports)", 95000, 68000, 135000 },
    { "comet2", "Comet (Sports)", 82000, 58000, 120000 },
    { "coquette", "Coquette (Sports)", 88000, 62000, 128000 },
    { "elegy2", "Elegy RH8 (Sports)", 65000, 45000, 95000 },
    { "feltzer2", "Feltzer (Sports)", 80000, 56000, 115000 },
    { "jester", "Jester (Sports)", 110000, 78000, 155000 },
    { "massacro", "Massacro (Sports)", 115000, 82000, 165000 },
    { "ninef", "9F (Sports)", 86000, 60000, 125000 },
    { "sultan", "Sultan (Sports)", 42000, 30000, 62000 },
    { "adder", "Adder (Super)", 280000, 200000, 390000 },
    { "bullet", "Bullet (Super)", 130000, 92000, 185000 },
    { "cheetah", "Cheetah (Super)", 210000, 150000, 295000 },
    { "entityxf", "Entity XF (Super)", 240000, 170000, 340000 },
    { "infernus", "Infernus (Super)", 165000, 118000, 235000 },
    { "osiris", "Osiris (Super)", 320000, 225000, 440000 },
    { "t20", "T20 (Super)", 350000, 250000, 480000 },
    { "turismor", "Turismo R (Super)", 195000, 140000, 275000 },
    { "vacca", "Vacca (Super)", 145000, 105000, 210000 },
    { "zentorno", "Zentorno (Super)", 250000, 180000, 355000 },
    { "akuma", "Akuma (Bike)", 15000, 10000, 23000 },
    { "bati", "Bati 801 (Bike)", 22000, 15000, 33000 },
    { "hakuchou", "Hakuchou (Bike)", 45000, 32000, 65000 },
    { "sanchez", "Sanchez (Bike)", 11000, 7500, 17000 },
    { "bison", "Bison (Pickup)", 24000, 16000, 35000 },
    { "rumpo", "Rumpo (Van)", 18000, 12000, 27000 },
    { "speedo", "Speedo (Van)", 16000, 11000, 24000 }
};
static void SetVehicleColours(Vehicle v, int primary, int secondary) {
    Invoke<void>(0x4F1D4BE3A7F24601ULL, v, primary, secondary);
}
static void GetVehicleColours(Vehicle v, int* primary, int* secondary) {
    Invoke<void>(0xA19435F193E081ACULL, v, primary, secondary);
}
static void SetVehicleExtraColours(Vehicle v, int pearl, int wheel) {
    Invoke<void>(0x2036F561ADD12E33ULL, v, pearl, wheel);
}
static void GetVehicleExtraColours(Vehicle v, int* pearl, int* wheel) {
    Invoke<void>(0x3BC4245933A166F7ULL, v, pearl, wheel);
}
static void SetVehicleModKit(Vehicle v, int kit) {
    Invoke<void>(0x1F2AA07F00B3217AULL, v, kit);
}
static void SetVehicleMod(Vehicle v, int modType, int modIdx, int customTires) {
    Invoke<void>(0x6AF0636DDEDCB6DDULL, v, modType, modIdx, customTires);
}
static int GetVehicleMod(Vehicle v, int modType) {
    return Invoke<int>(0x772960298DA26FDBULL, v, modType);
}
static int GetNumVehicleMods(Vehicle v, int modType) {
    return Invoke<int>(0xE38E9162A2500646ULL, v, modType);
}
static void ToggleVehicleMod(Vehicle v, int modType, int toggle) {
    Invoke<void>(0x2A1F4F37F95BAD08ULL, v, modType, toggle);
}
static int IsToggleModOn(Vehicle v, int modType) {
    return Invoke<int>(0x84B233A8C8FC8AE7ULL, v, modType) != 0 ? 1 : 0;
}
static void SetVehicleWindowTint(Vehicle v, int tint) {
    Invoke<void>(0x57C51E6BAD752696ULL, v, tint);
}
static int GetVehicleWindowTint(Vehicle v) {
    return Invoke<int>(0x0EE21293DAD47C95ULL, v);
}

static const int kSilverColor = 4; // Metallic Silver
static const int kSavedModSlots[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15, 16, 23, 24 };
static constexpr int kSavedModSlotCount = static_cast<int>(sizeof(kSavedModSlots) / sizeof(kSavedModSlots[0]));

struct ColorPreset {
    int id;
    const char* name;
    int price;
};
static const ColorPreset kColorPresets[] = {
    { 4, "Silver", 8000 },
    { 0, "Rash (Black)", 12000 },
    { 111, "Spi (White)", 14000 },
    { 27, "Sur (Red)", 16000 },
    { 64, "Shin (Blue)", 18000 },
    { 70, "Shini Kal", 20000 },
    { 50, "Sawz (Green)", 22000 },
    { 88, "Zard (Yellow)", 25000 },
    { 38, "Prtaqali", 28000 },
    { 71, "Banawshayi", 32000 },
    { 120, "Chrome", 45000 },
    { 158, "Zerin (Gold)", 55000 }
};
static constexpr int kColorPresetCount = static_cast<int>(sizeof(kColorPresets) / sizeof(kColorPresets[0]));

static std::string DefaultSilverTune() {
    std::ostringstream oss;
    oss << kSilverColor << "," << kSilverColor << "," << kSilverColor << "," << kSilverColor
        << ",-1,0,0";
    for (int i = 0; i < kSavedModSlotCount; ++i) oss << ",-1";
    return oss.str();
}

static std::string CaptureVehicleTune(Vehicle v) {
    if (v == 0) return DefaultSilverTune();
    int p = kSilverColor, s = kSilverColor, pearl = kSilverColor, wheel = kSilverColor;
    GetVehicleColours(v, &p, &s);
    GetVehicleExtraColours(v, &pearl, &wheel);
    int tint = GetVehicleWindowTint(v);
    int turbo = IsToggleModOn(v, 18);
    int xenon = IsToggleModOn(v, 22);
    std::ostringstream oss;
    oss << p << "," << s << "," << pearl << "," << wheel
        << "," << tint << "," << turbo << "," << xenon;
    for (int i = 0; i < kSavedModSlotCount; ++i) {
        oss << "," << GetVehicleMod(v, kSavedModSlots[i]);
    }
    return oss.str();
}

static void ApplyVehicleTune(Vehicle v, const std::string& tuneStr) {
    if (v == 0) return;
    std::string raw = tuneStr.empty() ? DefaultSilverTune() : tuneStr;
    std::vector<int> vals;
    std::stringstream ss(raw);
    std::string tok;
    while (std::getline(ss, tok, ',')) {
        vals.push_back(std::atoi(tok.c_str()));
    }
    SetVehicleModKit(v, 0);
    int p = (vals.size() > 0) ? vals[0] : kSilverColor;
    int s = (vals.size() > 1) ? vals[1] : kSilverColor;
    int pearl = (vals.size() > 2) ? vals[2] : kSilverColor;
    int wheel = (vals.size() > 3) ? vals[3] : kSilverColor;
    SetVehicleColours(v, p, s);
    SetVehicleExtraColours(v, pearl, wheel);
    if (vals.size() > 4 && vals[4] >= 0) SetVehicleWindowTint(v, vals[4]);
    if (vals.size() > 5) ToggleVehicleMod(v, 18, vals[5] ? 1 : 0);
    if (vals.size() > 6) ToggleVehicleMod(v, 22, vals[6] ? 1 : 0);
    for (int i = 0; i < kSavedModSlotCount; ++i) {
        std::size_t idx = static_cast<std::size_t>(7 + i);
        if (idx < vals.size() && vals[idx] >= 0) {
            SetVehicleMod(v, kSavedModSlots[i], vals[idx], 0);
        }
    }
}
struct ParkingSpot {
    Vec3 pos;
    float heading;
};
static const ParkingSpot kParkings[] = {
    { { -42.5f, -1077.5f, 26.8f }, 70.0f },
    { { 232.0f, -791.0f, 30.6f }, 160.0f },
    { { -1178.0f, -891.0f, 13.8f }, 300.0f },
    { { -1646.0f, -1008.0f, 13.0f }, 50.0f },
    { { -710.0f, -150.0f, 37.4f }, 120.0f },
    { { 374.0f, 265.0f, 103.0f }, 340.0f },
    { { 1148.0f, -315.0f, 69.2f }, 100.0f },
    { { 845.0f, -1035.0f, 27.6f }, 0.0f },
    { { -1028.0f, -2732.0f, 20.1f }, 240.0f },
    { { 1728.0f, 3315.0f, 41.2f }, 195.0f },
    { { 1966.0f, 3748.0f, 32.3f }, 30.0f },
    { { -115.0f, 6462.0f, 31.6f }, 45.0f }
};

static const Vec3 kDealerGarage = { -44.2f, -1097.4f, 26.4f };
static const Vec3 kOutsideBuyParking = { -42.5f, -1077.5f, 26.8f };
static const Vec3 kOnlineMarketGreen = { -49.0f, -1080.5f, 26.7f };
static const Vec3 kCustomSpot = { -31.8f, -1089.8f, 26.4f };

static const char* kOwnedFile = "kurdrp_owned_v2.txt";
static const char* kMarketFile = "kurdrp_market.txt";
static const char* kPayoutsFile = "kurdrp_payouts.txt";

struct OwnedCar {
    std::string owner;
    int uid;
    int catalogIdx;
    int spawned;
    std::string tune;
};

struct MarketListing {
    std::string id;
    std::string seller;
    int catalogIdx;
    int price;
    std::string tune;
};

static std::vector<OwnedCar> gOwnedCache;
static bool gOwnedLoaded = false;

static int CatalogCount() {
    return static_cast<int>(sizeof(kCatalog) / sizeof(kCatalog[0]));
}

static std::string GenerateListingId() {
    static unsigned long seq = 0;
    ++seq;
    char buf[96];
    unsigned long long now = static_cast<unsigned long long>(GetTickCount64());
    Hash accHash = Joaat(MyAccountId().c_str());
    std::snprintf(buf, sizeof(buf), "%08X_%llu_%lu", accHash, now, seq);
    return std::string(buf);
}

static std::vector<OwnedCar> LoadAllOwnedRecords() {
    if (gOwnedLoaded) return gOwnedCache;
    std::vector<OwnedCar> out;
    std::ifstream in(DataPath(kOwnedFile));
    std::string line;
    int count = CatalogCount();
    std::string acc = MyAccountId();
    while (std::getline(in, line)) {
        line = TrimLine(line);
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string p1, p2, p3, p4, p5;
        if (std::getline(ss, p1, '|') &&
            std::getline(ss, p2, '|') &&
            std::getline(ss, p3, '|')) {
            OwnedCar oc;
            oc.tune = DefaultSilverTune();
            if (std::getline(ss, p4, '|')) {
                oc.owner = p1;
                oc.uid = std::atoi(p2.c_str());
                oc.catalogIdx = std::atoi(p3.c_str());
                oc.spawned = std::atoi(p4.c_str()) ? 1 : 0;
                if (std::getline(ss, p5, '|') && !p5.empty()) {
                    oc.tune = TrimLine(p5);
                }
            } else {
                oc.owner = acc;
                oc.uid = std::atoi(p1.c_str());
                oc.catalogIdx = std::atoi(p2.c_str());
                oc.spawned = std::atoi(p3.c_str()) ? 1 : 0;
            }
            if (oc.uid > 0 && oc.catalogIdx >= 0 && oc.catalogIdx < count) {
                out.push_back(oc);
            }
        }
    }
    gOwnedCache = out;
    gOwnedLoaded = true;
    return gOwnedCache;
}

static void SaveAllOwnedRecords(const std::vector<OwnedCar>& list) {
    gOwnedCache = list;
    gOwnedLoaded = true;
    std::ostringstream oss;
    for (const auto& oc : list) {
        std::string t = oc.tune.empty() ? DefaultSilverTune() : oc.tune;
        oss << oc.owner << "|" << oc.uid << "|" << oc.catalogIdx << "|" << (oc.spawned ? 1 : 0) << "|" << t << "\n";
    }
    WriteFileSafe(DataPath(kOwnedFile), oss.str());
}

static std::vector<OwnedCar> LoadOwnedCars() {
    std::string acc = MyAccountId();
    std::string me = MyPlayerName();
    std::vector<OwnedCar> all = LoadAllOwnedRecords();
    std::vector<OwnedCar> mine;
    for (const auto& oc : all) {
        if (oc.owner == acc || oc.owner == me) mine.push_back(oc);
    }
    return mine;
}

static int AddOwnedCar(int catalogIdx, int initialSpawned, const std::string& tune = "") {
    std::vector<OwnedCar> list = LoadAllOwnedRecords();
    int nextUid = 1;
    for (const auto& oc : list) {
        if (oc.uid >= nextUid) nextUid = oc.uid + 1;
    }
    std::string t = tune.empty() ? DefaultSilverTune() : tune;
    list.push_back({ MyAccountId(), nextUid, catalogIdx, initialSpawned ? 1 : 0, t });
    SaveAllOwnedRecords(list);
    return nextUid;
}

static void UpdateOwnedCarTune(int uid, const std::string& tune) {
    if (uid <= 0 || tune.empty()) return;
    std::vector<OwnedCar> list = LoadAllOwnedRecords();
    for (auto& oc : list) {
        if (oc.uid == uid) {
            if (oc.tune != tune) {
                oc.tune = tune;
                SaveAllOwnedRecords(list);
            }
            return;
        }
    }
}

static bool RemoveOwnedCarByUid(int uid) {
    std::vector<OwnedCar> list = LoadAllOwnedRecords();
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (list[i].uid == uid) {
            list.erase(list.begin() + static_cast<std::ptrdiff_t>(i));
            SaveAllOwnedRecords(list);
            return true;
        }
    }
    return false;
}

static std::vector<MarketListing> LoadListings() {
    std::vector<MarketListing> items;
    std::ifstream in(MarketDataPath(kMarketFile));
    std::string line;
    int count = CatalogCount();
    while (std::getline(in, line)) {
        line = TrimLine(line);
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, seller, idxStr, priceStr, tuneStr;
        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, seller, '|') &&
            std::getline(ss, idxStr, '|') &&
            std::getline(ss, priceStr, '|')) {
            MarketListing l;
            l.id = TrimLine(idStr);
            l.seller = TrimLine(seller);
            l.catalogIdx = std::atoi(idxStr.c_str());
            l.price = std::atoi(priceStr.c_str());
            l.tune = DefaultSilverTune();
            if (std::getline(ss, tuneStr, '|') && !tuneStr.empty()) {
                l.tune = TrimLine(tuneStr);
            }
            if (!l.id.empty() && l.catalogIdx >= 0 && l.catalogIdx < count) {
                const CarEntry& c = kCatalog[l.catalogIdx];
                l.price = std::clamp(l.price, c.minPrice, c.maxPrice);
                items.push_back(l);
            }
        }
    }
    return items;
}
static void SaveListings(const std::vector<MarketListing>& items) {
    std::ostringstream oss;
    for (const auto& l : items) {
        std::string t = l.tune.empty() ? DefaultSilverTune() : l.tune;
        oss << l.id << "|" << l.seller << "|" << l.catalogIdx << "|" << l.price << "|" << t << "\n";
    }
    WriteFileSafe(MarketDataPath(kMarketFile), oss.str());
}

static bool RemoveListingById(const std::string& listingId, MarketListing* outRemoved = nullptr) {
    std::vector<MarketListing> fresh = LoadListings();
    for (std::size_t i = 0; i < fresh.size(); ++i) {
        if (fresh[i].id == listingId) {
            if (outRemoved) *outRemoved = fresh[i];
            fresh.erase(fresh.begin() + static_cast<std::ptrdiff_t>(i));
            SaveListings(fresh);
            return true;
        }
    }
    return false;
}

static void QueueSellerPayout(const std::string& seller, int amount) {
    if (amount <= 0) return;
    std::string path = MarketDataPath(kPayoutsFile);
    std::ostringstream oss;
    {
        std::ifstream in(path);
        std::string line;
        while (std::getline(in, line)) {
            line = TrimLine(line);
            if (!line.empty()) oss << line << "\n";
        }
    }
    oss << seller << "|" << amount << "\n";
    WriteFileSafe(path, oss.str());
}

static void ClaimMyPayouts() {
    std::string acc = MyAccountId();
    std::string me = MyPlayerName();
    std::string path = MarketDataPath(kPayoutsFile);
    std::ifstream in(path);
    if (!in.is_open()) return;
    std::vector<std::string> remaining;
    std::string line;
    long long gained = 0;
    while (std::getline(in, line)) {
        line = TrimLine(line);
        if (line.empty()) continue;
        std::size_t sep = line.find('|');
        if (sep == std::string::npos) continue;
        std::string who = TrimLine(line.substr(0, sep));
        int amt = std::atoi(line.substr(sep + 1).c_str());
        if ((who == acc || who == me) && amt > 0) {
            gained += amt;
        } else {
            remaining.push_back(line);
        }
    }
    in.close();
    if (gained > 0) {
        long long total = static_cast<long long>(GetCash()) + gained;
        if (total > INT_MAX) total = INT_MAX;
        SetCash(static_cast<int>(total));
        std::ostringstream oss;
        for (const auto& r : remaining) oss << r << "\n";
        WriteFileSafe(path, oss.str());
        char msg[160];
        std::snprintf(msg, sizeof(msg), "~g~[ONLINE BAZAR] ~w~+$%lld hatwa sar cash-akat!", gained);
        Notify(msg);
    }
}

static void ClearPreview(Vehicle& veh) {
    if (veh != 0) {
        Ped ped = PlayerPedId();
        if (GetVehiclePedIsIn(ped, 0) == veh) {
            Vec3 vp = GetEntityCoords(veh);
            SetEntityCoordsNoOffset(ped, vp.x + 2.2f, vp.y, vp.z + 0.5f);
        }
        SetEntityAsMissionEntity(veh, 1, 1);
        DeleteVehicle(&veh);
        veh = 0;
    }
}

static Vehicle SpawnCarAt(const char* modelName, const Vec3& pos, float heading, bool putInside, bool asPreview, const std::string& tune = "") {
    Hash h = Joaat(modelName);
    RequestModel(h);
    if (!HasModelLoaded(h)) {
        if (asPreview) return 0;
        ULONGLONG start = GetTickCount64();
        while (!HasModelLoaded(h) && (GetTickCount64() - start < 4500)) {
            scriptWait(10);
        }
        if (!HasModelLoaded(h)) {
            Notify("~r~[CAR] ~w~Model load nabu, dubara bka!");
            return 0;
        }
    }
    Vehicle v = CreateVehicle(h, pos.x, pos.y, pos.z, heading, 0, 0);
    if (v != 0) {
        SetEntityAsMissionEntity(v, 1, 1);
        SetVehicleOnGroundProperly(v);
        ApplyVehicleTune(v, tune);
        if (asPreview) {
            FreezeEntityPosition(v, 1);
            SetEntityCollision(v, 0, 0);
        } else if (putInside) {
            SetPedIntoVehicle(PlayerPedId(), v, -1);
        }
    }
    SetModelAsNoLongerNeeded(h);
    return v;
}

static void DrawStatBar(const char* title, float ratio, float x, float y) {
    float r = std::clamp(ratio, 0.0f, 1.0f);
    DrawText2D(title, x, y - 0.008f, 0.27f, 225, 225, 235, 255);
    float barX = x + 0.145f;
    float barW = 0.14f;
    DrawRect(barX, y + 0.005f, barW, 0.013f, 40, 44, 54, 220);
    float fillW = barW * r;
    DrawRect(barX - (barW - fillW) * 0.5f, y + 0.005f, fillW, 0.013f, 60, 210, 255, 240);
}
static void DrawCarSpecsPanel(int catalogIdx) {
    const CarEntry& c = kCatalog[catalogIdx];
    const char* firstDict = (c.price >= 75000) ? "lgm_default" : "sssa_default";
    const char* secondDict = (c.price >= 75000) ? "sssa_default" : "lgm_default";
    RequestStreamedTextureDict("lgm_default", 0);
    RequestStreamedTextureDict("sssa_default", 0);

    DrawRect(0.76f, 0.255f, 0.25f, 0.185f, 12, 14, 20, 235);
    if (HasTextureInDict(firstDict, c.model)) {
        DrawSprite(firstDict, c.model, 0.76f, 0.255f, 0.235f, 0.165f, 0.0f, 255, 255, 255, 255);
    } else if (HasTextureInDict(secondDict, c.model)) {
        DrawSprite(secondDict, c.model, 0.76f, 0.255f, 0.235f, 0.165f, 0.0f, 255, 255, 255, 255);
    } else if (HasStreamedTextureDictLoaded(firstDict)) {
        DrawSprite(firstDict, c.model, 0.76f, 0.255f, 0.235f, 0.165f, 0.0f, 255, 255, 255, 255);
    } else {
        DrawText2D("Loading image...", 0.705f, 0.245f, 0.28f, 190, 195, 210, 255);
    }

    Hash h = Joaat(c.model);
    float spd = GetModelMaxSpeed(h) / 55.0f;
    float acc = GetModelAccel(h) / 0.45f;
    float brk = GetModelMaxBraking(h) / 1.4f;
    float trc = GetModelMaxTraction(h) / 3.0f;

    DrawRect(0.76f, 0.48f, 0.25f, 0.25f, 12, 14, 20, 225);
    DrawText2D(c.label, 0.648f, 0.370f, 0.32f, 255, 220, 70, 255);
    DrawStatBar("Top Speed", spd, 0.648f, 0.425f);
    DrawStatBar("Acceleration", acc, 0.648f, 0.468f);
    DrawStatBar("Braking", brk, 0.648f, 0.511f);
    DrawStatBar("Traction", trc, 0.648f, 0.554f);
}

static void CreateAllMapBlips() {
    Blip dealer = AddBlipForCoord(kDealerGarage.x, kDealerGarage.y, kDealerGarage.z);
    SetBlipSprite(dealer, 225);
    SetBlipColour(dealer, 2);
    SetBlipAsShortRange(dealer, 0);
    SetBlipName(dealer, "Garage Krin");

    Blip market = AddBlipForCoord(kOnlineMarketGreen.x, kOnlineMarketGreen.y, kOnlineMarketGreen.z);
    SetBlipSprite(market, 523);
    SetBlipColour(market, 2);
    SetBlipAsShortRange(market, 0);
    SetBlipName(market, "Bazary Online (Min/Max)");

    Blip custom = AddBlipForCoord(kCustomSpot.x, kCustomSpot.y, kCustomSpot.z);
    SetBlipSprite(custom, 72);
    SetBlipColour(custom, 5);
    SetBlipAsShortRange(custom, 0);
    SetBlipName(custom, "Custom Sayara");

    for (const auto& s : kParkings) {
        Blip b = AddBlipForCoord(s.pos.x, s.pos.y, s.pos.z);
        SetBlipSprite(b, 357);
        SetBlipColour(b, 3);
        SetBlipAsShortRange(b, 0);
        SetBlipName(b, "P");
    }
}

static bool KeyTap(int vk, ULONGLONG& lastTap) {
    ULONGLONG now = GetTickCount64();
    if ((GetAsyncKeyState(vk) & 0x8000) && (now - lastTap > 160)) {
        lastTap = now;
        return true;
    }
    return false;
}

static void ScriptMain() {
    CreateAllMapBlips();
    RequestStreamedTextureDict("lgm_default", 0);
    RequestStreamedTextureDict("sssa_default", 0);

    const int kCatalogCount = CatalogCount();
    const int kParkingCount = static_cast<int>(sizeof(kParkings) / sizeof(kParkings[0]));

    std::vector<std::pair<int, Vehicle>> spawnedByUid;
    auto GetSpawnedVeh = [&](int uid) -> Vehicle {
        for (const auto& kv : spawnedByUid) {
            if (kv.first == uid) return kv.second;
        }
        return 0;
    };
    auto SetSpawnedVeh = [&](int uid, Vehicle v) {
        for (auto& kv : spawnedByUid) {
            if (kv.first == uid) {
                kv.second = v;
                return;
            }
        }
        spawnedByUid.push_back({ uid, v });
    };
    auto FindUidByVeh = [&](Vehicle v) -> int {
        if (v == 0) return -1;
        for (const auto& kv : spawnedByUid) {
            if (kv.second == v) return kv.first;
        }
        return -1;
    };

    int menuMode = 0;
    int marketStage = 0;
    int selected = 0;
    int activeParking = 0;
    int sellPrice = 0;
    int lastSellUid = -1;
    int previewIdx = -1;
    std::string previewTune;
    Vehicle previewVeh = 0;
    float previewHeading = 70.0f;
    ULONGLONG lastKey = 0;
    ULONGLONG lastPayoutCheck = 0;
    ULONGLONG lastMarketRefresh = 0;
    std::vector<MarketListing> cachedListings;

    while (true) {
        scriptWait(0);

        ULONGLONG now = GetTickCount64();
        if (now - lastPayoutCheck > 2000) {
            lastPayoutCheck = now;
            ClaimMyPayouts();
        }

        Ped ped = PlayerPedId();
        Vec3 pPos = GetEntityCoords(ped);
        Vehicle curVeh = GetVehiclePedIsIn(ped, 0);

        if (Dist(pPos, kDealerGarage) < 120.0f) {
            DrawMarker(25, kDealerGarage.x, kDealerGarage.y, kDealerGarage.z - 0.90f, 3.0f, 3.0f, 1.0f, 0, 220, 90, 210);
        }

        if (Dist(pPos, kOnlineMarketGreen) < 120.0f) {
            DrawMarker(25, kOnlineMarketGreen.x, kOnlineMarketGreen.y, kOnlineMarketGreen.z - 0.90f, 3.4f, 3.4f, 1.0f, 0, 255, 80, 230);
            DrawMarker(1, kOnlineMarketGreen.x, kOnlineMarketGreen.y, kOnlineMarketGreen.z - 0.95f, 2.8f, 2.8f, 1.4f, 0, 230, 80, 140);
        }

        if (Dist(pPos, kCustomSpot) < 120.0f) {
            DrawMarker(25, kCustomSpot.x, kCustomSpot.y, kCustomSpot.z - 0.90f, 3.4f, 3.4f, 1.0f, 255, 200, 40, 230);
            DrawMarker(1, kCustomSpot.x, kCustomSpot.y, kCustomSpot.z - 0.95f, 2.8f, 2.8f, 1.3f, 255, 190, 30, 140);
        }

        int nearParking = -1;
        for (int i = 0; i < kParkingCount; ++i) {
            float d = Dist(pPos, kParkings[i].pos);
            if (d < 120.0f) {
                DrawMarker(25, kParkings[i].pos.x, kParkings[i].pos.y, kParkings[i].pos.z - 0.90f, 3.0f, 3.0f, 1.0f, 50, 160, 255, 210);
            }
            if (d < 3.2f) nearParking = i;
        }

        bool padA = ControlJustPressed(2, 201) || ControlJustPressed(0, 201);
        bool padX = ControlJustPressed(2, 203);
        bool gasRT = ControlJustPressed(0, 71) || ControlJustPressed(2, 71);
        bool moveUp = ControlJustPressed(2, 188) || KeyTap(VK_UP, lastKey) || KeyTap('W', lastKey);
        bool moveDn = ControlJustPressed(2, 187) || KeyTap(VK_DOWN, lastKey) || KeyTap('S', lastKey);
        bool moveLt = ControlJustPressed(2, 189) || KeyTap(VK_LEFT, lastKey);
        bool moveRt = ControlJustPressed(2, 190) || KeyTap(VK_RIGHT, lastKey);

        if (menuMode == 0) {
            if (curVeh != 0 && Dist(GetEntityCoords(curVeh), kCustomSpot) < 3.6f) {
                DrawText2D("~y~[A / E]~w~ Custom Sayara (Rang / Hez / Juankari)", 0.27f, 0.86f, 0.36f, 255, 255, 255, 255);
                if (padA || KeyTap('E', lastKey)) {
                    SetVehicleModKit(curVeh, 0);
                    menuMode = 4;
                    selected = 0;
                }
            } else if (Dist(pPos, kDealerGarage) < 3.2f) {
                DrawText2D("~g~[A / E]~w~ Garage Krini Sayara (FiveM View)", 0.33f, 0.86f, 0.38f, 255, 255, 255, 255);
                if (padA || KeyTap('E', lastKey)) {
                    menuMode = 1;
                    selected = 0;
                    previewIdx = -1;
                }
            } else if (Dist(pPos, kOnlineMarketGreen) < 3.4f) {
                DrawText2D("~g~[A / E]~w~ Krin/Froshtn | ~g~[RT / GAS]~w~ Froshtn", 0.28f, 0.86f, 0.36f, 255, 255, 255, 255);
                if (gasRT) {
                    menuMode = 3;
                    marketStage = 2;
                    selected = 0;
                    lastSellUid = -1;
                    previewIdx = -1;
                } else if (padA || KeyTap('E', lastKey)) {
                    menuMode = 3;
                    marketStage = 0;
                    selected = 0;
                    lastSellUid = -1;
                    previewIdx = -1;
                    lastMarketRefresh = 0;
                }
            } else if (nearParking != -1) {
                DrawText2D("~b~[A / E]~w~ Parking (Sayarakani Xot)", 0.35f, 0.86f, 0.38f, 255, 255, 255, 255);
                if (padA || KeyTap('E', lastKey)) {
                    activeParking = nearParking;
                    menuMode = 2;
                    selected = 0;
                    previewIdx = -1;
                }
            }
            continue;
        }
        if (padX || KeyTap(VK_BACK, lastKey) || KeyTap(VK_ESCAPE, lastKey)) {
            ClearPreview(previewVeh);
            previewIdx = -1;
            previewTune.clear();
            if (menuMode == 3 && marketStage != 0) {
                marketStage = 0;
                selected = 0;
                lastSellUid = -1;
            } else {
                menuMode = 0;
            }
            continue;
        }

        auto UpdateLivePreview = [&](int catIdx, const std::string& tune = "") {
            if (catIdx < 0 || catIdx >= kCatalogCount) return;
            std::string useTune = tune.empty() ? DefaultSilverTune() : tune;
            Vec3 fwd = GetEntityForwardVector(ped);
            Vec3 spot = { pPos.x + fwd.x * 4.2f, pPos.y + fwd.y * 4.2f, pPos.z };
            if (previewIdx != catIdx || previewTune != useTune) {
                ClearPreview(previewVeh);
                previewIdx = catIdx;
                previewTune = useTune;
            }
            if (previewVeh == 0) {
                previewVeh = SpawnCarAt(kCatalog[catIdx].model, spot, previewHeading, false, true, useTune);
            }
            if (previewVeh != 0) {
                previewHeading += 0.45f;
                if (previewHeading >= 360.0f) previewHeading -= 360.0f;
                SetEntityHeading(previewVeh, previewHeading);
            }
        };

        if (menuMode == 1) {
            if (moveUp) selected = (selected - 1 + kCatalogCount) % kCatalogCount;
            if (moveDn) selected = (selected + 1) % kCatalogCount;

            UpdateLivePreview(selected, DefaultSilverTune());

            DrawRect(0.165f, 0.675f, 0.28f, 0.50f, 12, 14, 20, 228);
            DrawText2D("GARAGE SAYARA (KRIN)", 0.040f, 0.435f, 0.34f, 80, 255, 130, 255);

            int start = (selected / 10) * 10;
            int end = (std::min)(start + 10, kCatalogCount);
            float y = 0.482f;
            for (int i = start; i < end; ++i) {
                char row[160];
                std::snprintf(row, sizeof(row), "%s%s - $%d",
                    (i == selected ? "> " : "  "), kCatalog[i].label, kCatalog[i].price);
                DrawText2D(row, 0.040f, y, 0.28f,
                    i == selected ? 255 : 220,
                    i == selected ? 225 : 220,
                    i == selected ? 60 : 220, 255);
                y += 0.034f;
            }

            char cashInfo[160];
            std::snprintf(cashInfo, sizeof(cashInfo), "Cash: $%d | Min: $%d | Max: $%d",
                GetCash(), kCatalog[selected].minPrice, kCatalog[selected].maxPrice);
            DrawText2D(cashInfo, 0.040f, 0.835f, 0.25f, 150, 225, 255, 255);
            DrawText2D("[A / ENTER] Krin | [X] Laydan", 0.040f, 0.868f, 0.25f, 205, 205, 205, 255);

            DrawCarSpecsPanel(selected);

            if (padA || KeyTap(VK_RETURN, lastKey)) {
                int cash = GetCash();
                const CarEntry& c = kCatalog[selected];
                if (cash >= c.price) {
                    ClearPreview(previewVeh);
                    previewIdx = -1;
                    previewTune.clear();
                    std::string silver = DefaultSilverTune();
                    Vehicle v = SpawnCarAt(c.model, kOutsideBuyParking, 70.0f, true, false, silver);
                    if (v != 0) {
                        SetCash(cash - c.price);
                        int uid = AddOwnedCar(selected, 0, silver);
                        SetSpawnedVeh(uid, v);
                        Notify("~g~[GARAGE] ~w~Sayarakat kri w la account-akat xazn bu!");
                        menuMode = 0;
                    }
                } else {
                    Notify("~r~[GARAGE] ~w~Paray girfant tawaw niya!");
                }
            }
        } else if (menuMode == 2) {
            std::vector<OwnedCar> parked = LoadOwnedCars();
            int ownCount = static_cast<int>(parked.size());
            if (ownCount > 0) {
                if (selected < 0) selected = 0;
                selected %= ownCount;
                if (moveUp) selected = (selected - 1 + ownCount) % ownCount;
                if (moveDn) selected = (selected + 1) % ownCount;
            } else {
                selected = 0;
            }

            DrawRect(0.47f, 0.48f, 0.28f, 0.48f, 12, 14, 20, 228);
            DrawText2D("PARKING (1x SPAWN)", 0.345f, 0.255f, 0.35f, 90, 190, 255, 255);

            float y = 0.305f;
            if (ownCount == 0) {
                DrawText2D("Hich sayarayaki amada niya.", 0.345f, y, 0.30f, 210, 210, 210, 255);
            } else {
                int start = (selected / 8) * 8;
                int end = (std::min)(start + 8, ownCount);
                for (int i = start; i < end; ++i) {
                    const CarEntry& c = kCatalog[parked[i].catalogIdx];
                    char row[160];
                    std::snprintf(row, sizeof(row), "%s#%d %s",
                        (i == selected ? "> " : "  "), parked[i].uid, c.label);
                    DrawText2D(row, 0.345f, y, 0.30f,
                        i == selected ? 255 : 220,
                        i == selected ? 225 : 220,
                        i == selected ? 60 : 220, 255);
                    y += 0.036f;
                }
                UpdateLivePreview(parked[selected].catalogIdx, parked[selected].tune);
                DrawCarSpecsPanel(parked[selected].catalogIdx);
            }
            DrawText2D("[DOWN] Gorin | [A/E] Spawn | [X] Laydan", 0.345f, 0.655f, 0.25f, 205, 205, 205, 255);

            if ((padA || KeyTap(VK_RETURN, lastKey) || KeyTap('E', lastKey)) && ownCount > 0) {
                OwnedCar chosen = parked[selected];
                ClearPreview(previewVeh);
                previewIdx = -1;
                previewTune.clear();
                Vehicle oldVeh = GetSpawnedVeh(chosen.uid);
                if (oldVeh != 0) {
                    ClearPreview(oldVeh);
                    SetSpawnedVeh(chosen.uid, 0);
                }
                const ParkingSpot& sp = kParkings[activeParking];
                Vehicle v = SpawnCarAt(kCatalog[chosen.catalogIdx].model, sp.pos, sp.heading, true, false, chosen.tune);
                if (v != 0) {
                    SetSpawnedVeh(chosen.uid, v);
                    Notify("~b~[PARKING] ~w~Sayarakat yakjar spawn kra!");
                    menuMode = 0;
                }
            }
        }
        else if (menuMode == 3) {
            DrawRect(0.47f, 0.48f, 0.32f, 0.54f, 12, 14, 20, 228);
            std::string acc = MyAccountId();
            std::string me = MyPlayerName();

            if (marketStage == 0) {
                if (selected < 0) selected = 0;
                selected %= 2;
                if (moveUp || moveDn) selected = 1 - selected;

                DrawText2D("ONLINE BAZAR", 0.322f, 0.225f, 0.34f, 80, 255, 110, 255);
                DrawText2D(selected == 0 ? "> 1. KRIN (Sayaray Xalk)" : "  1. KRIN (Sayaray Xalk)",
                    0.325f, 0.330f, 0.32f,
                    selected == 0 ? 255 : 220,
                    selected == 0 ? 225 : 220,
                    selected == 0 ? 60 : 220, 255);
                DrawText2D(selected == 1 ? "> 2. FROSHTN (Sayarakani Xot)" : "  2. FROSHTN (Sayarakani Xot)",
                    0.325f, 0.385f, 0.32f,
                    selected == 1 ? 255 : 220,
                    selected == 1 ? 225 : 220,
                    selected == 1 ? 60 : 220, 255);
                DrawText2D("[A / ENTER] Krdnawa | [X] Laydan", 0.325f, 0.675f, 0.26f, 205, 205, 205, 255);

                if (padA || KeyTap(VK_RETURN, lastKey)) {
                    marketStage = (selected == 0) ? 1 : 2;
                    selected = 0;
                    lastSellUid = -1;
                    lastMarketRefresh = 0;
                }
            } else if (marketStage == 1) {
                DrawText2D("ONLINE BAZAR - [KRIN]", 0.322f, 0.225f, 0.32f, 80, 255, 110, 255);
                if (lastMarketRefresh == 0 || (now - lastMarketRefresh > 1500)) {
                    lastMarketRefresh = now;
                    cachedListings = LoadListings();
                }
                std::vector<MarketListing>& listings = cachedListings;
                int listCount = static_cast<int>(listings.size());
                if (listCount > 0) {
                    if (selected < 0) selected = 0;
                    selected %= listCount;
                    if (moveUp) selected = (selected - 1 + listCount) % listCount;
                    if (moveDn) selected = (selected + 1) % listCount;
                } else {
                    selected = 0;
                }

                float y = 0.275f;
                if (listCount == 0) {
                    DrawText2D("Hich sayarayak bo froshtn niya.", 0.325f, y, 0.30f, 210, 210, 210, 255);
                } else {
                    int start = (selected / 8) * 8;
                    int end = (std::min)(start + 8, listCount);
                    for (int i = start; i < end; ++i) {
                        const MarketListing& it = listings[i];
                        bool isMine = (it.seller == acc || it.seller == me);
                        char row[192];
                        if (isMine) {
                            std::snprintf(row, sizeof(row), "%s%s - $%d [Sayarakay To]",
                                (i == selected ? "> " : "  "), kCatalog[it.catalogIdx].label, it.price);
                        } else {
                            std::snprintf(row, sizeof(row), "%s%s - $%d (%s)",
                                (i == selected ? "> " : "  "), kCatalog[it.catalogIdx].label, it.price, it.seller.c_str());
                        }
                        DrawText2D(row, 0.325f, y, 0.27f,
                            i == selected ? 255 : (isMine ? 120 : 220),
                            i == selected ? 225 : (isMine ? 255 : 220),
                            i == selected ? 60 : (isMine ? 160 : 220), 255);
                        y += 0.036f;
                    }
                    UpdateLivePreview(listings[selected].catalogIdx, listings[selected].tune);
                    DrawCarSpecsPanel(listings[selected].catalogIdx);
                }
                DrawText2D("[A/ENTER] Krin yan Garanaway Sayarakay To | [X] Laydan", 0.325f, 0.665f, 0.23f, 205, 205, 205, 255);

                if ((padA || KeyTap(VK_RETURN, lastKey)) && listCount > 0) {
                    MarketListing chosen = listings[selected];
                    if (chosen.seller == acc || chosen.seller == me) {
                        MarketListing removed;
                        if (RemoveListingById(chosen.id, &removed)) {
                            AddOwnedCar(removed.catalogIdx, 0, removed.tune);
                            lastMarketRefresh = 0;
                            Notify("~g~[ONLINE BAZAR] ~w~Pashgaz buitawa, sayarakay to garayawa account-akat!");
                        } else {
                            lastMarketRefresh = 0;
                            Notify("~r~[ONLINE BAZAR] ~w~Am sayaraya pesh to froshrawa!");
                        }
                    } else {
                        int cash = GetCash();
                        if (cash >= chosen.price) {
                            MarketListing removed;
                            if (RemoveListingById(chosen.id, &removed)) {
                                ClearPreview(previewVeh);
                                previewIdx = -1;
                                previewTune.clear();
                                Vehicle v = SpawnCarAt(kCatalog[removed.catalogIdx].model, kOutsideBuyParking, 70.0f, true, false, removed.tune);
                                if (v != 0) {
                                    SetCash(cash - removed.price);
                                    QueueSellerPayout(removed.seller, removed.price);
                                    int uid = AddOwnedCar(removed.catalogIdx, 0, removed.tune);
                                    SetSpawnedVeh(uid, v);
                                    lastMarketRefresh = 0;
                                    Notify("~g~[ONLINE BAZAR] ~w~Sayarakat kri, la account-akat xazn bu!");
                                    menuMode = 0;
                                } else {
                                    std::vector<MarketListing> restore = LoadListings();
                                    restore.push_back(removed);
                                    SaveListings(restore);
                                    lastMarketRefresh = 0;
                                }
                            } else {
                                lastMarketRefresh = 0;
                                Notify("~r~[ONLINE BAZAR] ~w~Am sayaraya pesh to kirdrawa!");
                            }
                        } else {
                            Notify("~r~[ONLINE BAZAR] ~w~Paray girfant tawaw niya!");
                        }
                    }
                }
            }
            else {
                DrawText2D("ONLINE BAZAR - [FROSHTN]", 0.322f, 0.225f, 0.32f, 80, 255, 110, 255);
                std::vector<OwnedCar> parked = LoadOwnedCars();
                int ownCount = static_cast<int>(parked.size());
                if (ownCount > 0) {
                    if (selected < 0) selected = 0;
                    selected %= ownCount;
                    if (moveUp) selected = (selected - 1 + ownCount) % ownCount;
                    if (moveDn) selected = (selected + 1) % ownCount;
                } else {
                    selected = 0;
                }

                float y = 0.275f;
                if (ownCount == 0) {
                    DrawText2D("Hich sayarayakt niya bo froshtn.", 0.325f, y, 0.30f, 210, 210, 210, 255);
                } else {
                    int start = (selected / 8) * 8;
                    int end = (std::min)(start + 8, ownCount);
                    for (int i = start; i < end; ++i) {
                        const CarEntry& c = kCatalog[parked[i].catalogIdx];
                        char row[192];
                        std::snprintf(row, sizeof(row), "%s#%d %s",
                            (i == selected ? "> " : "  "), parked[i].uid, c.label);
                        DrawText2D(row, 0.325f, y, 0.29f,
                            i == selected ? 255 : 220,
                            i == selected ? 225 : 220,
                            i == selected ? 60 : 220, 255);
                        y += 0.036f;
                    }

                    const OwnedCar& selCar = parked[selected];
                    const CarEntry& ce = kCatalog[selCar.catalogIdx];
                    if (lastSellUid != selCar.uid) {
                        lastSellUid = selCar.uid;
                        sellPrice = ce.price;
                    }
                    sellPrice = std::clamp(sellPrice, ce.minPrice, ce.maxPrice);
                    int step = (std::max)(500, (ce.maxPrice - ce.minPrice) / 20);
                    if (moveLt) sellPrice = (std::max)(ce.minPrice, sellPrice - step);
                    if (moveRt) sellPrice = (std::min)(ce.maxPrice, sellPrice + step);

                    UpdateLivePreview(selCar.catalogIdx, selCar.tune);
                    DrawCarSpecsPanel(selCar.catalogIdx);

                    char sellInfo[192];
                    std::snprintf(sellInfo, sizeof(sellInfo), "Nrx: $%d [Min $%d - Max $%d]",
                        sellPrice, ce.minPrice, ce.maxPrice);
                    DrawText2D(sellInfo, 0.325f, 0.615f, 0.27f, 120, 255, 160, 255);
                }
                DrawText2D("[DOWN] Sayara | [LEFT/RIGHT] Nrx", 0.325f, 0.648f, 0.26f, 205, 205, 205, 255);
                DrawText2D("[F / E / A] Froshtn (1x) | [X] Laydan", 0.325f, 0.678f, 0.25f, 205, 205, 205, 255);

                if ((KeyTap('F', lastKey) || KeyTap('E', lastKey) || KeyTap(VK_RETURN, lastKey) || padA) && ownCount > 0) {
                    OwnedCar soldCar = parked[selected];
                    std::string finalTune = soldCar.tune;
                    Vehicle liveVeh = GetSpawnedVeh(soldCar.uid);
                    Vehicle inVeh = GetVehiclePedIsIn(ped, 0);
                    if (liveVeh == 0 && inVeh != 0) {
                        liveVeh = inVeh;
                    }
                    if (liveVeh != 0) {
                        Vec3 vp = GetEntityCoords(liveVeh);
                        if (vp.x != 0.0f || vp.y != 0.0f || vp.z != 0.0f) {
                            finalTune = CaptureVehicleTune(liveVeh);
                        }
                    }
                    if (RemoveOwnedCarByUid(soldCar.uid)) {
                        if (liveVeh != 0) {
                            ClearPreview(liveVeh);
                            SetSpawnedVeh(soldCar.uid, 0);
                        }
                        if (inVeh != 0 && inVeh != liveVeh) {
                            ClearPreview(inVeh);
                        }
                        ClearPreview(previewVeh);
                        previewIdx = -1;
                        previewTune.clear();
                        std::vector<MarketListing> listings = LoadListings();
                        listings.push_back({ GenerateListingId(), acc, soldCar.catalogIdx, sellPrice, finalTune });
                        SaveListings(listings);
                        lastSellUid = -1;
                        lastMarketRefresh = 0;
                        Notify("~g~[ONLINE BAZAR] ~w~Sayarakat danra bo froshtn, la account-akat labra!");
                    }
                }
            }
        }
        else if (menuMode == 4) {
            Vehicle v = GetVehiclePedIsIn(ped, 0);
            if (v == 0 || Dist(GetEntityCoords(v), kCustomSpot) >= 3.8f) {
                menuMode = 0;
                continue;
            }
            const int kCustomItems = 11;
            if (selected < 0) selected = 0;
            selected %= kCustomItems;
            if (moveUp) selected = (selected - 1 + kCustomItems) % kCustomItems;
            if (moveDn) selected = (selected + 1) % kCustomItems;

            int p = kSilverColor, s = kSilverColor, pearl = kSilverColor, wheel = kSilverColor;
            GetVehicleColours(v, &p, &s);
            GetVehicleExtraColours(v, &pearl, &wheel);
            int delta = (moveRt || KeyTap('E', lastKey) || padA) ? 1 : ((moveLt || KeyTap('F', lastKey)) ? -1 : 0);
            bool changed = false;

            auto FindColorIdx = [&](int colId) -> int {
                for (int i = 0; i < kColorPresetCount; ++i) {
                    if (kColorPresets[i].id == colId) return i;
                }
                return 0;
            };
            auto TryChargeCash = [&](int cost) -> bool {
                int cash = GetCash();
                if (cash < cost) {
                    char msg[160];
                    std::snprintf(msg, sizeof(msg), "~r~[CUSTOM] ~w~Paray cash-akat tawaw niya! ($%d pewista)", cost);
                    Notify(msg);
                    return false;
                }
                SetCash(cash - cost);
                return true;
            };
            auto CycleModSlotPaid = [&](int slot, int dir, int basePrice, int perLevelPrice) -> bool {
                int cnt = GetNumVehicleMods(v, slot);
                if (cnt <= 0) return false;
                int cur = GetVehicleMod(v, slot);
                int total = cnt + 1;
                int pos = (cur < 0) ? 0 : (cur + 1);
                int nextPos = (pos + dir + total) % total;
                int nextMod = nextPos - 1;
                int cost = (nextMod < 0) ? 0 : (basePrice + (nextMod + 1) * perLevelPrice);
                if (cost > 0 && !TryChargeCash(cost)) return false;
                SetVehicleMod(v, slot, nextMod, 0);
                return true;
            };

            const int kTurboPrice = 65000;
            const int kTintPrices[6] = { 0, 12000, 18000, 26000, 35000, 48000 };

            if (delta != 0) {
                if (selected == 0) {
                    int idx = (FindColorIdx(p) + delta + kColorPresetCount) % kColorPresetCount;
                    int cost = kColorPresets[idx].price;
                    if (TryChargeCash(cost)) {
                        p = kColorPresets[idx].id;
                        pearl = p;
                        SetVehicleColours(v, p, s);
                        SetVehicleExtraColours(v, pearl, wheel);
                        changed = true;
                    }
                } else if (selected == 1) {
                    int idx = (FindColorIdx(s) + delta + kColorPresetCount) % kColorPresetCount;
                    int cost = kColorPresets[idx].price + 4000;
                    if (TryChargeCash(cost)) {
                        s = kColorPresets[idx].id;
                        SetVehicleColours(v, p, s);
                        changed = true;
                    }
                } else if (selected == 2) {
                    int idx = (FindColorIdx(wheel) + delta + kColorPresetCount) % kColorPresetCount;
                    int cost = kColorPresets[idx].price + 6000;
                    if (TryChargeCash(cost)) {
                        wheel = kColorPresets[idx].id;
                        SetVehicleExtraColours(v, pearl, wheel);
                        changed = true;
                    }
                } else if (selected == 3) {
                    changed = CycleModSlotPaid(11, delta, 35000, 15000);
                } else if (selected == 4) {
                    changed = CycleModSlotPaid(12, delta, 24000, 10000);
                } else if (selected == 5) {
                    changed = CycleModSlotPaid(13, delta, 30000, 12000);
                } else if (selected == 6) {
                    changed = CycleModSlotPaid(15, delta, 22000, 9000);
                } else if (selected == 7) {
                    changed = CycleModSlotPaid(16, delta, 40000, 18000);
                } else if (selected == 8) {
                    bool turningOn = !IsToggleModOn(v, 18);
                    if (!turningOn || TryChargeCash(kTurboPrice)) {
                        ToggleVehicleMod(v, 18, turningOn ? 1 : 0);
                        changed = true;
                    }
                } else if (selected == 9) {
                    changed = CycleModSlotPaid(0, delta, 28000, 8500);
                } else if (selected == 10) {
                    int tint = GetVehicleWindowTint(v);
                    if (tint < 0) tint = 0;
                    int nextTint = (tint + delta + 6) % 6;
                    int cost = kTintPrices[nextTint];
                    if (cost == 0 || TryChargeCash(cost)) {
                        SetVehicleWindowTint(v, nextTint);
                        changed = true;
                    }
                }
            }

            if (changed) {
                int uid = FindUidByVeh(v);
                if (uid > 0) {
                    UpdateOwnedCarTune(uid, CaptureVehicleTune(v));
                }
            }

            const char* labels[kCustomItems] = {
                "Rangi Saraki (Primary)",
                "Rangi Dwam (Secondary)",
                "Rangi Tayakan (Wheel)",
                "Motor (Engine)",
                "Brake",
                "Gearbox (Transmission)",
                "Suspension",
                "Armor",
                "Turbo",
                "Spoiler",
                "Shwshai Rash (Tint)"
            };
            int pIdx = FindColorIdx(p);
            int sIdx = FindColorIdx(s);
            int wIdx = FindColorIdx(wheel);
            int engMod = GetVehicleMod(v, 11);
            int brkMod = GetVehicleMod(v, 12);
            int trnMod = GetVehicleMod(v, 13);
            int susMod = GetVehicleMod(v, 15);
            int armMod = GetVehicleMod(v, 16);
            int spMod = GetVehicleMod(v, 0);
            int curTint = GetVehicleWindowTint(v) < 0 ? 0 : (GetVehicleWindowTint(v) % 6);

            char vals[kCustomItems][72];
            std::snprintf(vals[0], sizeof(vals[0]), "%s - $%d", kColorPresets[pIdx].name, kColorPresets[pIdx].price);
            std::snprintf(vals[1], sizeof(vals[1]), "%s - $%d", kColorPresets[sIdx].name, kColorPresets[sIdx].price + 4000);
            std::snprintf(vals[2], sizeof(vals[2]), "%s - $%d", kColorPresets[wIdx].name, kColorPresets[wIdx].price + 6000);
            std::snprintf(vals[3], sizeof(vals[3]), "Asti %d - $%d", engMod + 1, 35000 + (engMod + 2) * 15000);
            std::snprintf(vals[4], sizeof(vals[4]), "Asti %d - $%d", brkMod + 1, 24000 + (brkMod + 2) * 10000);
            std::snprintf(vals[5], sizeof(vals[5]), "Asti %d - $%d", trnMod + 1, 30000 + (trnMod + 2) * 12000);
            std::snprintf(vals[6], sizeof(vals[6]), "Asti %d - $%d", susMod + 1, 22000 + (susMod + 2) * 9000);
            std::snprintf(vals[7], sizeof(vals[7]), "Asti %d - $%d", armMod + 1, 40000 + (armMod + 2) * 18000);
            std::snprintf(vals[8], sizeof(vals[8]), "%s - $%d", IsToggleModOn(v, 18) ? "Chalak" : "Kuzhawawa", kTurboPrice);
            std::snprintf(vals[9], sizeof(vals[9]), "Jori %d - $%d", spMod + 1, 28000 + (spMod + 2) * 8500);
            std::snprintf(vals[10], sizeof(vals[10]), "Asti %d - $%d", curTint, kTintPrices[(curTint + 1) % 6]);

            DrawRect(0.180f, 0.675f, 0.32f, 0.50f, 12, 14, 20, 232);
            DrawText2D("CUSTOM SAYARA (KURDI)", 0.032f, 0.435f, 0.31f, 255, 210, 60, 255);
            float y = 0.478f;
            for (int i = 0; i < kCustomItems; ++i) {
                char row[210];
                std::snprintf(row, sizeof(row), "%s%s: <%s>",
                    (i == selected ? "> " : "  "), labels[i], vals[i]);
                DrawText2D(row, 0.032f, y, 0.23f,
                    i == selected ? 255 : 220,
                    i == selected ? 225 : 220,
                    i == selected ? 60 : 220, 255);
                y += 0.031f;
            }
            char cashRow[120];
            std::snprintf(cashRow, sizeof(cashRow), "Cash: $%d", GetCash());
            DrawText2D(cashRow, 0.032f, 0.824f, 0.24f, 120, 255, 160, 255);
            DrawText2D("[UP/DOWN] Halbzhardn | [LEFT/RIGHT/E/F] Krin | [X] Xazn", 0.032f, 0.858f, 0.19f, 205, 205, 205, 255);
        }
    }
}
BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        gSelfModule = hModule;
        DisableThreadLibraryCalls(hModule);
        scriptRegister(hModule, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(hModule);
    }
    return TRUE;
}
