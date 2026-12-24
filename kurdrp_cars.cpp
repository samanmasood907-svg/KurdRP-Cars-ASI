#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using Void    = void;
using Any     = uint64_t;
using Hash    = uint32_t;
using Entity  = int;
using Player  = int;
using Ped     = int;
using Vehicle = int;
using Blip    = int;
using BOOL32  = int;

struct alignas(8) ScrVec3 {
    float x;
    float _pad0;
    float y;
    float _pad1;
    float z;
    float _pad2;
};

struct Vec3 {
    float x, y, z;
};

extern "C" {
    void      scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    void      scriptUnregister(HMODULE module);
    void      scriptWait(DWORD time);
    void      nativeInit(UINT64 hash);
    void      nativePush64(UINT64 val);
    PUINT64   nativeCall();
}

template <typename T>
static inline UINT64 ToArg64(T v) {
    UINT64 out = 0;
    std::memcpy(&out, &v, sizeof(T) < sizeof(UINT64) ? sizeof(T) : sizeof(UINT64));
    return out;
}

template <typename R, typename... Args>
static inline R CallNative(UINT64 hash, Args... args) {
    nativeInit(hash);
    int dummy[] = { 0, (nativePush64(ToArg64(args)), 0)... };
    (void)dummy;
    PUINT64 res = nativeCall();
    if constexpr (!std::is_void<R>::value) {
        R out{};
        if (res) std::memcpy(&out, res, sizeof(R));
        return out;
    }
}
namespace N {
    static inline Ped PlayerPedId() {
        return CallNative<Ped>(0xD80958FC74E988A6ULL);
    }
    static inline Player PlayerId() {
        return CallNative<Player>(0x4F8644AF03D0E0D6ULL);
    }
    static inline const char* GetPlayerName(Player p) {
        return CallNative<const char*>(0x6D0DE6A7B5DA71F8ULL, p);
    }
    static inline Hash GetHashKey(const char* str) {
        return CallNative<Hash>(0xD24D37CC275948CCULL, str);
    }
    static inline ScrVec3 GetEntityCoords(Entity e, BOOL32 alive) {
        return CallNative<ScrVec3>(0x3FEF770D40960D5AULL, e, alive);
    }
    static inline Hash GetEntityModel(Entity e) {
        return CallNative<Hash>(0x9F47B058362C84B5ULL, e);
    }
    static inline BOOL32 DoesEntityExist(Entity e) {
        return CallNative<BOOL32>(0x7239B21A38F536BAULL, e);
    }
    static inline void SetEntityAsMissionEntity(Entity e, BOOL32 p1, BOOL32 p2) {
        CallNative<void>(0xAD738C3085FE7E11ULL, e, p1, p2);
    }
    static inline void SetEntityHeading(Entity e, float h) {
        CallNative<void>(0x8E2530AA8ADA980EULL, e, h);
    }
    static inline void FreezeEntityPosition(Entity e, BOOL32 toggle) {
        CallNative<void>(0x428CA6DBD1094446ULL, e, toggle);
    }
    static inline void SetEntityInvincible(Entity e, BOOL32 toggle) {
        CallNative<void>(0x3882114BDE571AD4ULL, e, toggle);
    }
    static inline BOOL32 IsModelInCdimage(Hash model) {
        return CallNative<BOOL32>(0x35B9E0803292B641ULL, model);
    }
    static inline BOOL32 IsModelAVehicle(Hash model) {
        return CallNative<BOOL32>(0x19AAC8F07BFEC53EULL, model);
    }
    static inline void RequestModel(Hash model) {
        CallNative<void>(0x963D27A58DF860ACULL, model);
    }
    static inline BOOL32 HasModelLoaded(Hash model) {
        return CallNative<BOOL32>(0x98A4EB5D89A0C952ULL, model);
    }
    static inline void SetModelAsNoLongerNeeded(Hash model) {
        CallNative<void>(0xE532F5D78798DAABULL, model);
    }
    static inline Vehicle CreateVehicle(Hash model, float x, float y, float z, float h, BOOL32 isNet, BOOL32 netMission) {
        return CallNative<Vehicle>(0xAF35D0D2583051B0ULL, model, x, y, z, h, isNet, netMission, 0);
    }
    static inline void DeleteVehicle(Vehicle* v) {
        CallNative<void>(0xEA386986E786A54FULL, v);
    }
    static inline void SetVehicleOnGroundProperly(Vehicle v) {
        CallNative<BOOL32>(0x49733E92263139D1ULL, v, 5.0f);
    }
    static inline void SetVehicleColours(Vehicle v, int c1, int c2) {
        CallNative<void>(0x4F1D4BE3A7F24601ULL, v, c1, c2);
    }
    static inline void SetVehicleDoorsLocked(Vehicle v, int status) {
        CallNative<void>(0xB664292EAECF7FA6ULL, v, status);
    }
    static inline void SetVehicleEngineOn(Vehicle v, BOOL32 val, BOOL32 instantly, BOOL32 disableAuto) {
        CallNative<void>(0x2497C4717C8B881EULL, v, val, instantly, disableAuto);
    }
    static inline void SetPedIntoVehicle(Ped ped, Vehicle v, int seat) {
        CallNative<void>(0xF75B0D629E1C063DULL, ped, v, seat);
    }
    static inline float GetModelMaxSpeed(Hash model) {
        return CallNative<float>(0xF417C2502FFFED43ULL, model);
    }
    static inline float GetModelAcceleration(Hash model) {
        return CallNative<float>(0x8C044C5C84505B6AULL, model);
    }
    static inline float GetModelMaxBraking(Hash model) {
        return CallNative<float>(0xDC53FD41B4ED944CULL, model);
    }
    static inline float GetModelMaxTraction(Hash model) {
        return CallNative<float>(0x539DE94D44FDFD0DULL, model);
    }
    static inline int GetModelSeats(Hash model) {
        return CallNative<int>(0x2AD93716F184EDA4ULL, model);
    }
    static inline void DrawMarker(int type, float x, float y, float z,
                                  float sx, float sy, float sz,
                                  int r, int g, int b, int a) {
        CallNative<void>(0x28477EC23D892089ULL,
                         type, x, y, z,
                         0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f,
                         sx, sy, sz,
                         r, g, b, a,
                         0, 0, 2, 0, (const char*)nullptr, (const char*)nullptr, 0);
    }
    static inline void DrawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
        CallNative<void>(0x3A618A217E5154F0ULL, x, y, w, h, r, g, b, a, 0);
    }
    static inline void SetTextFont(int font) {
        CallNative<void>(0x66E0276CC5F6B9DAULL, font);
    }
    static inline void SetTextScale(float sx, float sy) {
        CallNative<void>(0x07C837F9A01C34C9ULL, sx, sy);
    }
    static inline void SetTextColour(int r, int g, int b, int a) {
        CallNative<void>(0xBE6B23FFA53FB442ULL, r, g, b, a);
    }
    static inline void SetTextCentre(BOOL32 align) {
        CallNative<void>(0xC02F4DBFB51D988BULL, align);
    }
    static inline void SetTextOutline() {
        CallNative<void>(0x2513DFB0FB8400FEULL);
    }
    static inline void BeginText(const char* type) {
        CallNative<void>(0x25FBB336DF1804CBULL, type);
    }
    static inline void AddTextStr(const char* str) {
        CallNative<void>(0x6C188BE134E074AAULL, str);
    }
    static inline void EndText(float x, float y) {
        CallNative<void>(0xCD015E5BB0D96A57ULL, x, y, 0);
    }
    static inline BOOL32 IsControlJustPressed(int pad, int ctrl) {
        return CallNative<BOOL32>(0x580417101DDB492FULL, pad, ctrl);
    }
    static inline BOOL32 NetworkIsSessionStarted() {
        return CallNative<BOOL32>(0x9DE624D2FC4B603FULL);
    }
    static inline BOOL32 StatGetInt(Hash stat, int* outVal, int p2) {
        return CallNative<BOOL32>(0x767FBC2AC802EF3DULL, stat, outVal, p2);
    }
    static inline BOOL32 StatSetInt(Hash stat, int val, BOOL32 save) {
        return CallNative<BOOL32>(0xB3271D7AB655B441ULL, stat, val, save);
    }
    static inline Blip AddBlipForCoord(float x, float y, float z) {
        return CallNative<Blip>(0x5A039BB0BCA604B6ULL, x, y, z);
    }
    static inline void SetBlipSprite(Blip b, int sprite) {
        CallNative<void>(0xDF735600A4696DAFULL, b, sprite);
    }
    static inline void SetBlipColour(Blip b, int colour) {
        CallNative<void>(0x03D7FB09E75D6B7EULL, b, colour);
    }
    static inline void SetBlipScale(Blip b, float scale) {
        CallNative<void>(0xD38744167B2FA257ULL, b, scale);
    }
    static inline void SetBlipAsShortRange(Blip b, BOOL32 toggle) {
        CallNative<void>(0xBE8BE4FE60E27B72ULL, b, toggle);
    }
    static inline void SetBlipName(Blip b, const char* name) {
        CallNative<void>(0xF9113A30DE5C6670ULL, "STRING");
        AddTextStr(name);
        CallNative<void>(0xBC38B49BCB83BC9BULL, b);
    }
}
struct CarCatalogItem {
    const char* category;
    const char* model;
    const char* label;
    int price;
};

struct CarStats {
    float topSpeed;
    float accel;
    float braking;
    float traction;
    int seats;
};

struct OwnedCar {
    std::string uid;
    std::string category;
    std::string model;
    std::string label;
    int price;
    int primaryColor;
    int secondaryColor;
};

struct BazarListing {
    std::string listingId;
    std::string sellerName;
    std::string category;
    std::string model;
    std::string label;
    int price;
    int primaryColor;
    int secondaryColor;
};

struct ParkingSpot {
    const char* name;
    Vec3 marker;
    Vec3 spawn;
    float heading;
};

enum MenuMode {
    MENU_NONE = 0,
    MENU_SHOWROOM = 1,
    MENU_PARKING = 2,
    MENU_BAZAR_BUY = 3,
    MENU_BAZAR_SELL = 4
};

static const char* kCategories[] = {
    "HAMW", "SUPER", "SPORTS", "MUSCLE", "CLASSICS",
    "SEDAN", "COUPE", "SUV", "OFFROAD", "MOTO", "COMPACT", "VAN"
};
static const int kCategoryCount = (int)(sizeof(kCategories) / sizeof(kCategories[0]));

static const CarCatalogItem kCatalog[] = {
    { "SUPER",    "adder",       "Truffade Adder",            1850000 },
    { "SUPER",    "zentorno",    "Pegassi Zentorno",          1650000 },
    { "SUPER",    "t20",         "Progen T20",                2400000 },
    { "SUPER",    "osiris",      "Pegassi Osiris",            2200000 },
    { "SUPER",    "entityxf",    "Overflod Entity XF",        1750000 },
    { "SUPER",    "turismor",    "Grotti Turismo R",          1550000 },
    { "SUPER",    "vacca",       "Pegassi Vacca",             1250000 },
    { "SUPER",    "infernus",    "Pegassi Infernus",          1350000 },
    { "SUPER",    "cheetah",     "Grotti Cheetah",            1450000 },
    { "SUPER",    "nero",        "Truffade Nero",             2650000 },
    { "SUPER",    "xa21",        "Ocelot XA-21",              2800000 },
    { "SUPER",    "vagner",      "Dewbauchee Vagner",         2500000 },
    { "SUPER",    "krieger",     "Benefactor Krieger",        3200000 },
    { "SUPER",    "emerus",      "Progen Emerus",             3100000 },
    { "SUPER",    "thrax",       "Truffade Thrax",            2950000 },
    { "SPORTS",   "elegy2",      "Annis Elegy RH8",           520000  },
    { "SPORTS",   "sultanrs",    "Karin Sultan RS",           780000  },
    { "SPORTS",   "kuruma",      "Karin Kuruma",              640000  },
    { "SPORTS",   "kuruma2",     "Karin Kuruma Armored",      1150000 },
    { "SPORTS",   "jester",      "Dinka Jester",              690000  },
    { "SPORTS",   "massacro",    "Dewbauchee Massacro",       720000  },
    { "SPORTS",   "comet2",      "Pfister Comet",             590000  },
    { "SPORTS",   "comet5",      "Pfister Comet SR",          1250000 },
    { "SPORTS",   "feltzer2",    "Benefactor Feltzer",        610000  },
    { "SPORTS",   "banshee",     "Bravado Banshee",           560000  },
    { "SPORTS",   "carbonizzare","Grotti Carbonizzare",       680000  },
    { "SPORTS",   "pariah",      "Ocelot Pariah",             1680000 },
    { "SPORTS",   "italigto",    "Grotti Itali GTO",          1950000 },
    { "SPORTS",   "jugular",     "Ocelot Jugular",            1420000 },
    { "MUSCLE",   "dominator",   "Vapid Dominator",           340000  },
    { "MUSCLE",   "dominator3",  "Vapid Dominator GTX",       760000  },
    { "MUSCLE",   "gauntlet",    "Bravado Gauntlet",          320000  },
    { "MUSCLE",   "gauntlet4",   "Bravado Gauntlet Hellfire", 890000  },
    { "MUSCLE",   "sabregt",     "Declasse Sabre Turbo",      310000  },
    { "MUSCLE",   "buffalo4",    "Bravado Buffalo STX",       1380000 },
    { "CLASSICS", "ztype",       "Truffade Z-Type",           1900000 },
    { "CLASSICS", "stinger",     "Grotti Stinger",            1120000 },
    { "CLASSICS", "turismo2",    "Grotti Turismo Classic",    1240000 },
    { "CLASSICS", "cheetah2",    "Grotti Cheetah Classic",    1280000 },
    { "SEDAN",    "tailgater",   "Obey Tailgater",            390000  },
    { "SEDAN",    "schafter2",   "Benefactor Schafter",       420000  },
    { "SEDAN",    "superd",      "Enus Super Diamond",        780000  },
    { "COUPE",    "exemplar",    "Dewbauchee Exemplar",       540000  },
    { "COUPE",    "felon",       "Lampadati Felon",           410000  },
    { "COUPE",    "windsor",     "Enus Windsor",              1180000 },
    { "SUV",      "baller2",     "Gallivanter Baller",        620000  },
    { "SUV",      "dubsta",      "Benefactor Dubsta",         680000  },
    { "SUV",      "toros",       "Pegassi Toros",             1520000 },
    { "SUV",      "rebla",       "Ubermacht Rebla GTS",       1190000 },
    { "OFFROAD",  "sandking",    "Vapid Sandking XL",         440000  },
    { "OFFROAD",  "kamacho",     "Canis Kamacho",             680000  },
    { "OFFROAD",  "dubsta3",     "Benefactor Dubsta 6x6",     980000  },
    { "OFFROAD",  "insurgent2",  "HVY Insurgent",             1750000 },
    { "MOTO",     "bati",        "Pegassi Bati 801",          290000  },
    { "MOTO",     "akuma",       "Dinka Akuma",               260000  },
    { "MOTO",     "hakuchou",    "Shitzu Hakuchou",           480000  },
    { "MOTO",     "shotaro",     "Nagasaki Shotaro",          1650000 },
    { "COMPACT",  "blista",      "Dinka Blista",              145000  },
    { "COMPACT",  "brioso",      "Grotti Brioso R/A",         215000  },
    { "VAN",      "speedo",      "Vapid Speedo",              230000  },
    { "VAN",      "burrito3",    "Declasse Burrito",          225000  }
};
static const int kCatalogCount = (int)(sizeof(kCatalog) / sizeof(kCatalog[0]));

static const Vec3 kShowroomMarker  = { -56.8f,  -1096.8f, 26.4f };
static const Vec3 kShowroomPreview = { -47.5f,  -1097.2f, 26.4f };
static const Vec3 kShowroomSpawn   = { -30.5f,  -1089.5f, 26.4f };
static const float kShowroomHeading = 68.0f;

static const Vec3 kBazarMarker     = { 215.2f,  -810.1f,  30.7f };
static const Vec3 kBazarPreview    = { 223.8f,  -805.2f,  30.6f };
static const Vec3 kBazarSpawn      = { 228.5f,  -799.5f,  30.6f };
static const float kBazarHeading    = 248.0f;

static const ParkingSpot kParkingSpots[] = {
    { "Parking - Legion Square",   { 213.8f,   -791.5f,  30.8f  }, { 222.5f,   -786.0f,  30.7f  }, 250.0f },
    { "Parking - Mission Row",     { 454.6f,   -1017.4f, 28.4f  }, { 446.2f,   -1025.5f, 28.6f  }, 5.0f   },
    { "Parking - Vespucci Beach",  { -1185.0f, -1502.0f, 4.4f   }, { -1176.5f, -1494.0f, 4.4f   }, 125.0f },
    { "Parking - Del Perro",       { -1648.0f, -996.0f,  13.0f  }, { -1638.0f, -992.0f,  13.0f  }, 50.0f  },
    { "Parking - Rockford Hills",  { -810.2f,  -185.6f,  37.6f  }, { -802.0f,  -181.0f,  37.6f  }, 120.0f },
    { "Parking - Vinewood",        { 319.0f,   173.0f,   103.6f }, { 327.5f,   170.0f,   103.6f }, 160.0f },
    { "Parking - Sandy Shores",    { 1737.4f,  3709.6f,  34.1f  }, { 1729.0f,  3714.0f,  34.1f  }, 25.0f  },
    { "Parking - Paleto Bay",      { -275.0f,  6226.0f,  31.5f  }, { -267.0f,  6232.0f,  31.5f  }, 45.0f  }
};
static const int kParkingCount = (int)(sizeof(kParkingSpots) / sizeof(kParkingSpots[0]));
static std::string gSyncDir = ".";
static std::string gPlayerTag = "Yarizan";

static std::string TrimStr(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static std::string CleanField(std::string s) {
    for (char& c : s) {
        if (c == '|' || c == '\r' || c == '\n') c = ' ';
    }
    return TrimStr(s);
}

static std::string JoinPath(const std::string& dir, const std::string& file) {
    if (dir.empty() || dir == ".") return file;
    char last = dir.back();
    if (last == '\\' || last == '/') return dir + file;
    return dir + "\\" + file;
}

static std::string MakeUid(const char* prefix) {
    static unsigned long seq = 0;
    seq++;
    char buf[96];
    std::snprintf(buf, sizeof(buf), "%s_%llu_%lu_%lu",
                  prefix,
                  (unsigned long long)GetTickCount64(),
                  (unsigned long)GetCurrentProcessId(),
                  seq);
    return std::string(buf);
}

static bool AtomicWrite(const std::string& path, const std::string& data) {
    std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp.c_str(), std::ios::binary | std::ios::trunc);
        if (!out.is_open()) return false;
        out.write(data.data(), (std::streamsize)data.size());
        out.flush();
        if (!out.good()) return false;
    }
    if (MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        return true;
    }
    DeleteFileA(tmp.c_str());
    return false;
}

static void LoadSyncSettings() {
    std::ifstream cfg("kurdrp_sync.cfg");
    if (cfg.is_open()) {
        std::string line;
        if (std::getline(cfg, line)) {
            line = TrimStr(line);
            if (!line.empty()) gSyncDir = line;
        }
        if (std::getline(cfg, line)) {
            line = CleanField(line);
            if (!line.empty()) gPlayerTag = line;
        }
    }
    if (gPlayerTag == "Yarizan") {
        const char* netName = N::GetPlayerName(N::PlayerId());
        if (netName && netName[0] != '\0') {
            gPlayerTag = CleanField(netName);
        }
    }
}

static Hash CashStatHash() {
    if (N::NetworkIsSessionStarted()) {
        int slot = 0;
        N::StatGetInt(N::GetHashKey("MPPLY_LAST_MP_CHAR"), &slot, -1);
        if (slot < 0 || slot > 1) slot = 0;
        char statName[64];
        std::snprintf(statName, sizeof(statName), "MP%d_WALLET_BALANCE", slot);
        return N::GetHashKey(statName);
    }
    Hash pedModel = N::GetEntityModel(N::PlayerPedId());
    if (pedModel == N::GetHashKey("player_one")) return N::GetHashKey("SP1_TOTAL_CASH");
    if (pedModel == N::GetHashKey("player_two")) return N::GetHashKey("SP2_TOTAL_CASH");
    return N::GetHashKey("SP0_TOTAL_CASH");
}

static int GetCash() {
    int cash = 0;
    N::StatGetInt(CashStatHash(), &cash, -1);
    return cash;
}

static void SetCash(int value) {
    if (value < 0) value = 0;
    N::StatSetInt(CashStatHash(), value, 1);
}

static std::string GarageFile() { return JoinPath(gSyncDir, "kurdrp_garage_" + gPlayerTag + ".db"); }
static std::string BazarFile()  { return JoinPath(gSyncDir, "kurdrp_bazar_online.db"); }
static std::string PayoutFile() { return JoinPath(gSyncDir, "kurdrp_bazar_payouts.db"); }

static void SaveGarageDB(const std::vector<OwnedCar>& cars) {
    std::ostringstream ss;
    for (const auto& c : cars) {
        ss << CleanField(c.uid) << "|" << CleanField(c.category) << "|"
           << CleanField(c.model) << "|" << CleanField(c.label) << "|"
           << c.price << "|" << c.primaryColor << "|" << c.secondaryColor << "\n";
    }
    AtomicWrite(GarageFile(), ss.str());
}

static void LoadGarageDB(std::vector<OwnedCar>& cars) {
    cars.clear();
    std::ifstream in(GarageFile().c_str());
    std::string line;
    while (std::getline(in, line)) {
        line = TrimStr(line);
        if (line.empty()) continue;
        std::istringstream ls(line);
        OwnedCar c;
        std::string pS, c1, c2;
        if (std::getline(ls, c.uid, '|') && std::getline(ls, c.category, '|') &&
            std::getline(ls, c.model, '|') && std::getline(ls, c.label, '|') &&
            std::getline(ls, pS, '|') && std::getline(ls, c1, '|') &&
            std::getline(ls, c2)) {
            c.price = std::atoi(pS.c_str());
            c.primaryColor = std::atoi(c1.c_str());
            c.secondaryColor = std::atoi(c2.c_str());
            cars.push_back(c);
        }
    }
}

static void SaveBazarDB(const std::vector<BazarListing>& items) {
    std::ostringstream ss;
    for (const auto& b : items) {
        ss << CleanField(b.listingId) << "|" << CleanField(b.sellerName) << "|"
           << CleanField(b.category) << "|" << CleanField(b.model) << "|"
           << CleanField(b.label) << "|" << b.price << "|"
           << b.primaryColor << "|" << b.secondaryColor << "\n";
    }
    AtomicWrite(BazarFile(), ss.str());
}

static void LoadBazarDB(std::vector<BazarListing>& items) {
    items.clear();
    std::ifstream in(BazarFile().c_str());
    std::string line;
    while (std::getline(in, line)) {
        line = TrimStr(line);
        if (line.empty()) continue;
        std::istringstream ls(line);
        BazarListing b;
        std::string pS, c1, c2;
        if (std::getline(ls, b.listingId, '|') && std::getline(ls, b.sellerName, '|') &&
            std::getline(ls, b.category, '|') && std::getline(ls, b.model, '|') &&
            std::getline(ls, b.label, '|') && std::getline(ls, pS, '|') &&
            std::getline(ls, c1, '|') && std::getline(ls, c2)) {
            b.price = std::atoi(pS.c_str());
            b.primaryColor = std::atoi(c1.c_str());
            b.secondaryColor = std::atoi(c2.c_str());
            if (!b.listingId.empty() && b.price > 0) items.push_back(b);
        }
    }
}

static void AddSellerPayout(const std::string& seller, int amount, const std::string& carLabel) {
    std::ostringstream ss;
    std::ifstream in(PayoutFile().c_str());
    if (in.is_open()) {
        ss << in.rdbuf();
        in.close();
    }
    ss << CleanField(seller) << "|" << amount << "|" << CleanField(carLabel) << "\n";
    AtomicWrite(PayoutFile(), ss.str());
}

static int ClaimSellerPayouts() {
    std::ifstream in(PayoutFile().c_str());
    if (!in.is_open()) return 0;
    std::ostringstream keep;
    std::string line;
    int gained = 0;
    bool changed = false;
    while (std::getline(in, line)) {
        line = TrimStr(line);
        if (line.empty()) continue;
        std::istringstream ls(line);
        std::string seller, amtS, carLabel;
        if (std::getline(ls, seller, '|') && std::getline(ls, amtS, '|') && std::getline(ls, carLabel)) {
            if (seller == gPlayerTag) {
                gained += std::atoi(amtS.c_str());
                changed = true;
            } else {
                keep << seller << "|" << amtS << "|" << carLabel << "\n";
            }
        }
    }
    in.close();
    if (changed) {
        AtomicWrite(PayoutFile(), keep.str());
        SetCash(GetCash() + gained);
    }
    return gained;
}
static Vehicle gPreviewVeh = 0;
static Vehicle gActiveVeh  = 0;
static std::string gPreviewModel;
static float gPreviewHeading = 0.0f;

static float Clamp01(float v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

static CarStats ReadModelStats(const std::string& modelName) {
    CarStats st = { 0.50f, 0.50f, 0.45f, 0.50f, 2 };
    Hash h = N::GetHashKey(modelName.c_str());
    if (!N::IsModelInCdimage(h) || !N::IsModelAVehicle(h)) return st;
    st.topSpeed = Clamp01(N::GetModelMaxSpeed(h) / 56.0f);
    st.accel    = Clamp01(N::GetModelAcceleration(h) / 0.42f);
    st.braking  = Clamp01(N::GetModelMaxBraking(h) / 1.35f);
    st.traction = Clamp01(N::GetModelMaxTraction(h) / 2.80f);
    int seats   = N::GetModelSeats(h);
    st.seats    = (seats > 0) ? seats : 2;
    return st;
}

static void ClearPreviewVehicle() {
    if (gPreviewVeh != 0 && N::DoesEntityExist(gPreviewVeh)) {
        N::SetEntityAsMissionEntity(gPreviewVeh, 1, 1);
        N::DeleteVehicle(&gPreviewVeh);
    }
    gPreviewVeh = 0;
    gPreviewModel.clear();
}

static void ShowPreviewVehicle(const std::string& modelName, const Vec3& pos, float baseHeading, int col1, int col2) {
    if (gPreviewVeh != 0 && gPreviewModel == modelName && N::DoesEntityExist(gPreviewVeh)) {
        gPreviewHeading += 0.35f;
        if (gPreviewHeading >= 360.0f) gPreviewHeading -= 360.0f;
        N::SetEntityHeading(gPreviewVeh, gPreviewHeading);
        return;
    }
    ClearPreviewVehicle();
    Hash h = N::GetHashKey(modelName.c_str());
    if (!N::IsModelInCdimage(h) || !N::IsModelAVehicle(h)) return;
    N::RequestModel(h);
    for (int i = 0; i < 60 && !N::HasModelLoaded(h); ++i) scriptWait(5);
    if (!N::HasModelLoaded(h)) return;

    gPreviewHeading = baseHeading;
    gPreviewVeh = N::CreateVehicle(h, pos.x, pos.y, pos.z, gPreviewHeading, 0, 0);
    if (gPreviewVeh != 0) {
        N::SetVehicleOnGroundProperly(gPreviewVeh);
        N::SetVehicleColours(gPreviewVeh, col1, col2);
        N::FreezeEntityPosition(gPreviewVeh, 1);
        N::SetEntityInvincible(gPreviewVeh, 1);
        N::SetVehicleDoorsLocked(gPreviewVeh, 2);
        gPreviewModel = modelName;
    }
    N::SetModelAsNoLongerNeeded(h);
}

static bool SpawnSinglePlayerCar(const OwnedCar& car, const Vec3& pos, float heading) {
    Hash h = N::GetHashKey(car.model.c_str());
    if (!N::IsModelInCdimage(h) || !N::IsModelAVehicle(h)) return false;

    if (gActiveVeh != 0 && N::DoesEntityExist(gActiveVeh)) {
        N::SetEntityAsMissionEntity(gActiveVeh, 1, 1);
        N::DeleteVehicle(&gActiveVeh);
        gActiveVeh = 0;
    }

    N::RequestModel(h);
    for (int i = 0; i < 80 && !N::HasModelLoaded(h); ++i) scriptWait(10);
    if (!N::HasModelLoaded(h)) return false;

    gActiveVeh = N::CreateVehicle(h, pos.x, pos.y, pos.z, heading, 1, 0);
    if (gActiveVeh != 0) {
        N::SetVehicleOnGroundProperly(gActiveVeh);
        N::SetVehicleColours(gActiveVeh, car.primaryColor, car.secondaryColor);
        N::SetVehicleEngineOn(gActiveVeh, 1, 1, 0);
        N::SetPedIntoVehicle(N::PlayerPedId(), gActiveVeh, -1);
    }
    N::SetModelAsNoLongerNeeded(h);
    return gActiveVeh != 0;
}
static void DrawTxt(const char* text, float x, float y, float scale, int r, int g, int b, int a, bool center = false) {
    N::SetTextFont(0);
    N::SetTextScale(scale, scale);
    N::SetTextColour(r, g, b, a);
    N::SetTextCentre(center ? 1 : 0);
    N::SetTextOutline();
    N::BeginText("STRING");
    N::AddTextStr(text);
    N::EndText(x, y);
}

static void DrawCircleMarker(const Vec3& p, float radius, int r, int g, int b, int a) {
    N::DrawMarker(1, p.x, p.y, p.z - 0.98f, radius * 2.0f, radius * 2.0f, 0.65f, r, g, b, a);
}

static void AddMapBlip(const Vec3& p, int sprite, int color, const char* name) {
    Blip b = N::AddBlipForCoord(p.x, p.y, p.z);
    N::SetBlipSprite(b, sprite);
    N::SetBlipColour(b, color);
    N::SetBlipScale(b, 0.8f);
    N::SetBlipAsShortRange(b, 1);
    N::SetBlipName(b, name);
}

static void DrawStatBar(const char* label, float ratio, float x, float y, float w) {
    DrawTxt(label, x - w * 0.46f, y - 0.011f, 0.25f, 225, 235, 245, 255, false);
    float barX = x + 0.03f;
    float barW = w * 0.50f;
    float barH = 0.010f;
    N::DrawRect(barX, y, barW, barH, 45, 50, 60, 210);
    float fillW = barW * Clamp01(ratio);
    N::DrawRect(barX - (barW - fillW) * 0.5f, y, fillW, barH, 60, 215, 125, 245);
}

static void DrawStatsCard(const std::string& title, const std::string& model, int price) {
    CarStats st = ReadModelStats(model);
    const float x = 0.82f, y = 0.26f, w = 0.26f;
    N::DrawRect(x, y, w, 0.23f, 12, 16, 22, 225);
    N::DrawRect(x, y - 0.095f, w, 0.040f, 20, 95, 185, 240);
    DrawTxt(title.c_str(), x, y - 0.107f, 0.30f, 255, 255, 255, 255, true);

    char info[96];
    std::snprintf(info, sizeof(info), "Nrx: $%d  |  Kursi: %d", price, st.seats);
    DrawTxt(info, x, y - 0.062f, 0.27f, 250, 220, 90, 255, true);

    DrawStatBar("XERAYI",  st.topSpeed, x, y - 0.015f, w);
    DrawStatBar("HEZ/ACC", st.accel,    x, y + 0.018f, w);
    DrawStatBar("BREK",    st.braking,  x, y + 0.051f, w);
    DrawStatBar("KESHAN",  st.traction, x, y + 0.084f, w);
}

static void DrawListMenu(const char* title, const std::vector<std::string>& rows, int selected, const char* footer) {
    const float x = 0.16f, w = 0.27f, headerY = 0.11f, headerH = 0.052f, rowH = 0.034f;
    N::DrawRect(x, headerY, w, headerH, 16, 78, 168, 240);
    DrawTxt(title, x, headerY - 0.015f, 0.36f, 255, 255, 255, 255, true);

    int total = (int)rows.size();
    int maxVis = 11;
    int start = (selected >= maxVis) ? (selected - maxVis + 1) : 0;
    int end = (std::min)(total, start + maxVis);

    float y = headerY + headerH * 0.5f + rowH * 0.5f;
    for (int i = start; i < end; ++i) {
        bool sel = (i == selected);
        N::DrawRect(x, y, w, rowH, sel ? 242 : 12, sel ? 242 : 14, sel ? 242 : 18, sel ? 240 : 205);
        DrawTxt(rows[i].c_str(), x - w * 0.45f, y - 0.012f, 0.27f,
                sel ? 15 : 240, sel ? 15 : 240, sel ? 15 : 240, 255, false);
        y += rowH;
    }
    N::DrawRect(x, y, w, 0.030f, 0, 0, 0, 225);
    DrawTxt(footer, x, y - 0.011f, 0.23f, 200, 225, 255, 255, true);
}
static MenuMode gMode = MENU_NONE;
static int gCatIdx = 0;
static int gRowIdx = 0;
static int gParkingIdx = 0;
static int gSellPriceStep = 0;
static ULONGLONG gLastSync = 0;
static ULONGLONG gLastKey  = 0;
static std::string gBannerMsg;
static ULONGLONG gBannerUntil = 0;

static std::vector<OwnedCar> gMyCars;
static std::vector<BazarListing> gOnlineBazar;

static const int kBazarPrices[] = {
    250000, 400000, 600000, 850000, 1100000, 1500000, 2000000, 2500000, 3000000
};
static const int kBazarPriceCount = (int)(sizeof(kBazarPrices) / sizeof(kBazarPrices[0]));

static void PushBanner(const std::string& msg) {
    gBannerMsg = msg;
    gBannerUntil = GetTickCount64() + 3600;
}

static float Dist3(const Vec3& a, const ScrVec3& b) {
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

static bool KeyUp()     { return (GetAsyncKeyState(VK_UP) & 1)     || N::IsControlJustPressed(2, 172); }
static bool KeyDown()   { return (GetAsyncKeyState(VK_DOWN) & 1)   || N::IsControlJustPressed(2, 173); }
static bool KeyLeft()   { return (GetAsyncKeyState(VK_LEFT) & 1)   || N::IsControlJustPressed(2, 174); }
static bool KeyRight()  { return (GetAsyncKeyState(VK_RIGHT) & 1)  || N::IsControlJustPressed(2, 175); }
static bool KeyAccept() { return (GetAsyncKeyState(VK_RETURN) & 1) || (GetAsyncKeyState('E') & 1) || N::IsControlJustPressed(2, 201); }
static bool KeyBack()   { return (GetAsyncKeyState(VK_BACK) & 1)   || (GetAsyncKeyState(VK_ESCAPE) & 1) || N::IsControlJustPressed(2, 202); }

static std::vector<int> FilteredCatalogIndices() {
    std::vector<int> out;
    std::string cat = kCategories[gCatIdx];
    for (int i = 0; i < kCatalogCount; ++i) {
        if (cat == "HAMW" || cat == kCatalog[i].category) out.push_back(i);
    }
    return out;
}

static void TickRoleplaySystem() {
    ULONGLONG now = GetTickCount64();
    if (now - gLastSync >= 2000) {
        gLastSync = now;
        LoadBazarDB(gOnlineBazar);
        int payout = ClaimSellerPayouts();
        if (payout > 0) PushBanner("Sayarakat la bazar froshra! +$" + std::to_string(payout));
    }

    ScrVec3 p = N::GetEntityCoords(N::PlayerPedId(), 1);
    DrawCircleMarker(kShowroomMarker, 2.3f, 0, 150, 255, 165);
    DrawCircleMarker(kBazarMarker,    2.3f, 255, 200, 0, 165);

    int nearPark = -1;
    for (int i = 0; i < kParkingCount; ++i) {
        DrawCircleMarker(kParkingSpots[i].marker, 2.3f, 0, 220, 95, 160);
        if (Dist3(kParkingSpots[i].marker, p) <= 2.7f) nearPark = i;
    }

    if (gMode == MENU_NONE) {
        if (Dist3(kShowroomMarker, p) <= 2.7f) {
            DrawTxt("[E / A] Mahrazi Sayara (Hamw Sayarakan)", 0.5f, 0.86f, 0.35f, 255, 255, 255, 255, true);
            if (KeyAccept() && now - gLastKey > 220) { gLastKey = now; gMode = MENU_SHOWROOM; gRowIdx = 0; }
        } else if (Dist3(kBazarMarker, p) <= 2.7f) {
            DrawTxt("[E / A] Bazari Online (Krin & Froshtn)", 0.5f, 0.86f, 0.35f, 255, 255, 255, 255, true);
            if (KeyAccept() && now - gLastKey > 220) { gLastKey = now; LoadBazarDB(gOnlineBazar); gMode = MENU_BAZAR_BUY; gRowIdx = 0; }
        } else if (nearPark >= 0) {
            DrawTxt("[E / A] Parkingi Sayara (Spawn)", 0.5f, 0.86f, 0.35f, 255, 255, 255, 255, true);
            if (KeyAccept() && now - gLastKey > 220) { gLastKey = now; LoadGarageDB(gMyCars); gParkingIdx = nearPark; gMode = MENU_PARKING; gRowIdx = 0; }
        }
    } else if (KeyBack() && now - gLastKey > 200) {
        gLastKey = now;
        ClearPreviewVehicle();
        gMode = (gMode == MENU_BAZAR_SELL) ? MENU_BAZAR_BUY : MENU_NONE;
        gRowIdx = 0;
    } else if (gMode == MENU_SHOWROOM) {
        if (KeyLeft() && now - gLastKey > 140)  { gLastKey = now; gCatIdx = (gCatIdx - 1 + kCategoryCount) % kCategoryCount; gRowIdx = 0; }
        if (KeyRight() && now - gLastKey > 140) { gLastKey = now; gCatIdx = (gCatIdx + 1) % kCategoryCount; gRowIdx = 0; }
        std::vector<int> list = FilteredCatalogIndices();
        int n = (int)list.size();
        if (gRowIdx >= n) gRowIdx = 0;
        if (KeyUp() && now - gLastKey > 120)    { gLastKey = now; gRowIdx = (gRowIdx - 1 + n) % n; }
        if (KeyDown() && now - gLastKey > 120)  { gLastKey = now; gRowIdx = (gRowIdx + 1) % n; }

        const CarCatalogItem& item = kCatalog[list[gRowIdx]];
        ShowPreviewVehicle(item.model, kShowroomPreview, kShowroomHeading, 111, 0);
        DrawStatsCard(item.label, item.model, item.price);

        std::vector<std::string> rows;
        for (int idx : list) {
            char buf[112];
            std::snprintf(buf, sizeof(buf), "%s  -  $%d", kCatalog[idx].label, kCatalog[idx].price);
            rows.push_back(buf);
        }
        char hdr[64], ftr[112];
        std::snprintf(hdr, sizeof(hdr), "MAHRAZ [%s]", kCategories[gCatIdx]);
        std::snprintf(ftr, sizeof(ftr), "CASH: $%d | Chap/Rast: Pol | E: Krin", GetCash());
        DrawListMenu(hdr, rows, gRowIdx, ftr);

        if (KeyAccept() && now - gLastKey > 220) {
            gLastKey = now;
            int cash = GetCash();
            if (cash < item.price) {
                PushBanner("Paray pewistt niya!");
            } else {
                SetCash(cash - item.price);
                OwnedCar oc = { MakeUid("CAR"), item.category, item.model, item.label, item.price, 111, 0 };
                gMyCars.push_back(oc);
                SaveGarageDB(gMyCars);
                ClearPreviewVehicle();
                SpawnSinglePlayerCar(oc, kShowroomSpawn, kShowroomHeading);
                gMode = MENU_NONE;
                PushBanner("Sayara krit: " + oc.label);
            }
        }
    } else if (gMode == MENU_PARKING) {
        std::vector<std::string> rows;
        if (gMyCars.empty()) rows.push_back("Hich sayarayakt niya!");
        for (const auto& c : gMyCars) rows.push_back(c.label);
        int n = (int)rows.size();
        if (KeyUp() && now - gLastKey > 130)   { gLastKey = now; gRowIdx = (gRowIdx - 1 + n) % n; }
        if (KeyDown() && now - gLastKey > 130) { gLastKey = now; gRowIdx = (gRowIdx + 1) % n; }
        if (!gMyCars.empty()) DrawStatsCard(gMyCars[gRowIdx].label, gMyCars[gRowIdx].model, gMyCars[gRowIdx].price);
        DrawListMenu(kParkingSpots[gParkingIdx].name, rows, gRowIdx, "E/A: Spawn | Back: Daxstn");
        if (KeyAccept() && now - gLastKey > 220) {
            gLastKey = now;
            if (!gMyCars.empty()) {
                SpawnSinglePlayerCar(gMyCars[gRowIdx], kParkingSpots[gParkingIdx].spawn, kParkingSpots[gParkingIdx].heading);
                PushBanner("Spawn kra: " + gMyCars[gRowIdx].label);
            }
            gMode = MENU_NONE;
        }
    } else if (gMode == MENU_BAZAR_BUY) {
        std::vector<std::string> rows;
        rows.push_back("+ DANANI SAYARAY XOM BO FROSHTN");
        for (const auto& b : gOnlineBazar) {
            char buf[112];
            std::snprintf(buf, sizeof(buf), "%s - $%d (%s)", b.label.c_str(), b.price, b.sellerName.c_str());
            rows.push_back(buf);
        }
        int n = (int)rows.size();
        if (gRowIdx >= n) gRowIdx = 0;
        if (KeyUp() && now - gLastKey > 130)   { gLastKey = now; gRowIdx = (gRowIdx - 1 + n) % n; }
        if (KeyDown() && now - gLastKey > 130) { gLastKey = now; gRowIdx = (gRowIdx + 1) % n; }
        if (gRowIdx > 0 && (size_t)(gRowIdx - 1) < gOnlineBazar.size()) {
            const BazarListing& b = gOnlineBazar[gRowIdx - 1];
            ShowPreviewVehicle(b.model, kBazarPreview, kBazarHeading, b.primaryColor, b.secondaryColor);
            DrawStatsCard(b.label, b.model, b.price);
        } else {
            ClearPreviewVehicle();
        }
        char ftr[112];
        std::snprintf(ftr, sizeof(ftr), "CASH: $%d | E/A: Halbzhardn | Back: Daxstn", GetCash());
        DrawListMenu("BAZARI ONLINE", rows, gRowIdx, ftr);

        if (KeyAccept() && now - gLastKey > 220) {
            gLastKey = now;
            if (gRowIdx == 0) {
                LoadGarageDB(gMyCars);
                if (!gMyCars.empty()) { gMode = MENU_BAZAR_SELL; gRowIdx = 0; }
                else PushBanner("Sayarat niya bo froshtn!");
            } else {
                size_t idx = (size_t)(gRowIdx - 1);
                BazarListing pick = gOnlineBazar[idx];
                if (pick.sellerName == gPlayerTag) {
                    gOnlineBazar.erase(gOnlineBazar.begin() + idx);
                    SaveBazarDB(gOnlineBazar);
                    gMyCars.push_back({ MakeUid("RET"), pick.category, pick.model, pick.label, pick.price, pick.primaryColor, pick.secondaryColor });
                    SaveGarageDB(gMyCars);
                    PushBanner("Sayarakat garandrayawa parking!");
                } else if (GetCash() >= pick.price) {
                    SetCash(GetCash() - pick.price);
                    gOnlineBazar.erase(gOnlineBazar.begin() + idx);
                    SaveBazarDB(gOnlineBazar);
                    AddSellerPayout(pick.sellerName, pick.price, pick.label);
                    OwnedCar oc = { MakeUid("BUY"), pick.category, pick.model, pick.label, pick.price, pick.primaryColor, pick.secondaryColor };
                    gMyCars.push_back(oc);
                    SaveGarageDB(gMyCars);
                    ClearPreviewVehicle();
                    SpawnSinglePlayerCar(oc, kBazarSpawn, kBazarHeading);
                    gMode = MENU_NONE;
                    PushBanner("La bazar krit: " + oc.label);
                } else {
                    PushBanner("Parat bash niya!");
                }
            }
        }
    } else if (gMode == MENU_BAZAR_SELL) {
        int n = (int)gMyCars.size();
        if (n == 0) { gMode = MENU_BAZAR_BUY; return; }
        if (KeyUp() && now - gLastKey > 130)    { gLastKey = now; gRowIdx = (gRowIdx - 1 + n) % n; }
        if (KeyDown() && now - gLastKey > 130)  { gLastKey = now; gRowIdx = (gRowIdx + 1) % n; }
if (KeyLeft() && now - gLastKey > 130)  { gLastKey = now; gSellPriceStep = (gSellPriceStep - 1 + kBazarPriceCount) % kBazarPriceCount; }
if (KeyRight() && now - gLastKey > 130) { gLastKey = now; gSellPriceStep = (gSellPriceStep + 1) % kBazarPriceCount; }
int sellPrice = kBazarPrices[gSellPriceStep];
std::vectorstd::string rows;
for (const auto& c : gMyCars) {
char buf[112];
std::snprintf(buf, sizeof(buf), "%s -> $%d", c.label.c_str(), sellPrice);
rows.push_back(buf);
}
DrawStatsCard(gMyCars[gRowIdx].label, gMyCars[gRowIdx].model, sellPrice);
DrawListMenu("FROSHTN LA BAZAR", rows, gRowIdx, "Chap/Rast: Nrx | E: Danan | Back: Garanawa");
if (KeyAccept() && now - gLastKey > 220) {
gLastKey = now;
OwnedCar c = gMyCars[gRowIdx];
gMyCars.erase(gMyCars.begin() + gRowIdx);
SaveGarageDB(gMyCars);
LoadBazarDB(gOnlineBazar);
gOnlineBazar.push_back({ MakeUid("LST"), gPlayerTag, c.category, c.model, c.label, sellPrice, c.primaryColor, c.secondaryColor });
SaveBazarDB(gOnlineBazar);
gMode = MENU_BAZAR_BUY;
gRowIdx = 0;
PushBanner("Danra la bazari online!");
}
}
if (now < gBannerUntil && !gBannerMsg.empty()) {
DrawTxt(gBannerMsg.c_str(), 0.5f, 0.78f, 0.34f, 120, 245, 150, 255, true);
}
}
static void CleanupAllSpawned() {
    ClearPreviewVehicle();
    if (gActiveVeh != 0 && N::DoesEntityExist(gActiveVeh)) {
        N::SetEntityAsMissionEntity(gActiveVeh, 1, 1);
        N::DeleteVehicle(&gActiveVeh);
        gActiveVeh = 0;
    }
}

void ScriptMain() {
    LoadSyncSettings();
    LoadGarageDB(gMyCars);
    LoadBazarDB(gOnlineBazar);

    AddMapBlip(kShowroomMarker, 225, 3, "MAHRAZ (SHOWROOM)");
    AddMapBlip(kBazarMarker,    523, 5, "BAZAR ONLINE");
    for (int i = 0; i < kParkingCount; ++i) {
        AddMapBlip(kParkingSpots[i].marker, 357, 2, "PARKING SAYARA");
    }

    while (true) {
        TickRoleplaySystem();
        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    (void)lpReserved;
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(hInstance);
            scriptRegister(hInstance, ScriptMain);
            break;
        case DLL_PROCESS_DETACH:
            CleanupAllSpawned();
            scriptUnregister(hInstance);
            break;
    }
    return TRUE;
}
