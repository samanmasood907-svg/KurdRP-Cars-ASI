#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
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
static float GetEntityHeading(Entity e) { return Invoke<float>(0xE83D4F9BA2A38914ULL, e); }
static void SetEntityHeading(Entity e, float heading) { Invoke<void>(0x8E2530AA8ADA980EULL, e, heading); }
static void FreezeEntityPosition(Entity e, int toggle) { Invoke<void>(0x428CA6DBD1094446ULL, e, toggle); }
static void SetEntityCollision(Entity e, int toggle, int keepPhysics) { Invoke<void>(0x1A9205C1B9EE827FULL, e, toggle, keepPhysics); }
static void SetEntityAsMissionEntity(Entity e, int p1, int p2) { Invoke<void>(0xAD738C3085FE7E11ULL, e, p1, p2); }
static int DoesEntityExist(Entity e) { return Invoke<int>(0x7239B21A38F536BAULL, e); }
static Hash GetEntityModelHash(Entity e) { return Invoke<Hash>(0x9F47B058362C84B5ULL, e); }
static void SetVehicleOnGroundProperly(Vehicle v) { Invoke<int>(0x49733E92263139D1ULL, v, 5.0f); }
static void DeleteVehicle(Vehicle* v) { Invoke<void>(0xEA386986E786A54FULL, v); }
static void SetPedIntoVehicle(Ped ped, Vehicle veh, int seat) { Invoke<void>(0xF75B0D629E1C063DULL, ped, veh, seat); }
static void SetVehiclePlate(Vehicle v, const char* text) { Invoke<void>(0x95A88F0B409CDA47ULL, v, text); }
static const char* GetVehiclePlate(Vehicle v) { return Invoke<const char*>(0x7CE1CCB9B293020EULL, v); }
static Vehicle GetClosestVehicleAt(float x, float y, float z, float radius) {
    return Invoke<Vehicle>(0xF73EB622C4F1689BULL, x, y, z, radius, 0, 70);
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
    if (!HasStreamedTextureDictLoaded(dict)) return;
    Invoke<void>(0xE7FFAE5EBF23D890ULL, dict, name, x, y, w, h, heading, r, g, b, a, 0);
}
static void DrawTxt(const char* text, float x, float y, float scale, int r, int g, int b, int a, int font = 0, bool center = false) {
    Invoke<void>(0x66E0276CC5F6B9DAULL, font);
    Invoke<void>(0x07C837F9A01C34C9ULL, scale, scale);
    Invoke<void>(0xBE6B23FFA53FB442ULL, r, g, b, a);
    Invoke<void>(0xC02F4DBFB51D988BULL, center ? 1 : 0);
    Invoke<void>(0x25FBB336DF1804CBULL, "STRING");
    Invoke<void>(0x6C188BE134E074AAULL, text);
    Invoke<void>(0xCD015E5BB0D96A57ULL, x, y);
}
static void Notify(const char* msg) {
    Invoke<void>(0x202709F4C58A0424ULL, "STRING");
    Invoke<void>(0x6C188BE134E074AAULL, msg);
    Invoke<int>(0x2ED7843F8F801023ULL, 0, 1);
}
static bool StatGetInt(Hash hash, int* outVal) {
    return Invoke<int>(0x767FBC2AC802EF3DULL, hash, outVal, -1) != 0;
}
static bool StatSetInt(Hash hash, int val) {
    return Invoke<int>(0xB3271D7AB655B441ULL, hash, val, 1) != 0;
}
static std::string g_baseDir;

static void InitBaseDir(HMODULE mod) {
    char path[MAX_PATH]{};
    DWORD len = GetModuleFileNameA(mod, path, MAX_PATH);
    std::string full(path, len);
    std::size_t pos = full.find_last_of("\\/");
    g_baseDir = (pos == std::string::npos) ? "" : full.substr(0, pos + 1);
}

static std::string DataPath(const char* fileName) {
    return g_baseDir + fileName;
}

static Hash ResolveCashStatHash() {
    int mpChar = 0;
    if (StatGetInt(Joaat("MPPLY_LAST_MP_CHAR"), &mpChar) && mpChar >= 0 && mpChar <= 1) {
        char buf[64]{};
        std::snprintf(buf, sizeof(buf), "MP%d_WALLET_BALANCE", mpChar);
        Hash h = Joaat(buf);
        int tmp = 0;
        if (StatGetInt(h, &tmp)) return h;
    }
    int tmp = 0;
    Hash sp0 = Joaat("SP0_TOTAL_CASH");
    if (StatGetInt(sp0, &tmp)) return sp0;
    return Joaat("MP0_WALLET_BALANCE");
}

static int GetPlayerCash() {
    int cash = 0;
    StatGetInt(ResolveCashStatHash(), &cash);
    return cash;
}

static void SetPlayerCash(int amount) {
    if (amount < 0) amount = 0;
    StatSetInt(ResolveCashStatHash(), amount);
}

static void AddPlayerCash(int delta) {
    long long next = static_cast<long long>(GetPlayerCash()) + static_cast<long long>(delta);
    if (next < 0) next = 0;
    if (next > 2147483000LL) next = 2147483000LL;
    SetPlayerCash(static_cast<int>(next));
}

struct CarDef {
    const char* model;
    const char* label;
    int price;
    int minPrice;
    int maxPrice;
};

static const CarDef kCatalog[] = {
    { "blista",       "Blista (Compact)",          18000,   12000,   24000 },
    { "brioso",       "Brioso R/A (Compact)",      22000,   15000,   29000 },
    { "issi2",        "Issi (Compact)",            16000,   10000,   22000 },
    { "panto",        "Panto (Compact)",           12000,    8000,   17000 },
    { "asea",         "Asea (Sedan)",              14000,    9000,   19000 },
    { "asterope",     "Asterope (Sedan)",          20000,   14000,   27000 },
    { "fugitive",     "Fugitive (Sedan)",          24000,   16000,   32000 },
    { "kuruma",       "Kuruma (Sedan)",            95000,   65000,  125000 },
    { "schafter2",    "Schafter (Sedan)",          65000,   45000,   85000 },
    { "tailgater",    "Tailgater (Sedan)",         55000,   38000,   72000 },
    { "exemplar",     "Exemplar (Coupe)",         130000,   90000,  170000 },
    { "felon",        "Felon (Coupe)",             90000,   62000,  118000 },
    { "sentinel",     "Sentinel (Coupe)",          60000,   42000,   78000 },
    { "zion",         "Zion (Coupe)",              62000,   44000,   80000 },
    { "buccaneer",    "Buccaneer (Muscle)",        29000,   20000,   38000 },
    { "dominator",    "Dominator (Muscle)",        35000,   24000,   46000 },
    { "dukes",        "Dukes (Muscle)",            48000,   34000,   62000 },
    { "gauntlet",     "Gauntlet (Muscle)",         32000,   22000,   42000 },
    { "sabregt",      "Sabre Turbo (Muscle)",      30000,   21000,   40000 },
    { "baller",       "Baller (SUV)",              90000,   63000,  117000 },
    { "cavalcade",    "Cavalcade (SUV)",           60000,   42000,   78000 },
    { "dubsta",       "Dubsta (SUV)",              70000,   49000,   91000 },
    { "granger",      "Granger (SUV)",             35000,   24000,   46000 },
    { "huntley",      "Huntley S (SUV)",          145000,  100000,  190000 },
    { "bfinjection",  "BF Injection (Offroad)",    26000,   18000,   34000 },
    { "bifta",        "Bifta (Offroad)",           55000,   38000,   72000 },
    { "kamacho",      "Kamacho (Offroad)",        180000,  125000,  235000 },
    { "sandking",     "Sandking XL (Offroad)",     45000,   31000,   59000 },
    { "banshee",      "Banshee (Sports)",         105000,   73000,  137000 },
    { "carbonizzare", "Carbonizzare (Sports)",    195000,  136000,  254000 },
    { "comet2",       "Comet (Sports)",           100000,   70000,  130000 },
    { "coquette",     "Coquette (Sports)",        138000,   96000,  180000 },
    { "elegy2",       "Elegy RH8 (Sports)",        95000,   66000,  124000 },
    { "feltzer2",     "Feltzer (Sports)",         145000,  101000,  189000 },
    { "jester",       "Jester (Sports)",          240000,  168000,  312000 },
    { "massacro",     "Massacro (Sports)",        275000,  192000,  358000 },
    { "ninef",        "9F (Sports)",              120000,   84000,  156000 },
    { "sultan",       "Sultan (Sports)",           42000,   29000,   55000 },
    { "adder",        "Adder (Super)",           1000000,  700000, 1300000 },
    { "bullet",       "Bullet (Super)",           155000,  108000,  202000 },
    { "cheetah",      "Cheetah (Super)",          650000,  455000,  845000 },
    { "entityxf",     "Entity XF (Super)",        795000,  556000, 1034000 },
    { "infernus",     "Infernus (Super)",         440000,  308000,  572000 },
    { "osiris",       "Osiris (Super)",          1450000, 1015000, 1885000 },
    { "t20",          "T20 (Super)",             1600000, 1120000, 2080000 },
    { "turismor",     "Turismo R (Super)",        500000,  350000,  650000 },
    { "vacca",        "Vacca (Super)",            240000,  168000,  312000 },
    { "zentorno",     "Zentorno (Super)",         725000,  507000,  943000 },
    { "akuma",        "Akuma (Bike)",              25000,   17000,   33000 },
    { "bati",         "Bati 801 (Bike)",           30000,   21000,   39000 },
    { "hakuchou",     "Hakuchou (Bike)",           82000,   57000,  107000 },
    { "sanchez",      "Sanchez (Bike)",            15000,   10000,   20000 },
    { "bison",        "Bison (Pickup)",            30000,   21000,   39000 },
    { "rumpo",        "Rumpo (Van)",               22000,   15000,   29000 },
    { "speedo",       "Speedo (Van)",              24000,   16000,   32000 }
};

static const int kCatalogCount = static_cast<int>(sizeof(kCatalog) / sizeof(kCatalog[0]));

static int FindCatalogIndex(const std::string& model) {
    for (int i = 0; i < kCatalogCount; ++i) {
        if (model == kCatalog[i].model) return i;
    }
    return 0;
}

static int FindCatalogIndexByHash(Hash h) {
    for (int i = 0; i < kCatalogCount; ++i) {
        if (Joaat(kCatalog[i].model) == h) return i;
    }
    return -1;
}
struct OwnedCar {
    int id;
    std::string model;
    std::string label;
    bool spawned;
};

static std::string g_accountId;
static std::vector<OwnedCar> g_owned;
static int g_nextOwnedId = 1;

static void LoadOrCreateAccount() {
    std::ifstream in(DataPath("kurdrp_account.txt"));
    if (in && std::getline(in, g_accountId) && !g_accountId.empty()) return;
    unsigned long pid = GetCurrentProcessId();
    unsigned long ticks = static_cast<unsigned long>(GetTickCount64() & 0xFFFFFFFFUL);
    char buf[64]{};
    std::snprintf(buf, sizeof(buf), "ACC_%lu_%lu", pid, ticks);
    g_accountId = buf;
    std::ofstream out(DataPath("kurdrp_account.txt"), std::ios::trunc);
    out << g_accountId << "\n";
}

static void SaveOwned() {
    std::ofstream out(DataPath("kurdrp_owned_v2.txt"), std::ios::trunc);
    for (const auto& c : g_owned) {
        out << c.id << "|" << c.model << "|" << c.label << "|" << (c.spawned ? 1 : 0) << "\n";
    }
}

static void LoadOwned() {
    g_owned.clear();
    g_nextOwnedId = 1;
    std::ifstream in(DataPath("kurdrp_owned_v2.txt"));
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idS, model, label, spS;
        if (!std::getline(ss, idS, '|')) continue;
        if (!std::getline(ss, model, '|')) continue;
        if (!std::getline(ss, label, '|')) continue;
        if (!std::getline(ss, spS, '|')) spS = "0";
        OwnedCar c{ std::atoi(idS.c_str()), model, label, std::atoi(spS.c_str()) != 0 };
        if (c.id >= g_nextOwnedId) g_nextOwnedId = c.id + 1;
        g_owned.push_back(c);
    }
}

static bool LoadModelWait(Hash model, DWORD timeoutMs = 4000) {
    RequestModel(model);
    ULONGLONG start = GetTickCount64();
    while (!HasModelLoaded(model)) {
        if (GetTickCount64() - start > timeoutMs) return false;
        scriptWait(0);
    }
    return true;
}

static Vehicle SpawnCarForPlayer(const std::string& modelName, bool putInside) {
    Hash model = Joaat(modelName.c_str());
    if (!LoadModelWait(model)) {
        Notify("~r~[CAR] ~w~Model load nabu, dubara bka!");
        return 0;
    }
    Ped ped = PlayerPedId();
    Vec3 pos = GetEntityCoords(ped);
    Vec3 fwd = GetEntityForwardVector(ped);
    float heading = GetEntityHeading(ped);
    Vehicle v = CreateVehicle(model, pos.x + fwd.x * 4.5f, pos.y + fwd.y * 4.5f, pos.z + 0.5f, heading, 1, 0);
    SetEntityAsMissionEntity(v, 1, 1);
    SetVehicleOnGroundProperly(v);
    if (putInside && v != 0) SetPedIntoVehicle(ped, v, -1);
    SetModelAsNoLongerNeeded(model);
    return v;
}

static Vehicle g_previewVeh = 0;
static std::string g_previewModel;

static void ClearPreviewVehicle() {
    if (g_previewVeh != 0) {
        DeleteVehicle(&g_previewVeh);
        g_previewVeh = 0;
    }
    g_previewModel.clear();
}

static void UpdatePreviewVehicle(const std::string& modelName, const Vec3& spot) {
    if (g_previewModel == modelName && g_previewVeh != 0) {
        SetEntityHeading(g_previewVeh, GetEntityHeading(g_previewVeh) + 0.6f);
        return;
    }
    ClearPreviewVehicle();
    Hash model = Joaat(modelName.c_str());
    if (!LoadModelWait(model, 2500)) return;
    g_previewVeh = CreateVehicle(model, spot.x, spot.y, spot.z, 0.0f, 0, 0);
    if (g_previewVeh != 0) {
        SetEntityCollision(g_previewVeh, 0, 0);
        FreezeEntityPosition(g_previewVeh, 1);
        SetVehicleOnGroundProperly(g_previewVeh);
        g_previewModel = modelName;
    }
    SetModelAsNoLongerNeeded(model);
}

static void DrawStatBar(const char* label, float x, float y, float ratio) {
    if (ratio < 0.05f) ratio = 0.05f;
    if (ratio > 1.0f) ratio = 1.0f;
    DrawTxt(label, x - 0.11f, y - 0.012f, 0.28f, 235, 235, 235, 255);
    DrawRect(x + 0.03f, y, 0.12f, 0.012f, 40, 40, 40, 200);
    float fillW = 0.12f * ratio;
    DrawRect(x + 0.03f - (0.12f - fillW) * 0.5f, y, fillW, 0.012f, 46, 204, 113, 240);
}

static void DrawVehicleCard(const CarDef& car) {
    RequestStreamedTextureDict("lgm_default", 0);
    RequestStreamedTextureDict("sssa_default", 0);

    float cx = 0.80f;
    float cy = 0.36f;
    DrawRect(cx, cy, 0.26f, 0.36f, 15, 18, 24, 225);
    DrawRect(cx, cy - 0.175f, 0.26f, 0.008f, 46, 204, 113, 255);
    DrawTxt(car.label, cx, cy - 0.162f, 0.34f, 255, 255, 255, 255, 0, true);

    if (HasTextureInDict("lgm_default", car.model)) {
        DrawSprite("lgm_default", car.model, cx, cy - 0.06f, 0.22f, 0.13f, 0.0f, 255, 255, 255, 255);
    } else if (HasTextureInDict("sssa_default", car.model)) {
        DrawSprite("sssa_default", car.model, cx, cy - 0.06f, 0.22f, 0.13f, 0.0f, 255, 255, 255, 255);
    } else {
        DrawRect(cx, cy - 0.06f, 0.22f, 0.13f, 30, 34, 42, 220);
        DrawTxt("Loading image...", cx, cy - 0.072f, 0.30f, 190, 190, 190, 255, 0, true);
    }

    Hash h = Joaat(car.model);
    DrawStatBar("Top Speed",    cx, cy + 0.045f, GetModelMaxSpeed(h) / 55.0f);
    DrawStatBar("Acceleration", cx, cy + 0.080f, GetModelAccel(h) / 0.45f);
    DrawStatBar("Braking",      cx, cy + 0.115f, GetModelMaxBraking(h) / 1.4f);
    DrawStatBar("Traction",     cx, cy + 0.150f, GetModelMaxTraction(h) / 2.8f);
}

static bool KeyJustPressed(int vk) {
    return (GetAsyncKeyState(vk) & 1) != 0;
}

static bool PressedUp()     { return KeyJustPressed(VK_UP)     || ControlJustPressed(2, 172); }
static bool PressedDown()   { return KeyJustPressed(VK_DOWN)   || ControlJustPressed(2, 173); }
static bool PressedLeft()   { return KeyJustPressed(VK_LEFT)   || ControlJustPressed(2, 174); }
static bool PressedRight()  { return KeyJustPressed(VK_RIGHT)  || ControlJustPressed(2, 175); }
static bool PressedAccept() { return KeyJustPressed(VK_RETURN) || KeyJustPressed('E') || ControlJustPressed(2, 201); }
static bool PressedBack()   { return KeyJustPressed('X')       || KeyJustPressed(VK_BACK) || ControlJustPressed(2, 202); }
static bool PressedSell()   { return KeyJustPressed('F')       || ControlJustPressed(2, 206); }
static unsigned int GetMySellerTag() {
    Hash h = Joaat(g_accountId.c_str());
    return static_cast<unsigned int>((h ^ (h >> 8) ^ (h >> 16)) & 0xFFu);
}

static int RoundToThousand(int price) {
    int k = (price + 500) / 1000;
    if (k < 1) k = 1;
    if (k > 99999) k = 99999;
    return k * 1000;
}

static void FormatMarketPlate(char out[9], char state, unsigned int tag, int price) {
    int k = RoundToThousand(price) / 1000;
    std::snprintf(out, 9, "%c%02X%05d", state, tag & 0xFFu, k);
}

static bool ParseMarketPlate(const char* plate, char* outState, unsigned int* outTag, int* outPrice) {
    if (!plate || std::strlen(plate) < 8) return false;
    if (plate[0] != 'B' && plate[0] != 'S') return false;
    unsigned int tag = 0;
    int k = 0;
    if (std::sscanf(plate + 1, "%2x%5d", &tag, &k) != 2 || k <= 0) return false;
    *outState = plate[0];
    *outTag = tag;
    *outPrice = k * 1000;
    return true;
}

enum class MenuMode {
    None,
    GarageBuy,
    Parking,
    MarketRoot,
    MarketBuy,
    MarketSell
};

static const Vec3 kGaragePos  = { -33.8f, -1102.0f, 26.4f };
static const Vec3 kPreviewPos = { -42.5f, -1098.5f, 26.4f };
static const Vec3 kMarketPos  = { -47.2f, -1092.2f, 26.4f };
static const Vec3 kParkingPos = { -28.0f, -1085.5f, 26.6f };

struct SessionListing {
    Vehicle veh;
    int catalogIdx;
    int price;
    unsigned int sellerTag;
    char plate[9];
};

static void AddZoneBlip(const Vec3& p, int sprite, int color, const char* name) {
    Blip b = AddBlipForCoord(p.x, p.y, p.z);
    SetBlipSprite(b, sprite);
    SetBlipColour(b, color);
    SetBlipAsShortRange(b, 1);
    SetBlipName(b, name);
}

static Vehicle SpawnMarketLotVehicle(const std::string& modelName, int slot, const char* plate) {
    Hash model = Joaat(modelName.c_str());
    if (!LoadModelWait(model, 3000)) return 0;
    float offsetX = static_cast<float>(slot % 5) * 3.6f;
    float offsetY = static_cast<float>(slot / 5) * 6.0f;
    Vehicle v = CreateVehicle(model, kMarketPos.x + 5.0f + offsetX, kMarketPos.y + offsetY, kMarketPos.z + 0.5f, 0.0f, 1, 1);
    if (v != 0) {
        SetEntityAsMissionEntity(v, 1, 1);
        SetVehiclePlate(v, plate);
        SetEntityCollision(v, 1, 1);
        FreezeEntityPosition(v, 1);
        SetVehicleOnGroundProperly(v);
    }
    SetModelAsNoLongerNeeded(model);
    return v;
}

static std::vector<SessionListing> ScanSessionMarket() {
    std::vector<SessionListing> list;
    for (int slot = 0; slot < 10; ++slot) {
        float sx = kMarketPos.x + 5.0f + static_cast<float>(slot % 5) * 3.6f;
        float sy = kMarketPos.y + static_cast<float>(slot / 5) * 6.0f;
        Vehicle v = GetClosestVehicleAt(sx, sy, kMarketPos.z, 2.2f);
        if (v == 0 || !DoesEntityExist(v)) continue;

        bool dup = false;
        for (const auto& existing : list) {
            if (existing.veh == v) { dup = true; break; }
        }
        if (dup) continue;

        const char* rawPlate = GetVehiclePlate(v);
        char state = 0;
        unsigned int tag = 0;
        int price = 0;
        if (!ParseMarketPlate(rawPlate, &state, &tag, &price)) continue;
        if (state != 'B') continue;

        int catIdx = FindCatalogIndexByHash(GetEntityModelHash(v));
        if (catIdx < 0) continue;

        SessionListing sl{};
        sl.veh = v;
        sl.catalogIdx = catIdx;
        sl.price = price;
        sl.sellerTag = tag;
        std::snprintf(sl.plate, sizeof(sl.plate), "%s", rawPlate);
        list.push_back(sl);
    }
    return list;
}

static void CheckSoldSessionCars(unsigned int myTag) {
    for (int slot = 0; slot < 10; ++slot) {
        float sx = kMarketPos.x + 5.0f + static_cast<float>(slot % 5) * 3.6f;
        float sy = kMarketPos.y + static_cast<float>(slot / 5) * 6.0f;
        Vehicle v = GetClosestVehicleAt(sx, sy, kMarketPos.z, 2.2f);
        if (v == 0 || !DoesEntityExist(v)) continue;

        char state = 0;
        unsigned int tag = 0;
        int price = 0;
        if (!ParseMarketPlate(GetVehiclePlate(v), &state, &tag, &price)) continue;
        if (state == 'S' && tag == myTag) {
            SetVehiclePlate(v, "DONE0000");
            DeleteVehicle(&v);
            AddPlayerCash(price);
            char msg[128]{};
            std::snprintf(msg, sizeof(msg), "~g~[ONLINE BAZAR] ~w~+$%d hatwa sar cash-akat!", price);
            Notify(msg);
        }
    }
}

static void ScriptMain() {
    LoadOrCreateAccount();
    LoadOwned();
    unsigned int myTag = GetMySellerTag();

    AddZoneBlip(kGaragePos,  225, 2, "Garage Krin");
    AddZoneBlip(kMarketPos,  524, 5, "Bazary Online (Min/Max)");
    AddZoneBlip(kParkingPos, 357, 3, "P");

    MenuMode mode = MenuMode::None;
    int idx = 0;
    int sellPrice = 0;
    int nextSlot = 0;
    ULONGLONG lastCheck = 0;

    while (true) {
        ULONGLONG now = GetTickCount64();
        if (now - lastCheck >= 1500) {
            CheckSoldSessionCars(myTag);
            lastCheck = now;
        }

        Vec3 pPos = GetEntityCoords(PlayerPedId());

        if (mode == MenuMode::None) {
            DrawMarker(1, kGaragePos.x,  kGaragePos.y,  kGaragePos.z  - 1.0f, 2.2f, 2.2f, 0.8f, 46, 204, 113, 150);
            DrawMarker(1, kMarketPos.x,  kMarketPos.y,  kMarketPos.z  - 1.0f, 2.2f, 2.2f, 0.8f, 241, 196, 15, 150);
            DrawMarker(1, kParkingPos.x, kParkingPos.y, kParkingPos.z - 1.0f, 2.2f, 2.2f, 0.8f, 52, 152, 219, 150);

            if (Dist(pPos, kGaragePos) < 3.0f) {
                DrawTxt("~g~[A / E]~w~ Garage Krini Sayara (FiveM View)", 0.5f, 0.85f, 0.38f, 255, 255, 255, 255, 0, true);
                if (PressedAccept()) {
                    idx = 0;
                    mode = MenuMode::GarageBuy;
                }
            } else if (Dist(pPos, kMarketPos) < 3.0f) {
                DrawTxt("~g~[A / E]~w~ Krin/Froshtn | ~g~[RT / GAS]~w~ Froshtn", 0.5f, 0.85f, 0.38f, 255, 255, 255, 255, 0, true);
                if (PressedAccept()) {
                    idx = 0;
                    mode = MenuMode::MarketRoot;
                } else if (PressedSell()) {
                    LoadOwned();
                    idx = 0;
                    if (!g_owned.empty()) {
                        sellPrice = RoundToThousand(kCatalog[FindCatalogIndex(g_owned[0].model)].price);
                    }
                    mode = MenuMode::MarketSell;
                }
            } else if (Dist(pPos, kParkingPos) < 3.0f) {
                DrawTxt("~b~[A / E]~w~ Parking (Sayarakani Xot)", 0.5f, 0.85f, 0.38f, 255, 255, 255, 255, 0, true);
                if (PressedAccept()) {
                    LoadOwned();
                    idx = 0;
                    mode = MenuMode::Parking;
                }
            }
        } else if (mode == MenuMode::GarageBuy) {
            if (PressedUp())   idx = (idx - 1 + kCatalogCount) % kCatalogCount;
            if (PressedDown()) idx = (idx + 1) % kCatalogCount;

            const CarDef& cur = kCatalog[idx];
            UpdatePreviewVehicle(cur.model, kPreviewPos);
            DrawVehicleCard(cur);

            DrawRect(0.20f, 0.38f, 0.28f, 0.44f, 15, 18, 24, 225);
            DrawTxt("GARAGE SAYARA (KRIN)", 0.20f, 0.18f, 0.40f, 46, 204, 113, 255, 0, true);

            int start = (idx / 8) * 8;
            for (int row = 0; row < 8 && (start + row) < kCatalogCount; ++row) {
                int i = start + row;
                char line[128]{};
                std::snprintf(line, sizeof(line), "%s%s - $%d", (i == idx ? "> " : "  "), kCatalog[i].label, kCatalog[i].price);
                DrawTxt(line, 0.075f, 0.235f + row * 0.036f, 0.30f, (i == idx ? 46 : 230), (i == idx ? 204 : 230), (i == idx ? 113 : 230), 255);
            }

            char info[128]{};
            std::snprintf(info, sizeof(info), "Cash: $%d | Min: $%d | Max: $%d", GetPlayerCash(), cur.minPrice, cur.maxPrice);
            DrawTxt(info, 0.20f, 0.535f, 0.27f, 241, 196, 15, 255, 0, true);
            DrawTxt("[A / ENTER] Krin | [X] Laydan", 0.20f, 0.568f, 0.27f, 200, 200, 200, 255, 0, true);

            if (PressedAccept()) {
                if (GetPlayerCash() >= cur.price) {
                    AddPlayerCash(-cur.price);
                    LoadOwned();
                    g_owned.push_back({ g_nextOwnedId++, cur.model, cur.label, false });
                    SaveOwned();
                    Notify("~g~[GARAGE] ~w~Sayarakat kri w la account-akat xazn bu!");
                } else {
                    Notify("~r~[GARAGE] ~w~Paray girfant tawaw niya!");
                }
            } else if (PressedBack()) {
                ClearPreviewVehicle();
                mode = MenuMode::None;
            }
        } else if (mode == MenuMode::Parking) {
            std::vector<int> readyIndices;
            for (int i = 0; i < static_cast<int>(g_owned.size()); ++i) {
                if (!g_owned[i].spawned) readyIndices.push_back(i);
            }

            DrawRect(0.22f, 0.36f, 0.30f, 0.38f, 15, 18, 24, 225);
            DrawTxt("PARKING (1x SPAWN)", 0.22f, 0.19f, 0.40f, 52, 152, 219, 255, 0, true);

            if (readyIndices.empty()) {
                DrawTxt("Hich sayarayaki amada niya.", 0.22f, 0.34f, 0.32f, 220, 220, 220, 255, 0, true);
                if (PressedBack()) mode = MenuMode::None;
            } else {
                int count = static_cast<int>(readyIndices.size());
                if (idx >= count) idx = 0;
                if (PressedUp())   idx = (idx - 1 + count) % count;
                if (PressedDown()) idx = (idx + 1) % count;

                int start = (idx / 7) * 7;
                for (int row = 0; row < 7 && (start + row) < count; ++row) {
                    int pos = start + row;
                    const OwnedCar& oc = g_owned[readyIndices[pos]];
                    char line[128]{};
                    std::snprintf(line, sizeof(line), "%s#%d %s", (pos == idx ? "> " : "  "), oc.id, oc.label.c_str());
DrawTxt(line, 0.085f, 0.25f + row * 0.036f, 0.30f, 240, 240, 240, 255);
}
DrawTxt("[DOWN] Gorin | [A/E] Spawn | [X] Laydan", 0.22f, 0.515f, 0.26f, 200, 200, 200, 255, 0, true);
if (PressedAccept()) {
OwnedCar& chosen = g_owned[readyIndices[idx]];
chosen.spawned = true;
SaveOwned();
SpawnCarForPlayer(chosen.model, true);
Notify("~b~[PARKING] ~w~Sayarakat yakjar spawn kra!");
mode = MenuMode::None;
} else if (PressedBack()) {
mode = MenuMode::None;
}
}
        } else if (mode == MenuMode::MarketRoot) {
            if (PressedUp() || PressedDown()) idx = 1 - idx;
            DrawRect(0.22f, 0.32f, 0.30f, 0.24f, 15, 18, 24, 225);
            DrawTxt("ONLINE BAZAR", 0.22f, 0.22f, 0.42f, 241, 196, 15, 255, 0, true);
            DrawTxt(idx == 0 ? "> 1. KRIN (Sayaray Xalk)" : "  1. KRIN (Sayaray Xalk)", 0.09f, 0.29f, 0.32f, 255, 255, 255, 255);
            DrawTxt(idx == 1 ? "> 2. FROSHTN (Sayarakani Xot)" : "  2. FROSHTN (Sayarakani Xot)", 0.09f, 0.335f, 0.32f, 255, 255, 255, 255);
            DrawTxt("[A / ENTER] Krdnawa | [X] Laydan", 0.22f, 0.405f, 0.27f, 200, 200, 200, 255, 0, true);

            if (PressedAccept()) {
                if (idx == 0) {
                    idx = 0;
                    mode = MenuMode::MarketBuy;
                } else {
                    LoadOwned();
                    idx = 0;
                    if (!g_owned.empty()) {
                        sellPrice = RoundToThousand(kCatalog[FindCatalogIndex(g_owned[0].model)].price);
                    }
                    mode = MenuMode::MarketSell;
                }
            } else if (PressedBack()) {
                mode = MenuMode::None;
            }
        } else if (mode == MenuMode::MarketBuy) {
            std::vector<SessionListing> live = ScanSessionMarket();

            DrawRect(0.24f, 0.36f, 0.34f, 0.38f, 15, 18, 24, 225);
            DrawTxt("ONLINE BAZAR - [KRIN]", 0.24f, 0.19f, 0.38f, 241, 196, 15, 255, 0, true);

            if (live.empty()) {
                ClearPreviewVehicle();
                DrawTxt("Hich sayarayak bo froshtn niya.", 0.24f, 0.34f, 0.31f, 220, 220, 220, 255, 0, true);
                if (PressedBack()) mode = MenuMode::MarketRoot;
            } else {
                int count = static_cast<int>(live.size());
                if (idx >= count) idx = 0;
                if (PressedUp())   idx = (idx - 1 + count) % count;
                if (PressedDown()) idx = (idx + 1) % count;

                const CarDef& selectedDef = kCatalog[live[idx].catalogIdx];
                UpdatePreviewVehicle(selectedDef.model, kPreviewPos);
                DrawVehicleCard(selectedDef);

                int start = (idx / 7) * 7;
                for (int row = 0; row < 7 && (start + row) < count; ++row) {
                    int pos = start + row;
                    const SessionListing& ml = live[pos];
                    const CarDef& def = kCatalog[ml.catalogIdx];
                    char line[160]{};
                    if (ml.sellerTag == myTag) {
                        std::snprintf(line, sizeof(line), "%s%s - $%d [Sayarakay To]", (pos == idx ? "> " : "  "), def.label, ml.price);
                    } else {
                        std::snprintf(line, sizeof(line), "%s%s - $%d (%02X)", (pos == idx ? "> " : "  "), def.label, ml.price, ml.sellerTag);
                    }
                    DrawTxt(line, 0.085f, 0.25f + row * 0.036f, 0.28f, 240, 240, 240, 255);
                }
                DrawTxt("[A/ENTER] Krin yan Garanaway Sayarakay To | [X] Laydan", 0.24f, 0.515f, 0.24f, 200, 200, 200, 255, 0, true);

                if (PressedAccept()) {
                    SessionListing picked = live[idx];
                    const CarDef& def = kCatalog[picked.catalogIdx];
                    if (picked.sellerTag == myTag) {
                        SetVehiclePlate(picked.veh, "DONE0000");
                        DeleteVehicle(&picked.veh);
                        LoadOwned();
                        g_owned.push_back({ g_nextOwnedId++, def.model, def.label, false });
                        SaveOwned();
                        ClearPreviewVehicle();
                        Notify("~g~[ONLINE BAZAR] ~w~Pashgaz buitawa, sayarakay to garayawa account-akat!");
                    } else if (GetPlayerCash() >= picked.price) {
                        AddPlayerCash(-picked.price);
                        char soldPlate[9]{};
                        FormatMarketPlate(soldPlate, 'S', picked.sellerTag, picked.price);
                        SetVehiclePlate(picked.veh, soldPlate);
                        LoadOwned();
                        g_owned.push_back({ g_nextOwnedId++, def.model, def.label, false });
                        SaveOwned();
                        ClearPreviewVehicle();
                        Notify("~g~[ONLINE BAZAR] ~w~Sayarakat kri, la account-akat xazn bu!");
                    } else {
                        Notify("~r~[ONLINE BAZAR] ~w~Paray girfant tawaw niya!");
                    }
                } else if (PressedBack()) {
                    ClearPreviewVehicle();
                    mode = MenuMode::MarketRoot;
                }
            }
        } else if (mode == MenuMode::MarketSell) {
            DrawRect(0.24f, 0.36f, 0.34f, 0.36f, 15, 18, 24, 225);
            DrawTxt("ONLINE BAZAR - [FROSHTN]", 0.24f, 0.20f, 0.38f, 241, 196, 15, 255, 0, true);

            if (g_owned.empty()) {
                ClearPreviewVehicle();
                DrawTxt("Hich sayarayakt niya bo froshtn.", 0.24f, 0.34f, 0.31f, 220, 220, 220, 255, 0, true);
                if (PressedBack()) mode = MenuMode::MarketRoot;
            } else {
                int count = static_cast<int>(g_owned.size());
                if (idx >= count) idx = 0;
                if (PressedUp() || PressedDown()) {
                    idx = PressedDown() ? (idx + 1) % count : (idx - 1 + count) % count;
                    sellPrice = RoundToThousand(kCatalog[FindCatalogIndex(g_owned[idx].model)].price);
                }
                const OwnedCar& oc = g_owned[idx];
                const CarDef& def = kCatalog[FindCatalogIndex(oc.model)];
                UpdatePreviewVehicle(def.model, kPreviewPos);
                DrawVehicleCard(def);

                int step = RoundToThousand((def.maxPrice - def.minPrice) / 20);
                if (step < 1000) step = 1000;
                if (PressedLeft())  sellPrice = (std::max)(RoundToThousand(def.minPrice), sellPrice - step);
                if (PressedRight()) sellPrice = (std::min)(RoundToThousand(def.maxPrice), sellPrice + step);

                char carLine[128]{};
                std::snprintf(carLine, sizeof(carLine), "> #%d %s", oc.id, oc.label.c_str());
                DrawTxt(carLine, 0.09f, 0.28f, 0.32f, 255, 255, 255, 255);

                char priceLine[128]{};
                std::snprintf(priceLine, sizeof(priceLine), "Nrx: $%d [Min $%d - Max $%d]", sellPrice, def.minPrice, def.maxPrice);
                DrawTxt(priceLine, 0.09f, 0.335f, 0.30f, 46, 204, 113, 255);

                DrawTxt("[DOWN] Sayara | [LEFT/RIGHT] Nrx", 0.24f, 0.44f, 0.26f, 200, 200, 200, 255, 0, true);
                DrawTxt("[F / A] Froshtn (1x) | [X] Laydan", 0.24f, 0.48f, 0.26f, 200, 200, 200, 255, 0, true);

                if (PressedSell() || PressedAccept()) {
                    char plate[9]{};
                    FormatMarketPlate(plate, 'B', myTag, sellPrice);
                    Vehicle spawned = SpawnMarketLotVehicle(oc.model, nextSlot % 10, plate);
                    if (spawned != 0) {
                        nextSlot++;
                        g_owned.erase(g_owned.begin() + idx);
                        SaveOwned();
                        ClearPreviewVehicle();
                        Notify("~g~[ONLINE BAZAR] ~w~Sayarakat danra bo froshtn, la account-akat labra!");
                        if (g_owned.empty()) idx = 0;
                    }
                } else if (PressedBack()) {
                    ClearPreviewVehicle();
                    mode = MenuMode::MarketRoot;
                }
            }
        }

        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        InitBaseDir(hModule);
        scriptRegister(hModule, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        ClearPreviewVehicle();
        scriptUnregister(hModule);
    }
    return TRUE;
}
