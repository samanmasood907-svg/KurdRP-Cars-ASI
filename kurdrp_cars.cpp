#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "inc/main.h"
#include "inc/natives.h"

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

struct PayoutEntry {
    std::string listingId;
    std::string sellerId;
    int amount;
};

struct ActiveSpawn {
    Vehicle handle = 0;
    int catalogIndex = -1;
    Hash modelHash = 0;
};

static const char* kAccountFile = "kurdrp_account.txt";
static const char* kOwnedFile   = "kurdrp_owned_v2.txt";
static const char* kMarketFile  = "kurdrp_market.txt";
static const char* kPayoutsFile = "kurdrp_payouts.txt";
static const char* kSyncCfgFile = "kurdrp_sync.cfg";

static std::string g_accountId;
static std::string g_syncDir;
static std::vector<OwnedCar> g_owned;
static std::vector<ActiveSpawn> g_spawned;
static ULONGLONG g_lastPayoutCheckMs = 0;
static void Notify(const char* text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text);
    UI::_DRAW_NOTIFICATION(false, false);
}

static std::string SyncPath(const char* fileName) {
    if (g_syncDir.empty()) return std::string(fileName);
    char last = g_syncDir.back();
    if (last == '\\' || last == '/') return g_syncDir + fileName;
    return g_syncDir + "\\" + fileName;
}

static void LoadSyncDirConfig() {
    std::ifstream cfg(kSyncCfgFile);
    std::string line;
    if (cfg && std::getline(cfg, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }
        g_syncDir = line;
    }
}

static Hash ModelHashOf(int catalogIndex) {
    if (catalogIndex < 0 || catalogIndex >= kCatalogCount) return 0;
    return GAMEPLAY::GET_HASH_KEY((char*)kCatalog[catalogIndex].modelName);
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
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"MPPLY_LAST_MP_CHAR"), &mpChar, -1);
    if (mpChar < 0 || mpChar > 1) mpChar = 0;
    char statName[32];
    std::snprintf(statName, sizeof(statName), "MP%d_WALLET_BALANCE", mpChar);
    return GAMEPLAY::GET_HASH_KEY(statName);
}

static int GetPlayerCash() {
    int cash = 0;
    STATS::STAT_GET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP0_TOTAL_CASH"), &cash, -1);
    return cash;
}

static void SetPlayerCash(int newCash) {
    if (newCash < 0) newCash = 0;
    STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY((char*)"SP0_TOTAL_CASH"), newCash, true);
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
    if (in && std::getline(in, g_accountId) && !g_accountId.empty()) {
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
                  g_accountId.c_str(),
                  catalogIndex,
                  (unsigned long)GetTickCount64(),
                  seq);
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

static void SaveMarket(const std::vector<MarketEntry>& items) {
    std::string path = SyncPath(kMarketFile);
    std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        for (const auto& m : items) {
            out << m.listingId << "|" << m.catalogIndex << "|" << m.price << "|" << m.sellerId << "\n";
        }
    }
    MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

static std::vector<MarketEntry> LoadMarket() {
    std::vector<MarketEntry> items;
    std::ifstream in(SyncPath(kMarketFile));
    std::string line;
    while (std::getline(in, line)) {
        size_t p1 = line.find('|');
        if (p1 == std::string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == std::string::npos) continue;
        size_t p3 = line.find('|', p2 + 1);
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
    return items;
}

static void SavePayouts(const std::vector<PayoutEntry>& payouts) {
    std::string path = SyncPath(kPayoutsFile);
    std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        for (const auto& p : payouts) {
            out << p.listingId << "|" << p.sellerId << "|" << p.amount << "\n";
        }
    }
    MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

static std::vector<PayoutEntry> LoadPayouts() {
    std::vector<PayoutEntry> payouts;
    std::ifstream in(SyncPath(kPayoutsFile));
    std::string line;
    while (std::getline(in, line)) {
        size_t p1 = line.find('|');
        if (p1 == std::string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == std::string::npos) continue;

        PayoutEntry p;
        p.listingId = line.substr(0, p1);
        p.sellerId = line.substr(p1 + 1, p2 - p1 - 1);
        p.amount = std::atoi(line.substr(p2 + 1).c_str());
        if (!p.listingId.empty() && !p.sellerId.empty() && p.amount > 0) {
            payouts.push_back(p);
        }
    }
    return payouts;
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
bool BuyFromGarageCatalog(int catalogIndex) {
    LoadOwned();
    if (catalogIndex < 0 || catalogIndex >= kCatalogCount) return false;

    int price = kCatalog[catalogIndex].basePrice;
    if (GetPlayerCash() < price) {
        Notify("~r~[GARAGE] ~w~Paray girfant tawaw niya!");
        return false;
    }

    AddPlayerCash(-price);
    g_owned.push_back({catalogIndex, price});
    SaveOwned();
    Notify("~g~[GARAGE] ~w~Sayarakat kri w la account-akat xazn bu!");
    return true;
}

bool SpawnFromParking(int ownedSlot) {
    LoadOwned();
    if (ownedSlot < 0 || ownedSlot >= (int)g_owned.size()) return false;

    int catIdx = g_owned[ownedSlot].catalogIndex;
    if (CountSpawnedOfModel(catIdx) >= CountOwnedOfModel(catIdx)) {
        return false;
    }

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

bool ListCarForSale(int ownedSlot, int askPrice) {
    LoadOwned();
    if (ownedSlot < 0 || ownedSlot >= (int)g_owned.size()) return false;

    int catIdx = g_owned[ownedSlot].catalogIndex;
    int minP = MinPriceFor(catIdx);
    int maxP = MaxPriceFor(catIdx);
    if (askPrice < minP) askPrice = minP;
    if (askPrice > maxP) askPrice = maxP;

    std::vector<MarketEntry> market = LoadMarket();
    MarketEntry item;
    item.listingId = MakeUniqueListingId(catIdx);
    item.catalogIndex = catIdx;
    item.price = askPrice;
    item.sellerId = g_accountId;
    market.push_back(item);
    SaveMarket(market);

    g_owned.erase(g_owned.begin() + ownedSlot);
    SaveOwned();

    RemoveListedVehicleFromWorld(catIdx);
    Notify("~g~[ONLINE BAZAR] ~w~Sayarakat danra bo froshtn, la account-akat labra!");
    return true;
}

bool SelectMarketListing(const std::string& listingId) {
    LoadOwned();
    std::vector<MarketEntry> market = LoadMarket();

    int found = -1;
    for (int i = 0; i < (int)market.size(); ++i) {
        if (market[i].listingId == listingId) {
            found = i;
            break;
        }
    }
    if (found < 0) return false;

    MarketEntry entry = market[found];

    if (entry.sellerId == g_accountId) {
        market.erase(market.begin() + found);
        SaveMarket(market);

        g_owned.push_back({entry.catalogIndex, entry.price});
        SaveOwned();

        Notify("~g~[ONLINE BAZAR] ~w~Pashgaz buitawa, sayarakay to garayawa account-akat!");
        return true;
    }

    if (GetPlayerCash() < entry.price) {
        Notify("~r~[ONLINE BAZAR] ~w~Paray girfant tawaw niya!");
        return false;
    }

    AddPlayerCash(-entry.price);

    market.erase(market.begin() + found);
    SaveMarket(market);

    g_owned.push_back({entry.catalogIndex, entry.price});
    SaveOwned();

    std::vector<PayoutEntry> payouts = LoadPayouts();
    payouts.push_back({entry.listingId, entry.sellerId, entry.price});
    SavePayouts(payouts);

    Notify("~g~[ONLINE BAZAR] ~w~Sayarakat kri, la account-akat xazn bu!");
    return true;
}
void ProcessPendingPayouts() {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastPayoutCheckMs < 1000) return;
    g_lastPayoutCheckMs = now;

    std::vector<PayoutEntry> payouts = LoadPayouts();
    if (payouts.empty()) return;

    std::vector<PayoutEntry> remaining;
    bool changed = false;

    for (const auto& p : payouts) {
        if (p.sellerId == g_accountId) {
            AddPlayerCash(p.amount);
            char msg[128];
            std::snprintf(msg, sizeof(msg), "~g~[ONLINE BAZAR] ~w~+$%d hatwa sar cash-akat!", p.amount);
            Notify(msg);
            changed = true;
        } else {
            remaining.push_back(p);
        }
    }

    if (changed) {
        SavePayouts(remaining);
    }
}

void ScriptMain() {
    LoadSyncDirConfig();
    EnsureAccountId();
    LoadOwned();

    while (true) {
        ProcessPendingPayouts();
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
