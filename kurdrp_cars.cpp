#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>

#include "inc/natives.h"
#include "inc/types.h"
#include "inc/enums.h"
#include "inc/main.h"

struct Vec3 {
    float x, y, z;
};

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
#pragma once
#include "kurdrp_part1_types.h"

static const char* kCategories[] = {
    "HAMW",
    "SUPER",
    "SPORTS",
    "MUSCLE",
    "CLASSICS",
    "SEDAN",
    "COUPE",
    "SUV",
    "OFFROAD",
    "MOTO",
    "COMPACT",
    "VAN"
};
static const int kCategoryCount = (int)(sizeof(kCategories) / sizeof(kCategories[0]));

static const CarCatalogItem kCatalog[] = {
    // SUPER
    { "SUPER",    "adder",       "Truffade Adder",           1850000 },
    { "SUPER",    "zentorno",    "Pegassi Zentorno",         1650000 },
    { "SUPER",    "t20",         "Progen T20",               2400000 },
    { "SUPER",    "osiris",      "Pegassi Osiris",           2200000 },
    { "SUPER",    "entityxf",    "Overflod Entity XF",       1750000 },
    { "SUPER",    "turismor",    "Grotti Turismo R",         1550000 },
    { "SUPER",    "vacca",       "Pegassi Vacca",            1250000 },
    { "SUPER",    "infernus",    "Pegassi Infernus",         1350000 },
    { "SUPER",    "cheetah",     "Grotti Cheetah",           1450000 },
    { "SUPER",    "voltic",      "Coil Voltic",              1100000 },
    { "SUPER",    "bullet",      "Vapid Bullet",             1050000 },
    { "SUPER",    "nero",        "Truffade Nero",            2650000 },
    { "SUPER",    "xa21",        "Ocelot XA-21",             2800000 },
    { "SUPER",    "vagner",      "Dewbauchee Vagner",        2500000 },
    { "SUPER",    "krieger",     "Benefactor Krieger",       3200000 },
    { "SUPER",    "emerus",      "Progen Emerus",            3100000 },
    { "SUPER",    "thrax",       "Truffade Thrax",           2950000 },

    // SPORTS
    { "SPORTS",   "elegy2",      "Annis Elegy RH8",          520000  },
    { "SPORTS",   "sultanrs",    "Karin Sultan RS",          780000  },
    { "SPORTS",   "kuruma",      "Karin Kuruma",             640000  },
    { "SPORTS",   "kuruma2",     "Karin Kuruma Armored",     1150000 },
    { "SPORTS",   "jester",      "Dinka Jester",             690000  },
    { "SPORTS",   "massacro",    "Dewbauchee Massacro",      720000  },
    { "SPORTS",   "comet2",      "Pfister Comet",            590000  },
    { "SPORTS",   "comet5",      "Pfister Comet SR",         1250000 },
    { "SPORTS",   "feltzer2",    "Benefactor Feltzer",       610000  },
    { "SPORTS",   "banshee",     "Bravado Banshee",          560000  },
    { "SPORTS",   "carbonizzare","Grotti Carbonizzare",      680000  },
    { "SPORTS",   "coquette",    "Invetero Coquette",        620000  },
    { "SPORTS",   "ninef",       "Obey 9F",                  580000  },
    { "SPORTS",   "rapidgt",     "Dewbauchee Rapid GT",      570000  },
    { "SPORTS",   "surano",      "Benefactor Surano",        550000  },
    { "SPORTS",   "buffalo2",    "Bravado Buffalo S",        490000  },
    { "SPORTS",   "pariah",      "Ocelot Pariah",            1680000 },
    { "SPORTS",   "italigto",    "Grotti Itali GTO",         1950000 },
    { "SPORTS",   "jugular",     "Ocelot Jugular",           1420000 },
    { "SPORTS",   "drafter",     "Obey 8F Drafter",          980000  },

    // MUSCLE
    { "MUSCLE",   "dominator",   "Vapid Dominator",          340000  },
    { "MUSCLE",   "dominator3",  "Vapid Dominator GTX",      760000  },
    { "MUSCLE",   "gauntlet",    "Bravado Gauntlet",         320000  },
    { "MUSCLE",   "gauntlet4",   "Bravado Gauntlet Hellfire",890000  },
    { "MUSCLE",   "sabregt",     "Declasse Sabre Turbo",     310000  },
    { "MUSCLE",   "ruiner",      "Imponte Ruiner",           280000  },
    { "MUSCLE",   "phoenix",     "Imponte Phoenix",          290000  },
    { "MUSCLE",   "dukes",       "Imponte Dukes",            360000  },
    { "MUSCLE",   "vigero",      "Declasse Vigero",          260000  },
    { "MUSCLE",   "buffalo4",    "Bravado Buffalo STX",      1380000 },

    // CLASSICS
    { "CLASSICS", "ztype",       "Truffade Z-Type",          1900000 },
    { "CLASSICS", "stinger",     "Grotti Stinger",           1120000 },
    { "CLASSICS", "monroe",      "Pegassi Monroe",           980000  },
    { "CLASSICS", "jb700",       "Dewbauchee JB 700",        860000  },
    { "CLASSICS", "coquette2",   "Invetero Coquette Classic",920000  },
    { "CLASSICS", "turismo2",    "Grotti Turismo Classic",   1240000 },
    { "CLASSICS", "cheetah2",    "Grotti Cheetah Classic",   1280000 },
    { "CLASSICS", "infernus2",   "Pegassi Infernus Classic", 1210000 },

    // SEDAN
    { "SEDAN",    "tailgater",   "Obey Tailgater",           390000  },
    { "SEDAN",    "schafter2",   "Benefactor Schafter",      420000  },
    { "SEDAN",    "oracle2",     "Ubermacht Oracle",         360000  },
    { "SEDAN",    "fugitive",    "Cheval Fugitive",          270000  },
    { "SEDAN",    "superd",      "Enus Super Diamond",       780000  },
    { "SEDAN",    "cognoscenti", "Enus Cognoscenti",         820000  },
    { "SEDAN",    "washington",  "Albany Washington",        220000  },
    { "SEDAN",    "primo",       "Albany Primo",             190000  },

    // COUPE
    { "COUPE",    "exemplar",    "Dewbauchee Exemplar",      540000  },
    { "COUPE",    "felon",       "Lampadati Felon",          410000  },
    { "COUPE",    "zion",        "Ubermacht Zion",           380000  },
    { "COUPE",    "sentinel",    "Ubermacht Sentinel",       370000  },
    { "COUPE",    "f620",        "Ocelot F620",              460000  },
    { "COUPE",    "windsor",     "Enus Windsor",             1180000 },

    // SUV
    { "SUV",      "baller2",     "Gallivanter Baller",       620000  },
    { "SUV",      "cavalcade2",  "Albany Cavalcade",         510000  },
    { "SUV",      "dubsta",      "Benefactor Dubsta",        680000  },
    { "SUV",      "granger",     "Declasse Granger",         480000  },
    { "SUV",      "huntley",     "Enus Huntley S",           740000  },
    { "SUV",      "rocoto",      "Obey Rocoto",              490000  },
    { "SUV",      "toros",       "Pegassi Toros",            1520000 },
    { "SUV",      "rebla",       "Ubermacht Rebla GTS",      1190000 },

    // OFFROAD
    { "OFFROAD",  "sandking",    "Vapid Sandking XL",        440000  },
    { "OFFROAD",  "bifta",       "BF Bifta",                 240000  },
    { "OFFROAD",  "brawler",     "Coil Brawler",             790000  },
    { "OFFROAD",  "insurgent2",  "HVY Insurgent",            1750000 },
    { "OFFROAD",  "kamacho",     "Canis Kamacho",            680000  },
    { "OFFROAD",  "dubsta3",     "Benefactor Dubsta 6x6",    980000  },
    { "OFFROAD",  "rebel2",      "Karin Rebel",              210000  },

    // MOTO
    { "MOTO",     "bati",        "Pegassi Bati 801",         290000  },
    { "MOTO",     "akuma",       "Dinka Akuma",              260000  },
    { "MOTO",     "hakuchou",    "Shitzu Hakuchou",          480000  },
    { "MOTO",     "double",      "Dinka Double-T",           275000  },
    { "MOTO",     "sanchez",     "Maibatsu Sanchez",         165000  },
    { "MOTO",     "shotaro",     "Nagasaki Shotaro",         1650000 },

    // COMPACT
    { "COMPACT",  "blista",      "Dinka Blista",             145000  },
    { "COMPACT",  "issi2",       "Weeny Issi",               160000  },
    { "COMPACT",  "panto",       "Benefactor Panto",         135000  },
    { "COMPACT",  "brioso",      "Grotti Brioso R/A",        215000  },

    // VAN
    { "VAN",      "speedo",      "Vapid Speedo",             230000  },
    { "VAN",      "rumpo",       "Bravado Rumpo",            210000  },
    { "VAN",      "burrito3",    "Declasse Burrito",         225000  },
    { "VAN",      "youga",       "Bravado Youga",            195000  }
};
static const int kCatalogCount = (int)(sizeof(kCatalog) / sizeof(kCatalog[0]));
#pragma once
#include "kurdrp_part1_types.h"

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
#pragma once
#include "kurdrp_part1_types.h"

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
        const char* netName = PLAYER::GET_PLAYER_NAME(PLAYER::PLAYER_ID());
        if (netName && netName[0] != '\0') {
            gPlayerTag = CleanField(netName);
        }
    }
}

static Hash CashStatHash() {
    if (NETWORK::NETWORK_IS_SESSION_STARTED()) {
        int slot = 0;
        STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MPPLY_LAST_MP_CHAR"), &slot, -1);
        if (slot < 0 || slot > 1) slot = 0;
        char statName[64];
        std::snprintf(statName, sizeof(statName), "MP%d_WALLET_BALANCE", slot);
        return GAMEPLAY::GET_HASH_KEY(statName);
    }
    Hash pedModel = ENTITY::GET_ENTITY_MODEL(PLAYER::PLAYER_PED_ID());
    if (pedModel == GAMEPLAY::GET_HASH_KEY((char*)"player_one")) {
        return GAMEPLAY::GET_HASH_KEY((char*)"SP1_TOTAL_CASH");
    }
    if (pedModel == GAMEPLAY::GET_HASH_KEY((char*)"player_two")) {
        return GAMEPLAY::GET_HASH_KEY((char*)"SP2_TOTAL_CASH");
    }
    return GAMEPLAY::GET_HASH_KEY((char*)"SP0_TOTAL_CASH");
}

static int GetCash() {
    int cash = 0;
    STATS::STAT_GET_INT(CashStatHash(), &cash, -1);
    return cash;
}

static void SetCash(int value) {
    if (value < 0) value = 0;
    STATS::STAT_SET_INT(CashStatHash(), value, TRUE);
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
    if (!in.is_open()) return;
    std::string line;
    while (std::getline(in, line)) {
        line = TrimStr(line);
        if (line.empty()) continue;
        std::istringstream ls(line);
        OwnedCar c;
        std::string pS, c1, c2;
        if (std::getline(ls, c.uid, '|') &&
            std::getline(ls, c.category, '|') &&
            std::getline(ls, c.model, '|') &&
            std::getline(ls, c.label, '|') &&
            std::getline(ls, pS, '|') &&
            std::getline(ls, c1, '|') &&
            std::getline(ls, c2)) {
            c.price = atoi(pS.c_str());
            c.primaryColor = atoi(c1.c_str());
            c.secondaryColor = atoi(c2.c_str());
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
    if (!in.is_open()) return;
    std::string line;
    while (std::getline(in, line)) {
        line = TrimStr(line);
        if (line.empty()) continue;
        std::istringstream ls(line);
        BazarListing b;
        std::string pS, c1, c2;
        if (std::getline(ls, b.listingId, '|') &&
            std::getline(ls, b.sellerName, '|') &&
            std::getline(ls, b.category, '|') &&
            std::getline(ls, b.model, '|') &&
            std::getline(ls, b.label, '|') &&
            std::getline(ls, pS, '|') &&
            std::getline(ls, c1, '|') &&
            std::getline(ls, c2)) {
            b.price = atoi(pS.c_str());
            b.primaryColor = atoi(c1.c_str());
            b.secondaryColor = atoi(c2.c_str());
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
        if (std::getline(ls, seller, '|') &&
            std::getline(ls, amtS, '|') &&
            std::getline(ls, carLabel)) {
            if (seller == gPlayerTag) {
                gained += atoi(amtS.c_str());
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
#pragma once
#include "kurdrp_part1_types.h"

static Vehicle gPreviewVeh = 0;
static Vehicle gActiveVeh  = 0;
static std::string gPreviewModel = "";
static float gPreviewHeading = 0.0f;

static float Clamp01(float v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

static CarStats ReadModelStats(const std::string& modelName) {
    CarStats st = { 0.50f, 0.50f, 0.45f, 0.50f, 2 };
    Hash h = GAMEPLAY::GET_HASH_KEY((char*)modelName.c_str());
    if (!STREAMING::IS_MODEL_IN_CDIMAGE(h) || !STREAMING::IS_MODEL_A_VEHICLE(h)) {
        return st;
    }
    float maxSpd = VEHICLE::GET_VEHICLE_MODEL_ESTIMATED_MAX_SPEED(h);
    float accel  = VEHICLE::GET_VEHICLE_MODEL_ACCELERATION(h);
    float brake  = VEHICLE::GET_VEHICLE_MODEL_MAX_BRAKING(h);
    float tract  = VEHICLE::GET_VEHICLE_MODEL_MAX_TRACTION(h);
    int seats    = VEHICLE::GET_VEHICLE_MODEL_NUMBER_OF_SEATS(h);

    st.topSpeed = Clamp01(maxSpd / 56.0f);
    st.accel    = Clamp01(accel / 0.42f);
    st.braking  = Clamp01(brake / 1.35f);
    st.traction = Clamp01(tract / 2.80f);
    st.seats    = (seats > 0) ? seats : 2;
    return st;
}

static void ClearPreviewVehicle() {
    if (gPreviewVeh != 0 && ENTITY::DOES_ENTITY_EXIST(gPreviewVeh)) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(gPreviewVeh, TRUE, TRUE);
        VEHICLE::DELETE_VEHICLE(&gPreviewVeh);
    }
    gPreviewVeh = 0;
    gPreviewModel.clear();
}

static void ShowPreviewVehicle(const std::string& modelName, const Vec3& pos, float baseHeading, int col1, int col2) {
    if (gPreviewVeh != 0 && gPreviewModel == modelName && ENTITY::DOES_ENTITY_EXIST(gPreviewVeh)) {
        gPreviewHeading += 0.35f;
        if (gPreviewHeading >= 360.0f) gPreviewHeading -= 360.0f;
        ENTITY::SET_ENTITY_HEADING(gPreviewVeh, gPreviewHeading);
        return;
    }
    ClearPreviewVehicle();
    Hash h = GAMEPLAY::GET_HASH_KEY((char*)modelName.c_str());
    if (!STREAMING::IS_MODEL_IN_CDIMAGE(h) || !STREAMING::IS_MODEL_A_VEHICLE(h)) return;
    STREAMING::REQUEST_MODEL(h);
    int tries = 0;
    while (!STREAMING::HAS_MODEL_LOADED(h) && tries < 60) {
        WAIT(5);
        tries++;
    }
    if (!STREAMING::HAS_MODEL_LOADED(h)) return;

    gPreviewHeading = baseHeading;
    gPreviewVeh = VEHICLE::CREATE_VEHICLE(h, pos.x, pos.y, pos.z, gPreviewHeading, FALSE, FALSE);
    if (gPreviewVeh != 0) {
        VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(gPreviewVeh);
        VEHICLE::SET_VEHICLE_COLOURS(gPreviewVeh, col1, col2);
        ENTITY::FREEZE_ENTITY_POSITION(gPreviewVeh, TRUE);
        ENTITY::SET_ENTITY_INVINCIBLE(gPreviewVeh, TRUE);
        VEHICLE::SET_VEHICLE_DOORS_LOCKED(gPreviewVeh, 2);
        gPreviewModel = modelName;
    }
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(h);
}

static bool SpawnSinglePlayerCar(const OwnedCar& car, const Vec3& pos, float heading) {
    Hash h = GAMEPLAY::GET_HASH_KEY((char*)car.model.c_str());
    if (!STREAMING::IS_MODEL_IN_CDIMAGE(h) || !STREAMING::IS_MODEL_A_VEHICLE(h)) return false;

    if (gActiveVeh != 0 && ENTITY::DOES_ENTITY_EXIST(gActiveVeh)) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(gActiveVeh, TRUE, TRUE);
        VEHICLE::DELETE_VEHICLE(&gActiveVeh);
        gActiveVeh = 0;
    }

    STREAMING::REQUEST_MODEL(h);
    int tries = 0;
    while (!STREAMING::HAS_MODEL_LOADED(h) && tries < 80) {
        WAIT(10);
        tries++;
    }
    if (!STREAMING::HAS_MODEL_LOADED(h)) return false;

    gActiveVeh = VEHICLE::CREATE_VEHICLE(h, pos.x, pos.y, pos.z, heading, TRUE, FALSE);
    if (gActiveVeh != 0) {
        VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(gActiveVeh);
        VEHICLE::SET_VEHICLE_COLOURS(gActiveVeh, car.primaryColor, car.secondaryColor);
        VEHICLE::SET_VEHICLE_ENGINE_ON(gActiveVeh, TRUE, TRUE, FALSE);
        PED::SET_PED_INTO_VEHICLE(PLAYER::PLAYER_PED_ID(), gActiveVeh, -1);
    }
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(h);
    return gActiveVeh != 0;
}
#pragma once
#include "kurdrp_part1_types.h"
#include "kurdrp_part5_preview_stats.h"

static void DrawTxt(const char* text, float x, float y, float scale, int r, int g, int b, int a, bool center = false) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_CENTRE(center ? TRUE : FALSE);
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY((char*)"STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text);
    UI::_DRAW_TEXT(x, y);
}

static void DrawCircleMarker(const Vec3& p, float radius, int r, int g, int b, int a) {
    GRAPHICS::DRAW_MARKER(
        1, p.x, p.y, p.z - 0.98f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        radius * 2.0f, radius * 2.0f, 0.65f,
        r, g, b, a,
        FALSE, FALSE, 2, FALSE, NULL, NULL, FALSE
    );
}

static void AddMapBlip(const Vec3& p, int sprite, int color, const char* name) {
    Blip b = UI::ADD_BLIP_FOR_COORD(p.x, p.y, p.z);
    UI::SET_BLIP_SPRITE(b, sprite);
    UI::SET_BLIP_COLOUR(b, color);
    UI::SET_BLIP_SCALE(b, 0.8f);
    UI::SET_BLIP_AS_SHORT_RANGE(b, TRUE);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME((char*)"STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)name);
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(b);
}

static void DrawStatBar(const char* label, float ratio, float x, float y, float w) {
    DrawTxt(label, x - w * 0.46f, y - 0.011f, 0.25f, 225, 235, 245, 255, false);
    float barX = x + 0.03f;
    float barW = w * 0.50f;
    float barH = 0.010f;
    GRAPHICS::DRAW_RECT(barX, y, barW, barH, 45, 50, 60, 210);
    float fillW = barW * Clamp01(ratio);
    GRAPHICS::DRAW_RECT(barX - (barW - fillW) * 0.5f, y, fillW, barH, 60, 215, 125, 245);
}

static void DrawStatsCard(const std::string& title, const std::string& model, int price, int seats) {
    CarStats st = ReadModelStats(model);
    const float x = 0.82f;
    const float y = 0.26f;
    const float w = 0.26f;
    GRAPHICS::DRAW_RECT(x, y, w, 0.23f, 12, 16, 22, 225);
    GRAPHICS::DRAW_RECT(x, y - 0.095f, w, 0.040f, 20, 95, 185, 240);
    DrawTxt(title.c_str(), x, y - 0.107f, 0.30f, 255, 255, 255, 255, true);

    char info[96];
    std::snprintf(info, sizeof(info), "Nrx: $%d  |  Kursi: %d", price, seats > 0 ? seats : st.seats);
    DrawTxt(info, x, y - 0.062f, 0.27f, 250, 220, 90, 255, true);

    DrawStatBar("XERAYI",   st.topSpeed, x, y - 0.015f, w);
    DrawStatBar("HEZ/ACC",  st.accel,    x, y + 0.018f, w);
    DrawStatBar("BREK",     st.braking,  x, y + 0.051f, w);
    DrawStatBar("KESHAN",   st.traction, x, y + 0.084f, w);
}

static void DrawListMenu(const char* title, const std::vector<std::string>& rows, int selected, const char* footer) {
    GRAPHICS::REQUEST_STREAMED_TEXTURE_DICT((char*)"commonmenu", FALSE);
    const float x = 0.16f;
    const float w = 0.27f;
    const float headerY = 0.11f;
    const float headerH = 0.052f;

    GRAPHICS::DRAW_RECT(x, headerY, w, headerH, 16, 78, 168, 240);
    DrawTxt(title, x, headerY - 0.015f, 0.36f, 255, 255, 255, 255, true);

    const float rowH = 0.034f;
    int total = (int)rows.size();
    int maxVis = 11;
    int start = (selected >= maxVis) ? (selected - maxVis + 1) : 0;
    int end = (std::min)(total, start + maxVis);

    float y = headerY + headerH * 0.5f + rowH * 0.5f;
    for (int i = start; i < end; ++i) {
        bool sel = (i == selected);
        GRAPHICS::DRAW_RECT(x, y, w, rowH, sel ? 242 : 12, sel ? 242 : 14, sel ? 242 : 18, sel ? 240 : 205);
        DrawTxt(rows[i].c_str(), x - w * 0.45f, y - 0.012f, 0.27f,
                sel ? 15 : 240, sel ? 15 : 240, sel ? 15 : 240, 255, false);
        y += rowH;
    }
    GRAPHICS::DRAW_RECT(x, y, w, 0.030f, 0, 0, 0, 225);
    DrawTxt(footer, x, y - 0.011f, 0.23f, 200, 225, 255, 255, true);
}
#pragma once
#include "kurdrp_part1_types.h"
#include "kurdrp_part2_catalog.h"
#include "kurdrp_part3_locations.h"
#include "kurdrp_part4_storage.h"
#include "kurdrp_part5_preview_stats.h"
#include "kurdrp_part6_ui.h"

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

static float Dist3(const Vec3& a, const Vector3& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

static bool KeyUp()     { return (GetAsyncKeyState(VK_UP) & 1)     || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 172); }
static bool KeyDown()   { return (GetAsyncKeyState(VK_DOWN) & 1)   || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 173); }
static bool KeyLeft()   { return (GetAsyncKeyState(VK_LEFT) & 1)   || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 174); }
static bool KeyRight()  { return (GetAsyncKeyState(VK_RIGHT) & 1)  || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 175); }
static bool KeyAccept() { return (GetAsyncKeyState(VK_RETURN) & 1) || (GetAsyncKeyState('E') & 1) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 201); }
static bool KeyBack()   { return (GetAsyncKeyState(VK_BACK) & 1)   || (GetAsyncKeyState(VK_ESCAPE) & 1) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 202); }

static std::vector<int> FilteredCatalogIndices() {
    std::vector<int> out;
    std::string cat = kCategories[gCatIdx];
    for (int i = 0; i < kCatalogCount; ++i) {
        if (cat == "HAMW" || cat == kCatalog[i].category) {
            out.push_back(i);
        }
    }
    return out;
}

static void TickRoleplaySystem() {
    ULONGLONG now = GetTickCount64();
    if (now - gLastSync >= 2000) {
        gLastSync = now;
        LoadBazarDB(gOnlineBazar);
        int payout = ClaimSellerPayouts();
        if (payout > 0) {
            PushBanner("Sayarakat la bazar froshra! +$" + std::to_string(payout));
        }
    }

    Vector3 p = ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), TRUE);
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
            if (KeyAccept() && now - gLastKey > 220) {
                gLastKey = now;
                gMode = MENU_SHOWROOM;
                gRowIdx = 0;
            }
        } else if (Dist3(kBazarMarker, p) <= 2.7f) {
            DrawTxt("[E / A] Bazari Online (Krin & Froshtn)", 0.5f, 0.86f, 0.35f, 255, 255, 255, 255, true);
            if (KeyAccept() && now - gLastKey > 220) {
                gLastKey = now;
                LoadBazarDB(gOnlineBazar);
                gMode = MENU_BAZAR_BUY;
                gRowIdx = 0;
            }
        } else if (nearPark >= 0) {
            DrawTxt("[E / A] Parkingi Sayara (Spawn)", 0.5f, 0.86f, 0.35f, 255, 255, 255, 255, true);
            if (KeyAccept() && now - gLastKey > 220) {
                gLastKey = now;
                LoadGarageDB(gMyCars);
                gParkingIdx = nearPark;
                gMode = MENU_PARKING;
                gRowIdx = 0;
            }
        }
    } else if (KeyBack() && now - gLastKey > 200) {
        gLastKey = now;
        ClearPreviewVehicle();
        gMode = (gMode == MENU_BAZAR_SELL) ? MENU_BAZAR_BUY : MENU_NONE;
        gRowIdx = 0;
    } else if (gMode == MENU_SHOWROOM) {
        std::vector<int> list = FilteredCatalogIndices();
        int n = (int)list.size();
        if (gRowIdx >= n) gRowIdx = 0;
        if (KeyLeft() && now - gLastKey > 140)  { gLastKey = now; gCatIdx = (gCatIdx - 1 + kCategoryCount) % kCategoryCount; gRowIdx = 0; }
        if (KeyRight() && now - gLastKey > 140) { gLastKey = now; gCatIdx = (gCatIdx + 1) % kCategoryCount; gRowIdx = 0; }
        list = FilteredCatalogIndices();
        n = (int)list.size();
        if (KeyUp() && now - gLastKey > 120)    { gLastKey = now; gRowIdx = (gRowIdx - 1 + n) % n; }
        if (KeyDown() && now - gLastKey > 120)  { gLastKey = now; gRowIdx = (gRowIdx + 1) % n; }

        const CarCatalogItem& item = kCatalog[list[gRowIdx]];
        ShowPreviewVehicle(item.model, kShowroomPreview, kShowroomHeading, 111, 0);
        DrawStatsCard(item.label, item.model, item.price, 0);

        std::vector<std::string> rows;
        for (int idx : list) {
            char buf[96];
            std::snprintf(buf, sizeof(buf), "%s  -  $%d", kCatalog[idx].label, kCatalog[idx].price);
            rows.push_back(buf);
        }
        char hdr[64], ftr[96];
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
        if (!gMyCars.empty()) {
            const OwnedCar& c = gMyCars[gRowIdx];
            DrawStatsCard(c.label, c.model, c.price, 0);
        }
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
            DrawStatsCard(b.label, b.model, b.price, 0);
        } else {
            ClearPreviewVehicle();
        }
        char ftr[96];
        std::snprintf(ftr, sizeof(ftr), "CASH: $%d | E/A: Halbzhardn | Back: Daxstn", GetCash());
        DrawListMenu("BAZARI ONLINE", rows, gRowIdx, ftr);

        if (KeyAccept() && now - gLastKey > 220) {
            gLastKey = now;
            if (gRowIdx == 0) {
                LoadGarageDB(gMyCars);
                if (!gMyCars.empty()) {
                    gMode = MENU_BAZAR_SELL;
                    gRowIdx = 0;
                } else {
                    PushBanner("Sayarat niya bo froshtn!");
                }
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
char buf[96];
std::snprintf(buf, sizeof(buf), "%s -> $%d", c.label.c_str(), sellPrice);
rows.push_back(buf);
}
DrawStatsCard(gMyCars[gRowIdx].label, gMyCars[gRowIdx].model, sellPrice, 0);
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
#include "kurdrp_part7_logic.h"

static void CleanupAllSpawned() {
    ClearPreviewVehicle();
    if (gActiveVeh != 0 && ENTITY::DOES_ENTITY_EXIST(gActiveVeh)) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(gActiveVeh, TRUE, TRUE);
        VEHICLE::DELETE_VEHICLE(&gActiveVeh);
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
            CleanupAllSpawned();
            scriptUnregister(hInstance);
            break;
    }
    return TRUE;
}
