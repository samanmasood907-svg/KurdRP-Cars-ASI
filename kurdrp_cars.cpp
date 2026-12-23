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
static Vehicle GetVehiclePedIsIn(Ped ped, int last) { return Invoke<Vehicle>(0x9A9112A0FE9A4713ULL, ped, last); }
static Hash GetEntityModel(Entity e) { return Invoke<Hash>(0x9F47B058362C84B5ULL, e); }
static void SetPedIntoVehicle(Ped ped, Vehicle veh, int seat) { Invoke<void>(0xF75B0D629E1C063DULL, ped, veh, seat); }
static void RequestModel(Hash model) { Invoke<void>(0x963D27A58DF860ACULL, model); }
static bool HasModelLoaded(Hash model) { return Invoke<int>(0x98A4EB5D89A0C952ULL, model) != 0; }
static void SetModelAsNoLongerNeeded(Hash model) { Invoke<void>(0xE532F5D78798DAABULL, model); }
static Vehicle CreateVehicle(Hash model, float x, float y, float z, float heading, int isNetwork, int netMission) {
    return Invoke<Vehicle>(0xAF35D0D2583051B0ULL, model, x, y, z, heading, isNetwork, netMission);
}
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
    void* nullPtr = nullptr;
    Invoke<void>(0x28477EC23D892089ULL, type, x, y, z, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        sx, sy, sz, r, g, b, a, 0, 1, 2, 0, nullPtr, nullPtr, 0);
}
static void DrawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    Invoke<void>(0x3A618A217E5154F0ULL, x, y, w, h, r, g, b, a, 0);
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

static std::string ReadCurrentRole() {
    std::ifstream in("shadaxu_role.txt");
    std::string role;
    if (std::getline(in, role) && !role.empty()) return role;
    return "Civilian";
}
struct CarEntry {
    const char* model;
    const char* label;
    int price;
    int minPrice;
    int maxPrice;
};

static const CarEntry kCatalog[] = {
    { "blista",       "Blista (Compact)",       8000,   5000,   12000 },
    { "brioso",       "Brioso R/A (Compact)",   12000,  8000,   18000 },
    { "issi2",        "Issi (Compact)",         9000,   6000,   14000 },
    { "panto",        "Panto (Compact)",        7500,   4500,   11000 },
    { "asea",         "Asea (Sedan)",           10000,  6500,   15000 },
    { "asterope",     "Asterope (Sedan)",       14000,  9000,   21000 },
    { "fugitive",     "Fugitive (Sedan)",       18000,  12000,  26000 },
    { "kuruma",       "Kuruma (Sedan)",         45000,  32000,  65000 },
    { "schafter2",    "Schafter (Sedan)",       32000,  22000,  46000 },
    { "tailgater",    "Tailgater (Sedan)",      28000,  19000,  40000 },
    { "exemplar",     "Exemplar (Coupe)",       52000,  36000,  75000 },
    { "felon",        "Felon (Coupe)",          38000,  26000,  55000 },
    { "sentinel",     "Sentinel (Coupe)",       35000,  24000,  50000 },
    { "zion",         "Zion (Coupe)",           30000,  20000,  44000 },
    { "buccaneer",    "Buccaneer (Muscle)",     22000,  15000,  33000 },
    { "dominator",    "Dominator (Muscle)",     34000,  24000,  50000 },
    { "dukes",        "Dukes (Muscle)",         36000,  25000,  52000 },
    { "gauntlet",     "Gauntlet (Muscle)",      32000,  22000,  47000 },
    { "sabregt",      "Sabre Turbo (Muscle)",   27000,  18000,  40000 },
    { "baller",       "Baller (SUV)",           42000,  30000,  60000 },
    { "cavalcade",    "Cavalcade (SUV)",        34000,  24000,  49000 },
    { "dubsta",       "Dubsta (SUV)",           48000,  34000,  70000 },
    { "granger",      "Granger (SUV)",          29000,  20000,  42000 },
    { "huntley",      "Huntley S (SUV)",        55000,  38000,  78000 },
    { "bfinjection",  "BF Injection (Offroad)", 16000,  11000,  24000 },
    { "bifta",        "Bifta (Offroad)",        24000,  16000,  35000 },
    { "kamacho",      "Kamacho (Offroad)",      68000,  48000,  95000 },
    { "sandking",     "Sandking XL (Offroad)",  38000,  26000,  54000 },
    { "banshee",      "Banshee (Sports)",       75000,  55000,  110000 },
    { "carbonizzare", "Carbonizzare (Sports)",  95000,  68000,  135000 },
    { "comet2",       "Comet (Sports)",         82000,  58000,  120000 },
    { "coquette",     "Coquette (Sports)",      88000,  62000,  128000 },
    { "elegy2",       "Elegy RH8 (Sports)",     65000,  45000,  95000 },
    { "feltzer2",     "Feltzer (Sports)",       80000,  56000,  115000 },
    { "jester",       "Jester (Sports)",        110000, 78000,  155000 },
    { "massacro",     "Massacro (Sports)",      115000, 82000,  165000 },
    { "ninef",        "9F (Sports)",            86000,  60000,  125000 },
    { "sultan",       "Sultan (Sports)",        42000,  30000,  62000 },
    { "adder",        "Adder (Super)",          280000, 200000, 390000 },
    { "bullet",       "Bullet (Super)",         130000, 92000,  185000 },
    { "cheetah",      "Cheetah (Super)",        210000, 150000, 295000 },
    { "entityxf",     "Entity XF (Super)",      240000, 170000, 340000 },
    { "infernus",     "Infernus (Super)",       165000, 118000, 235000 },
    { "osiris",       "Osiris (Super)",         320000, 225000, 440000 },
    { "t20",          "T20 (Super)",            350000, 250000, 480000 },
    { "turismor",     "Turismo R (Super)",      195000, 140000, 275000 },
    { "vacca",        "Vacca (Super)",          145000, 105000, 210000 },
    { "zentorno",     "Zentorno (Super)",       250000, 180000, 355000 },
    { "akuma",        "Akuma (Bike)",           15000,  10000,  23000 },
    { "bati",         "Bati 801 (Bike)",        22000,  15000,  33000 },
    { "hakuchou",     "Hakuchou (Bike)",        45000,  32000,  65000 },
    { "sanchez",      "Sanchez (Bike)",         11000,  7500,   17000 },
    { "bison",        "Bison (Pickup)",         24000,  16000,  35000 },
    { "rumpo",        "Rumpo (Van)",            18000,  12000,  27000 },
    { "speedo",       "Speedo (Van)",           16000,  11000,  24000 }
};

struct SpawnSpot {
    Vec3 pos;
    float heading;
    int catalogIdx;
    const char* name;
};

static const SpawnSpot kMapSpawns[] = {
    { { -33.8f,   -1102.0f, 26.4f  }, 70.0f,  32, "Spawn: PDM Pillbox" },
    { { 232.0f,   -791.0f,  30.6f  }, 160.0f, 7,  "Spawn: Legion Square" },
    { { -1178.0f, -891.0f,  13.8f  }, 300.0f, 11, "Spawn: Vespucci Canals" },
    { { -1646.0f, -1008.0f, 13.0f  }, 50.0f,  28, "Spawn: Del Perro Pier" },
    { { -710.0f,  -150.0f,  37.4f  }, 120.0f, 21, "Spawn: Rockford Hills" },
    { { 374.0f,   265.0f,   103.0f }, 340.0f, 34, "Spawn: Vinewood Blvd" },
    { { 1148.0f,  -315.0f,  69.2f  }, 100.0f, 15, "Spawn: Mirror Park" },
    { { 845.0f,   -1035.0f, 27.6f  }, 0.0f,   18, "Spawn: La Mesa" },
    { { -1028.0f, -2732.0f, 20.1f  }, 240.0f, 47, "Spawn: LSIA Airport" },
    { { 1728.0f,  3315.0f,  41.2f  }, 195.0f, 26, "Spawn: Sandy Shores" },
    { { 1966.0f,  3748.0f,  32.3f  }, 30.0f,  27, "Spawn: Route 68" },
    { { -115.0f,  6462.0f,  31.6f  }, 45.0f,  51, "Spawn: Paleto Bay" }
};

static const Vec3 kDealerGarage = { -44.2f, -1097.4f, 26.4f };
static const Vec3 kOnlineMarket = { -56.8f, -1096.6f, 26.4f };
static const char* kMarketFile  = "kurdrp_market.txt";

struct MarketListing {
    int id;
    std::string seller;
    int catalogIdx;
    int price;
};
static const CarEntry* FindByModelHash(Hash h, int* outIdx) {
    int count = static_cast<int>(sizeof(kCatalog) / sizeof(kCatalog[0]));
    for (int i = 0; i < count; ++i) {
        if (Joaat(kCatalog[i].model) == h) {
            if (outIdx) *outIdx = i;
            return &kCatalog[i];
        }
    }
    return nullptr;
}

static std::vector<MarketListing> LoadListings() {
    std::vector<MarketListing> items;
    std::ifstream in(kMarketFile);
    std::string line;
    int count = static_cast<int>(sizeof(kCatalog) / sizeof(kCatalog[0]));
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, seller, idxStr, priceStr;
        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, seller, '|') &&
            std::getline(ss, idxStr, '|') &&
            std::getline(ss, priceStr, '|')) {
            MarketListing l;
            l.id = std::atoi(idStr.c_str());
            l.seller = seller;
            l.catalogIdx = std::atoi(idxStr.c_str());
            l.price = std::atoi(priceStr.c_str());
            if (l.catalogIdx >= 0 && l.catalogIdx < count) {
                const CarEntry& c = kCatalog[l.catalogIdx];
                l.price = std::clamp(l.price, c.minPrice, c.maxPrice);
                items.push_back(l);
            }
        }
    }
    return items;
}

static void SaveListings(const std::vector<MarketListing>& items) {
    std::ofstream out(kMarketFile, std::ios::trunc);
    for (const auto& l : items) {
        out << l.id << "|" << l.seller << "|" << l.catalogIdx << "|" << l.price << "\n";
    }
}

static Vehicle SpawnCarAt(const char* modelName, const Vec3& pos, float heading, bool putInside) {
    Hash h = Joaat(modelName);
    RequestModel(h);
    ULONGLONG start = GetTickCount64();
    while (!HasModelLoaded(h) && (GetTickCount64() - start < 3000)) {
        scriptWait(10);
    }
    if (!HasModelLoaded(h)) return 0;
    Vehicle v = CreateVehicle(h, pos.x, pos.y, pos.z, heading, 1, 0);
    if (putInside && v != 0) {
        SetPedIntoVehicle(PlayerPedId(), v, -1);
    }
    SetModelAsNoLongerNeeded(h);
    return v;
}

static void CreateAllMapBlips() {
    Blip dealer = AddBlipForCoord(kDealerGarage.x, kDealerGarage.y, kDealerGarage.z);
    SetBlipSprite(dealer, 225);
    SetBlipColour(dealer, 2);
    SetBlipAsShortRange(dealer, 0);
    SetBlipName(dealer, "Garage Krin w Froshtn");

    Blip market = AddBlipForCoord(kOnlineMarket.x, kOnlineMarket.y, kOnlineMarket.z);
    SetBlipSprite(market, 523);
    SetBlipColour(market, 5);
    SetBlipAsShortRange(market, 0);
    SetBlipName(market, "Bazary Online (Min/Max)");

    for (const auto& s : kMapSpawns) {
        Blip b = AddBlipForCoord(s.pos.x, s.pos.y, s.pos.z);
        SetBlipSprite(b, 326);
        SetBlipColour(b, 3);
        SetBlipAsShortRange(b, 0);
        SetBlipName(b, s.name);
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

    const int kCatalogCount = static_cast<int>(sizeof(kCatalog) / sizeof(kCatalog[0]));
    const int kSpawnCount = static_cast<int>(sizeof(kMapSpawns) / sizeof(kMapSpawns[0]));
    std::vector<bool> spawnedSpots(kSpawnCount, false);

    int menuMode = 0;
    int selected = 0;
    int sellPrice = kCatalog[0].price;
    ULONGLONG lastKey = 0;

    while (true) {
        scriptWait(0);

        Ped ped = PlayerPedId();
        Vec3 pPos = GetEntityCoords(ped);

        for (int i = 0; i < kSpawnCount; ++i) {
            float d = Dist(pPos, kMapSpawns[i].pos);
            if (!spawnedSpots[i] && d < 180.0f) {
                const CarEntry& c = kCatalog[kMapSpawns[i].catalogIdx];
                SpawnCarAt(c.model, kMapSpawns[i].pos, kMapSpawns[i].heading, false);
                spawnedSpots[i] = true;
            } else if (spawnedSpots[i] && d > 260.0f) {
                spawnedSpots[i] = false;
            }
        }

        DrawMarker(1, kDealerGarage.x, kDealerGarage.y, kDealerGarage.z - 1.0f, 2.2f, 2.2f, 1.0f, 0, 200, 90, 160);
        DrawMarker(1, kOnlineMarket.x, kOnlineMarket.y, kOnlineMarket.z - 1.0f, 2.2f, 2.2f, 1.0f, 240, 190, 0, 160);

        float dDealer = Dist(pPos, kDealerGarage);
        float dMarket = Dist(pPos, kOnlineMarket);
        bool padA = ControlJustPressed(2, 201);
        bool padX = ControlJustPressed(2, 203);

        if (menuMode == 0) {
            if (dDealer < 3.0f) {
                DrawText2D("~g~[A / E]~w~ Garage Krin w Froshtn | ~r~[X]~w~ Laydan", 0.32f, 0.85f, 0.40f, 255, 255, 255, 255);
                if (padA || KeyTap('E', lastKey)) {
                    menuMode = 1;
                    selected = 0;
                }
            } else if (dMarket < 3.0f) {
                DrawText2D("~y~[A / E]~w~ Bazary Online (Min/Max) | ~r~[X]~w~ Laydan", 0.32f, 0.85f, 0.40f, 255, 255, 255, 255);
                if (padA || KeyTap('E', lastKey)) {
                    menuMode = 2;
                    selected = 0;
                    Vehicle cur = GetVehiclePedIsIn(ped, 0);
                    int cIdx = 0;
                    if (cur && FindByModelHash(GetEntityModel(cur), &cIdx)) {
                        sellPrice = kCatalog[cIdx].price;
                    }
                }
            }
            continue;
        }

        if (padX || KeyTap(VK_BACK, lastKey) || KeyTap(VK_ESCAPE, lastKey)) {
            menuMode = 0;
            continue;
        }

        if (menuMode == 1) {
            if (ControlJustPressed(2, 188) || KeyTap(VK_UP, lastKey))   selected = (selected - 1 + kCatalogCount) % kCatalogCount;
            if (ControlJustPressed(2, 187) || KeyTap(VK_DOWN, lastKey)) selected = (selected + 1) % kCatalogCount;

            DrawRect(0.18f, 0.42f, 0.30f, 0.54f, 15, 15, 20, 220);
            std::string roleTitle = "GARAGE (" + ReadCurrentRole() + ")";
            DrawText2D(roleTitle.c_str(), 0.045f, 0.168f, 0.36f, 80, 255, 120, 255);

            int start = (selected / 10) * 10;
            int end = (std::min)(start + 10, kCatalogCount);
            float y = 0.220f;
            for (int i = start; i < end; ++i) {
                char row[160];
                std::snprintf(row, sizeof(row), "%s%s - $%d",
                    (i == selected ? "> " : "  "), kCatalog[i].label, kCatalog[i].price);
                DrawText2D(row, 0.045f, y, 0.32f,
                    i == selected ? 255 : 220,
                    i == selected ? 220 : 220,
                    i == selected ? 60 : 220, 255);
                y += 0.036f;
            }

            char bounds[160];
            std::snprintf(bounds, sizeof(bounds), "Min: $%d | Max: $%d | Cash: $%d",
                kCatalog[selected].minPrice, kCatalog[selected].maxPrice, GetCash());
            DrawText2D(bounds, 0.045f, 0.595f, 0.29f, 160, 220, 255, 255);
            DrawText2D("[A/ENTER] Krin | [S] Froshtn | [X] Laydan", 0.045f, 0.630f, 0.28f, 200, 200, 200, 255);

            if (padA || KeyTap(VK_RETURN, lastKey)) {
                int cash = GetCash();
                const CarEntry& c = kCatalog[selected];
                if (cash >= c.price) {
                    SetCash(cash - c.price);
                    SpawnCarAt(c.model, { -38.0f, -1105.0f, 26.4f }, 70.0f, true);
                    Notify("~g~[GARAGE] ~w~Sayarakat ba sarkawtwy kri!");
                    menuMode = 0;
                } else {
                    Notify("~r~[GARAGE] ~w~Paray girfant tawaw niya!");
                }
            } else if (KeyTap('S', lastKey)) {
                Vehicle cur = GetVehiclePedIsIn(ped, 0);
                int idx = -1;
                if (cur && FindByModelHash(GetEntityModel(cur), &idx)) {
                    SetCash(GetCash() + kCatalog[idx].minPrice);
                    Notify("~g~[GARAGE] ~w~Sayarakat ba nrxi Min frosht!");
                } else {
                    Notify("~r~[GARAGE] ~w~Sareta bcho naw sayarayak!");
                }
            }
        } else if (menuMode == 2) {
            std::vector<MarketListing> listings = LoadListings();
            int listCount = static_cast<int>(listings.size());
            if (listCount > 0) {
                selected %= listCount;
                if (ControlJustPressed(2, 188) || KeyTap(VK_UP, lastKey))   selected = (selected - 1 + listCount) % listCount;
                if (ControlJustPressed(2, 187) || KeyTap(VK_DOWN, lastKey)) selected = (selected + 1) % listCount;
            } else {
                selected = 0;
            }

            Vehicle cur = GetVehiclePedIsIn(ped, 0);
            int myIdx = -1;
            const CarEntry* myCar = cur ? FindByModelHash(GetEntityModel(cur), &myIdx) : nullptr;
            if (myCar) {
                sellPrice = std::clamp(sellPrice, myCar->minPrice, myCar->maxPrice);
                int step = (std::max)(500, (myCar->maxPrice - myCar->minPrice) / 20);
                if (ControlJustPressed(2, 189) || KeyTap(VK_LEFT, lastKey))  sellPrice = (std::max)(myCar->minPrice, sellPrice - step);
                if (ControlJustPressed(2, 190) || KeyTap(VK_RIGHT, lastKey)) sellPrice = (std::min)(myCar->maxPrice, sellPrice + step);
            }

            DrawRect(0.20f, 0.42f, 0.34f, 0.54f, 15, 15, 20, 220);
            DrawText2D("BAZARY ONLINE (KRIN / FROSHTN)", 0.045f, 0.168f, 0.36f, 255, 215, 40, 255);

            float y = 0.220f;
            if (listCount == 0) {
                DrawText2D("Hich sayarayak bo froshtn dananrawa.", 0.045f, y, 0.32f, 200, 200, 200, 255);
            } else {
                int start = (selected / 8) * 8;
                int end = (std::min)(start + 8, listCount);
                for (int i = start; i < end; ++i) {
                    const MarketListing& item = listings[i];
                    const CarEntry& c = kCatalog[item.catalogIdx];
                    char row[192];
                    std::snprintf(row, sizeof(row), "%s%s - $%d (%s)",
                        (i == selected ? "> " : "  "), c.label, item.price, item.seller.c_str());
                    DrawText2D(row, 0.045f, y, 0.30f,
                        i == selected ? 255 : 220,
                        i == selected ? 225 : 220,
                        i == selected ? 60 : 220, 255);
                    y += 0.036f;
                }
            }

            if (myCar) {
                char info[192];
                std::snprintf(info, sizeof(info), "Danani sayarakat: $%d (Min $%d - Max $%d)",
                    sellPrice, myCar->minPrice, myCar->maxPrice);
                DrawText2D(info, 0.045f, 0.585f, 0.28f, 120, 255, 160, 255);
                DrawText2D("[LEFT/RIGHT] Nrx | [F] Danan bo Froshtn", 0.045f, 0.620f, 0.28f, 200, 200, 200, 255);
            }
            DrawText2D("[A/ENTER] Krin | [X] Laydan", 0.045f, 0.650f, 0.28f, 200, 200, 200, 255);

            if (KeyTap('F', lastKey) && myCar) {
                int nextId = listings.empty() ? 1 : (listings.back().id + 1);
                const char* pName = GetPlayerNameStr(PlayerId());
                listings.push_back({ nextId, pName ? pName : "Player", myIdx, sellPrice });
                SaveListings(listings);
                Notify("~g~[BAZAR] ~w~Sayarakat ba nrxi Min/Max danra bo froshtn!");
            } else if ((padA || KeyTap(VK_RETURN, lastKey)) && listCount > 0) {
                MarketListing bought = listings[selected];
                int cash = GetCash();
                if (cash >= bought.price) {
                    const CarEntry& c = kCatalog[bought.catalogIdx];
                    SetCash(cash - bought.price);
                    listings.erase(listings.begin() + selected);
                    SaveListings(listings);
                    SpawnCarAt(c.model, { -62.0f, -1104.0f, 26.4f }, 70.0f, true);
                    Notify("~g~[BAZAR] ~w~Sayarakay playere online ba sarkawtwy kri!");
                    menuMode = 0;
                } else {
                    Notify("~r~[BAZAR] ~w~Paray girfant tawaw niya!");
                }
            }
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        scriptRegister(hModule, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(hModule);
    }
    return TRUE;
}
