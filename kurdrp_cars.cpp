#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <cstring>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct VehicleCatalogEntry {
    const char* model;
    const char* label;
    int min_price;
    int max_price;
    const char* txd;
};

struct OwnedCarEntry {
    std::string uid;
    std::string model;
    std::string label;
    bool in_market = false;
};

enum class ListingState : int { Open = 0, Sold = 1, Removed = 2 };
enum class PayoutState : int { Pending = 0, Paid = 1 };

struct MarketListing {
    std::string listing_id;
    std::string seller_acc;
    std::string model;
    std::string label;
    int price = 0;
    ListingState state = ListingState::Open;
    std::string buyer_acc;
    uint64_t updated_at = 0;
};

struct PendingPayout {
    std::string payout_id;
    std::string listing_id;
    std::string seller_acc;
    int amount = 0;
    PayoutState state = PayoutState::Pending;
    uint64_t updated_at = 0;
};

struct OneStateData {
    uint64_t version = 0;
    std::vector<MarketListing> listings;
    std::vector<PendingPayout> payouts;
};
static const VehicleCatalogEntry kCatalog[] = {
    {"blista", "Blista (Compact)", 15000, 45000, "sssa_default"},
    {"brioso", "Brioso R/A (Compact)", 20000, 65000, "sssa_default"},
    {"issi2", "Issi (Compact)", 18000, 55000, "sssa_default"},
    {"panto", "Panto (Compact)", 12000, 40000, "sssa_default"},
    {"asea", "Asea (Sedan)", 12000, 38000, "sssa_default"},
    {"asterope", "Asterope (Sedan)", 16000, 48000, "sssa_default"},
    {"fugitive", "Fugitive (Sedan)", 24000, 72000, "sssa_default"},
    {"kuruma", "Kuruma (Sedan)", 95000, 260000, "sssa_default"},
    {"schafter2", "Schafter (Sedan)", 65000, 185000, "sssa_default"},
    {"tailgater", "Tailgater (Sedan)", 55000, 160000, "sssa_default"},
    {"exemplar", "Exemplar (Coupe)", 140000, 340000, "lgm_default"},
    {"felon", "Felon (Coupe)", 90000, 230000, "sssa_default"},
    {"sentinel", "Sentinel (Coupe)", 60000, 175000, "sssa_default"},
    {"zion", "Zion (Coupe)", 65000, 180000, "sssa_default"},
    {"buccaneer", "Buccaneer (Muscle)", 29000, 90000, "sssa_default"},
    {"dominator", "Dominator (Muscle)", 35000, 110000, "sssa_default"},
    {"dukes", "Dukes (Muscle)", 62000, 170000, "sssa_default"},
    {"gauntlet", "Gauntlet (Muscle)", 32000, 98000, "sssa_default"},
    {"sabregt", "Sabre Turbo (Muscle)", 25000, 85000, "sssa_default"},
    {"baller", "Baller (SUV)", 90000, 240000, "sssa_default"},
    {"cavalcade", "Cavalcade (SUV)", 60000, 165000, "sssa_default"},
    {"dubsta", "Dubsta (SUV)", 75000, 210000, "sssa_default"},
    {"granger", "Granger (SUV)", 35000, 110000, "sssa_default"},
    {"huntley", "Huntley S (SUV)", 135000, 320000, "lgm_default"},
    {"bfinjection", "BF Injection (Offroad)", 16000, 55000, "sssa_default"},
    {"bifta", "Bifta (Offroad)", 50000, 150000, "sssa_default"},
    {"kamacho", "Kamacho (Offroad)", 240000, 520000, "sssa_default"},
    {"sandking", "Sandking XL (Offroad)", 45000, 135000, "sssa_default"},
    {"banshee", "Banshee (Sports)", 105000, 280000, "lgm_default"},
    {"carbonizzare", "Carbonizzare (Sports)", 195000, 460000, "lgm_default"},
    {"comet2", "Comet (Sports)", 100000, 260000, "lgm_default"},
    {"coquette", "Coquette (Sports)", 138000, 340000, "lgm_default"},
    {"elegy2", "Elegy RH8 (Sports)", 95000, 250000, "lgm_default"},
    {"feltzer2", "Feltzer (Sports)", 145000, 350000, "lgm_default"},
    {"jester", "Jester (Sports)", 240000, 540000, "lgm_default"},
    {"massacro", "Massacro (Sports)", 275000, 620000, "lgm_default"},
    {"ninef", "9F (Sports)", 120000, 310000, "lgm_default"},
    {"sultan", "Sultan (Sports)", 35000, 120000, "sssa_default"},
    {"adder", "Adder (Super)", 750000, 1500000, "lgm_default"},
    {"bullet", "Bullet (Super)", 155000, 390000, "lgm_default"},
    {"cheetah", "Cheetah (Super)", 520000, 1100000, "lgm_default"},
    {"entityxf", "Entity XF (Super)", 640000, 1300000, "lgm_default"},
    {"infernus", "Infernus (Super)", 360000, 780000, "lgm_default"},
    {"osiris", "Osiris (Super)", 1200000, 2400000, "lgm_default"},
    {"t20", "T20 (Super)", 1400000, 2700000, "lgm_default"},
    {"turismor", "Turismo R (Super)", 420000, 900000, "lgm_default"},
    {"vacca", "Vacca (Super)", 240000, 560000, "lgm_default"},
    {"zentorno", "Zentorno (Super)", 580000, 1200000, "lgm_default"},
    {"akuma", "Akuma (Bike)", 9000, 35000, "sssa_default"},
    {"bati", "Bati 801 (Bike)", 15000, 52000, "sssa_default"},
    {"hakuchou", "Hakuchou (Bike)", 82000, 210000, "sssa_default"},
    {"sanchez", "Sanchez (Bike)", 8000, 30000, "sssa_default"},
    {"bison", "Bison (Pickup)", 30000, 95000, "sssa_default"},
    {"rumpo", "Rumpo (Van)", 13000, 45000, "sssa_default"},
    {"speedo", "Speedo (Van)", 14000, 48000, "sssa_default"}
};
static constexpr size_t kCatalogCount = sizeof(kCatalog) / sizeof(kCatalog[0]);
static std::mutex g_lock;
static std::string g_account_id;
static std::vector<OwnedCarEntry> g_owned;
static OneStateData g_one_state;
static uint64_t g_active_parked_veh = 0;
static uint64_t g_seq = 1;

// ڕێڕەوی هەمان فایلەکانی فایلی .asiـیە ئەسڵییەکەت بێ هیچ کۆنفیگێکی زیادە
static const char* kAccountFile = "kurdrp_account.txt";
static const char* kOwnedFile = "kurdrp_owned_v2.txt";
static const char* kMarketFile = "kurdrp_market.txt";
static const char* kPayoutsFile = "kurdrp_payouts.txt";

// بەستنەوە بە فەنکشنە ڕەسەنەکانی ScriptHookV و ستاتەکانی ناو .asi
extern int NativeGetCash();                 // MPPLY_LAST_MP_CHAR -> MP%d_WALLET_BALANCE / SP0_TOTAL_CASH
extern bool NativeTrySpendCash(int amount);
extern void NativeAddCash(int amount);
extern void NativeNotify(const char* text);
extern void NativeDeleteVehicle(uint64_t veh);
extern uint64_t NativeSpawnVehicleSingle(const char* model);
extern bool IsRoomHost();
extern void SendRoomPacketToHost(const std::string& pkt);
extern void BroadcastRoomPacket(const std::string& pkt);
extern void SendRoomPacketToPeer(const std::string& peer, const std::string& pkt);
static void EnsurePersistentAccount() {
    if (fs::exists(kAccountFile)) {
        std::ifstream in(kAccountFile);
        std::getline(in, g_account_id);
        if (!g_account_id.empty()) return;
    }
    char buf[64];
    std::snprintf(buf, sizeof(buf), "ACC_%lu_%lu",
                  static_cast<unsigned long>(GetTickCount64() & 0xFFFFFFFFUL),
                  static_cast<unsigned long>(GetCurrentProcessId()));
    g_account_id = buf;
    std::ofstream out(kAccountFile, std::ios::trunc);
    out << g_account_id << "\n";
}

static void SaveOwnedCars() {
    std::string tmp = std::string(kOwnedFile) + ".tmp";
    std::ofstream out(tmp, std::ios::trunc);
    for (const auto& c : g_owned) {
        out << c.uid << "|" << c.model << "|" << c.label << "|" << (c.in_market ? 1 : 0) << "\n";
    }
    out.flush();
    out.close();
    fs::rename(tmp, kOwnedFile);
}

static void LoadOwnedCars() {
    g_owned.clear();
    if (!fs::exists(kOwnedFile)) return;
    std::ifstream in(kOwnedFile);
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        OwnedCarEntry c;
        std::string flag;
        if (!std::getline(ss, c.uid, '|')) continue;
        if (!std::getline(ss, c.model, '|')) continue;
        if (!std::getline(ss, c.label, '|')) continue;
        if (!std::getline(ss, flag, '|')) flag = "0";
        c.in_market = (flag == "1");
        g_owned.push_back(std::move(c));
    }
}
static std::string SerializeOneState(const OneStateData& s) {
    std::ostringstream os;
    os << "VER|" << s.version << "\n";
    for (const auto& l : s.listings) {
        os << "L|" << l.listing_id << "|" << l.seller_acc << "|" << l.model << "|"
           << l.label << "|" << l.price << "|" << static_cast<int>(l.state) << "|"
           << l.buyer_acc << "|" << l.updated_at << "\n";
    }
    for (const auto& p : s.payouts) {
        os << "P|" << p.payout_id << "|" << p.listing_id << "|" << p.seller_acc << "|"
           << p.amount << "|" << static_cast<int>(p.state) << "|" << p.updated_at << "\n";
    }
    return os.str();
}

static bool DeserializeOneState(const std::string& raw, OneStateData& out) {
    OneStateData parsed;
    bool ok = false;
    std::istringstream is(raw);
    std::string line;
    while (std::getline(is, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string tag;
        if (!std::getline(ss, tag, '|')) continue;
        if (tag == "VER") {
            std::string v;
            if (std::getline(ss, v, '|')) {
                parsed.version = std::stoull(v);
                ok = true;
            }
        } else if (tag == "L") {
            MarketListing l;
            std::string price_s, st_s, ts_s;
            if (!std::getline(ss, l.listing_id, '|')) continue;
            if (!std::getline(ss, l.seller_acc, '|')) continue;
            if (!std::getline(ss, l.model, '|')) continue;
            if (!std::getline(ss, l.label, '|')) continue;
            if (!std::getline(ss, price_s, '|')) continue;
            if (!std::getline(ss, st_s, '|')) continue;
            if (!std::getline(ss, l.buyer_acc, '|')) continue;
            if (!std::getline(ss, ts_s, '|')) continue;
            l.price = std::stoi(price_s);
            l.state = static_cast<ListingState>(std::stoi(st_s));
            l.updated_at = std::stoull(ts_s);
            parsed.listings.push_back(std::move(l));
        } else if (tag == "P") {
            PendingPayout p;
            std::string amt_s, st_s, ts_s;
            if (!std::getline(ss, p.payout_id, '|')) continue;
            if (!std::getline(ss, p.listing_id, '|')) continue;
            if (!std::getline(ss, p.seller_acc, '|')) continue;
            if (!std::getline(ss, amt_s, '|')) continue;
            if (!std::getline(ss, st_s, '|')) continue;
            if (!std::getline(ss, ts_s, '|')) continue;
            p.amount = std::stoi(amt_s);
            p.state = static_cast<PayoutState>(std::stoi(st_s));
            p.updated_at = std::stoull(ts_s);
            parsed.payouts.push_back(std::move(p));
        }
    }
    if (!ok) return false;
    out = std::move(parsed);
    return true;
}

static void SaveOneStateMirror() {
    std::string m_tmp = std::string(kMarketFile) + ".tmp";
    std::ofstream mout(m_tmp, std::ios::trunc);
    mout << SerializeOneState(g_one_state);
    mout.flush();
    mout.close();
    fs::rename(m_tmp, kMarketFile);

    std::string p_tmp = std::string(kPayoutsFile) + ".tmp";
    std::ofstream pout(p_tmp, std::ios::trunc);
    for (const auto& p : g_one_state.payouts) {
        pout << p.payout_id << "|" << p.seller_acc << "|" << p.amount << "|"
             << static_cast<int>(p.state) << "\n";
    }
    pout.flush();
    pout.close();
    fs::rename(p_tmp, kPayoutsFile);
}

static void PublishOneState() {
    g_one_state.version += 1;
    SaveOneStateMirror();
    if (IsRoomHost()) {
        BroadcastRoomPacket("ONESTATE\n" + SerializeOneState(g_one_state));
    }
}
bool GarageBuyVehicle(size_t catalog_idx) {
    if (catalog_idx >= kCatalogCount) return false;
    const auto& entry = kCatalog[catalog_idx];
    std::lock_guard<std::mutex> lk(g_lock);
    if (!NativeTrySpendCash(entry.min_price)) {
        NativeNotify("~r~[GARAGE] ~w~Paray girfant tawaw niya!");
        return false;
    }
    OwnedCarEntry owned;
    owned.uid = "CAR_" + g_account_id + "_" + std::to_string(GetTickCount64()) + "_" + std::to_string(g_seq++);
    owned.model = entry.model;
    owned.label = entry.label;
    owned.in_market = false;
    g_owned.push_back(std::move(owned));
    SaveOwnedCars();
    NativeNotify("~g~[GARAGE] ~w~Sayarakat kri w la account-akat xazn bu!");
    return true;
}

bool ParkingSpawnSingle(size_t owned_idx) {
    std::lock_guard<std::mutex> lk(g_lock);
    if (owned_idx >= g_owned.size()) {
        NativeNotify("Hich sayarayaki amada niya.");
        return false;
    }
    const auto& c = g_owned[owned_idx];
    if (c.in_market) return false;

    if (g_active_parked_veh != 0) {
        NativeDeleteVehicle(g_active_parked_veh);
        g_active_parked_veh = 0;
    }
    g_active_parked_veh = NativeSpawnVehicleSingle(c.model.c_str());
    if (g_active_parked_veh == 0) {
        NativeNotify("~r~[CAR] ~w~Model load nabu, dubara bka!");
        return false;
    }
    NativeNotify("~b~[PARKING] ~w~Sayarakat yakjar spawn kra!");
    return true;
}
static void HostApplyList(const MarketListing& req) {
    for (const auto& x : g_one_state.listings) {
        if (x.listing_id == req.listing_id) return;
    }
    MarketListing l = req;
    l.state = ListingState::Open;
    l.updated_at = GetTickCount64();
    g_one_state.listings.push_back(std::move(l));
    PublishOneState();
}

bool BazarListOwnedCar(size_t owned_idx, int ask_price, int min_p, int max_p) {
    std::lock_guard<std::mutex> lk(g_lock);
    if (owned_idx >= g_owned.size()) return false;
    if (ask_price < min_p || ask_price > max_p) return false;

    OwnedCarEntry car = g_owned[owned_idx];
    g_owned.erase(g_owned.begin() + static_cast<ptrdiff_t>(owned_idx));
    SaveOwnedCars();

    MarketListing item;
    item.listing_id = "LST_" + g_account_id + "_" + std::to_string(GetTickCount64()) + "_" + std::to_string(g_seq++);
    item.seller_acc = g_account_id;
    item.model = car.model;
    item.label = car.label;
    item.price = ask_price;
    item.state = ListingState::Open;
    item.updated_at = GetTickCount64();

    if (IsRoomHost()) {
        HostApplyList(item);
    } else {
        std::ostringstream os;
        os << "LIST|" << item.listing_id << "|" << item.seller_acc << "|"
           << item.model << "|" << item.label << "|" << item.price;
        SendRoomPacketToHost(os.str());
    }
    NativeNotify("~g~[ONLINE BAZAR] ~w~Sayarakat danra bo froshtn, la account-akat labra!");
    return true;
}

void BazarBuyOrCancel(const std::string& listing_id) {
    std::lock_guard<std::mutex> lk(g_lock);
    auto it = std::find_if(g_one_state.listings.begin(), g_one_state.listings.end(),
                           [&](const MarketListing& x) { return x.listing_id == listing_id; });
    if (it == g_one_state.listings.end() || it->state != ListingState::Open) return;

    if (it->seller_acc == g_account_id) {
        if (IsRoomHost()) {
            it->state = ListingState::Removed;
            it->updated_at = GetTickCount64();
            PublishOneState();
        } else {
            SendRoomPacketToHost("CANCEL|" + listing_id + "|" + g_account_id);
        }
        g_owned.push_back({"RET_" + listing_id, it->model, it->label, false});
        SaveOwnedCars();
        NativeNotify("~g~[ONLINE BAZAR] ~w~Pashgaz buitawa, sayarakay to garayawa account-akat!");
        return;
    }

    if (NativeGetCash() < it->price) {
        NativeNotify("~r~[ONLINE BAZAR] ~w~Paray girfant tawaw niya!");
        return;
    }
    if (IsRoomHost()) {
        MarketListing sold = *it;
        it->state = ListingState::Sold;
        it->buyer_acc = g_account_id;
        it->updated_at = GetTickCount64();
        g_one_state.payouts.push_back(
            {"PAY_" + listing_id, listing_id, sold.seller_acc, sold.price, PayoutState::Pending, GetTickCount64()});
        PublishOneState();
        if (NativeTrySpendCash(sold.price)) {
            g_owned.push_back({"BUY_" + listing_id, sold.model, sold.label, false});
            SaveOwnedCars();
            NativeNotify("~g~[ONLINE BAZAR] ~w~Sayarakat kri, la account-akat xazn bu!");
        }
    } else {
        SendRoomPacketToHost("BUY|" + listing_id + "|" + g_account_id);
    }
}
static void ClaimSellerPayoutsLocked() {
    for (auto& p : g_one_state.payouts) {
        if (p.seller_acc != g_account_id || p.state != PayoutState::Pending) continue;
        if (IsRoomHost()) {
            p.state = PayoutState::Paid;
            p.updated_at = GetTickCount64();
            NativeAddCash(p.amount);
            char msg[128];
            std::snprintf(msg, sizeof(msg), "~g~[ONLINE BAZAR] ~w~+$%d hatwa sar cash-akat!", p.amount);
            NativeNotify(msg);
            PublishOneState();
        } else {
            SendRoomPacketToHost("CLAIM|" + p.payout_id + "|" + g_account_id);
        }
    }
}

void OnAsiStartup() {
    std::lock_guard<std::mutex> lk(g_lock);
    EnsurePersistentAccount();
    LoadOwnedCars();
    if (fs::exists(kMarketFile)) {
        std::ifstream in(kMarketFile);
        std::ostringstream ss;
        ss << in.rdbuf();
        OneStateData loaded;
        if (DeserializeOneState(ss.str(), loaded) && loaded.version > g_one_state.version) {
            g_one_state = std::move(loaded);
        }
    }
    if (IsRoomHost()) {
        ClaimSellerPayoutsLocked();
        BroadcastRoomPacket("ONESTATE\n" + SerializeOneState(g_one_state));
    } else {
        SendRoomPacketToHost("SYNC|" + std::to_string(g_one_state.version));
    }
}

void OnRoomPacketReceived(const std::string& from_peer, const std::string& pkt) {
    std::lock_guard<std::mutex> lk(g_lock);
    if (pkt.rfind("ONESTATE\n", 0) == 0) {
        OneStateData incoming;
        if (DeserializeOneState(pkt.substr(9), incoming) && incoming.version > g_one_state.version) {
            g_one_state = std::move(incoming);
            SaveOneStateMirror();
            ClaimSellerPayoutsLocked();
        }
        return;
    }

    std::stringstream ss(pkt);
    std::string cmd;
    if (!std::getline(ss, cmd, '|')) return;

    if (cmd == "SYNC" && IsRoomHost()) {
        SendRoomPacketToPeer(from_peer, "ONESTATE\n" + SerializeOneState(g_one_state));
    } else if (cmd == "LIST" && IsRoomHost()) {
        MarketListing l;
        std::string price_s;
        std::getline(ss, l.listing_id, '|');
        std::getline(ss, l.seller_acc, '|');
        std::getline(ss, l.model, '|');
        std::getline(ss, l.label, '|');
        std::getline(ss, price_s, '|');
        l.price = std::stoi(price_s);
        HostApplyList(l);
    } else if (cmd == "CANCEL" && IsRoomHost()) {
        std::string lid, acc;
        std::getline(ss, lid, '|');
        std::getline(ss, acc, '|');
        for (auto& l : g_one_state.listings) {
            if (l.listing_id == lid && l.seller_acc == acc && l.state == ListingState::Open) {
                l.state = ListingState::Removed;
                l.updated_at = GetTickCount64();
                PublishOneState();
                break;
            }
        }
    } else if (cmd == "BUY" && IsRoomHost()) {
        std::string lid, buyer;
        std::getline(ss, lid, '|');
        std::getline(ss, buyer, '|');
        for (auto& l : g_one_state.listings) {
            if (l.listing_id == lid && l.state == ListingState::Open && l.seller_acc != buyer) {
                l.state = ListingState::Sold;
                l.buyer_acc = buyer;
                l.updated_at = GetTickCount64();
                g_one_state.payouts.push_back(
                    {"PAY_" + lid, lid, l.seller_acc, l.price, PayoutState::Pending, GetTickCount64()});
                PublishOneState();
                SendRoomPacketToPeer(from_peer, "BUY_OK|" + lid + "|" + l.model + "|" + l.label + "|" + std::to_string(l.price));
                break;
            }
        }
    } else if (cmd == "BUY_OK") {
        std::string lid, model, label, price_s;
        std::getline(ss, lid, '|');
        std::getline(ss, model, '|');
        std::getline(ss, label, '|');
        std::getline(ss, price_s, '|');
        if (NativeTrySpendCash(std::stoi(price_s))) {
            g_owned.push_back({"BUY_" + lid, model, label, false});
            SaveOwnedCars();
            NativeNotify("~g~[ONLINE BAZAR] ~w~Sayarakat kri, la account-akat xazn bu!");
        }
    } else if (cmd == "CLAIM" && IsRoomHost()) {
        std::string pid, acc;
        std::getline(ss, pid, '|');
        std::getline(ss, acc, '|');
        for (auto& p : g_one_state.payouts) {
            if (p.payout_id == pid && p.seller_acc == acc && p.state == PayoutState::Pending) {
                p.state = PayoutState::Paid;
                p.updated_at = GetTickCount64();
                PublishOneState();
                SendRoomPacketToPeer(from_peer, "PAY_OK|" + std::to_string(p.amount));
                break;
            }
        }
    } else if (cmd == "PAY_OK") {
        std::string amt_s;
        std::getline(ss, amt_s, '|');
        int amt = std::stoi(amt_s);
        NativeAddCash(amt);
        char msg[128];
        std::snprintf(msg, sizeof(msg), "~g~[ONLINE BAZAR] ~w~+$%d hatwa sar cash-akat!", amt);
        NativeNotify(msg);
    }
}
extern "C" {
__declspec(dllimport) void scriptRegister(HMODULE module, void (*LP_SCRIPT_MAIN)());
__declspec(dllimport) void scriptUnregister(HMODULE module);
__declspec(dllimport) void scriptWait(DWORD time);
__declspec(dllimport) void nativeInit(uint64_t hash);
__declspec(dllimport) void nativePush64(uint64_t val);
__declspec(dllimport) uint64_t* nativeCall();
}

template <typename T>
static inline uint64_t ToArg64(T v) {
    uint64_t out = 0;
    static_assert(sizeof(T) <= sizeof(uint64_t), "arg too big");
    std::memcpy(&out, &v, sizeof(T));
    return out;
}

static uint32_t JoaatHash(const char* s) {
    uint32_t h = 0;
    while (*s) {
        char c = *s++;
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        h += static_cast<uint8_t>(c);
        h += (h << 10);
        h ^= (h >> 6);
    }
    h += (h << 3);
    h ^= (h >> 11);
    h += (h << 15);
    return h;
}

static bool StatGetIntHash(uint32_t stat_hash, int& out_val) {
    int tmp = 0;
    nativeInit(0x767FBC2AC802EF3DULL); // STAT_GET_INT
    nativePush64(ToArg64(stat_hash));
    nativePush64(ToArg64(&tmp));
    nativePush64(ToArg64(-1));
    uint64_t* r = nativeCall();
    if (r && (*r != 0)) {
        out_val = tmp;
        return true;
    }
    return false;
}

static void StatSetIntHash(uint32_t stat_hash, int val) {
    nativeInit(0xB3271D7AB655B441ULL); // STAT_SET_INT
    nativePush64(ToArg64(stat_hash));
    nativePush64(ToArg64(val));
    nativePush64(ToArg64(1));
    nativeCall();
}

static uint32_t ResolveActiveCashStatHash() {
    int slot = 0;
    if (StatGetIntHash(JoaatHash("MPPLY_LAST_MP_CHAR"), slot) && (slot == 0 || slot == 1)) {
        char name[32];
        std::snprintf(name, sizeof(name), "MP%d_WALLET_BALANCE", slot);
        int dummy = 0;
        uint32_t h = JoaatHash(name);
        if (StatGetIntHash(h, dummy)) return h;
    }
    return JoaatHash("SP0_TOTAL_CASH");
}

int NativeGetCash() {
    int val = 0;
    uint32_t h = ResolveActiveCashStatHash();
    if (StatGetIntHash(h, val)) return val;
    StatGetIntHash(JoaatHash("MP0_WALLET_BALANCE"), val);
    return val;
}

void NativeAddCash(int amount) {
    if (amount == 0) return;
    uint32_t h = ResolveActiveCashStatHash();
    int cur = NativeGetCash();
    int64_t next = static_cast<int64_t>(cur) + static_cast<int64_t>(amount);
    if (next < 0) next = 0;
    if (next > 2147483647LL) next = 2147483647LL;
    StatSetIntHash(h, static_cast<int>(next));
}

bool NativeTrySpendCash(int amount) {
    if (amount <= 0) return false;
    int cur = NativeGetCash();
    if (cur < amount) return false;
    NativeAddCash(-amount);
    return true;
}

void NativeNotify(const char* text) {
    nativeInit(0x202709F4C58A0424ULL); // BEGIN_TEXT_COMMAND_THEFEED_POST
    nativePush64(ToArg64("STRING"));
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL); // ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME
    nativePush64(ToArg64(text));
    nativeCall();

    nativeInit(0x2ED7843F8F801023ULL); // END_TEXT_COMMAND_THEFEED_POST_TICKER
    nativePush64(ToArg64(0));
    nativePush64(ToArg64(1));
    nativeCall();
}

void NativeDeleteVehicle(uint64_t veh) {
    if (veh == 0) return;
    int handle = static_cast<int>(veh);
    nativeInit(0xEA386986E786A54FULL); // DELETE_VEHICLE
    nativePush64(ToArg64(&handle));
    nativeCall();
}

uint64_t NativeSpawnVehicleSingle(const char* model) {
    uint32_t hash = JoaatHash(model);
    nativeInit(0x963D27A58DF860ACULL); // REQUEST_MODEL
    nativePush64(ToArg64(hash));
    nativeCall();

    int tries = 0;
    while (tries < 60) {
        nativeInit(0x98A4EB5D89A0C952ULL); // HAS_MODEL_LOADED
        nativePush64(ToArg64(hash));
        uint64_t* loaded = nativeCall();
        if (loaded && (*loaded != 0)) break;
        scriptWait(25);
        ++tries;
    }

    nativeInit(0x98A4EB5D89A0C952ULL);
    nativePush64(ToArg64(hash));
    uint64_t* ok = nativeCall();
    if (!ok || *ok == 0) return 0;

    nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
    uint64_t* ped_r = nativeCall();
    int ped = ped_r ? static_cast<int>(*ped_r) : 0;

    struct Vec3 { float x; uint64_t _p0; float y; uint64_t _p1; float z; uint64_t _p2; };
    nativeInit(0x1899F328B0E12848ULL); // GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS
    nativePush64(ToArg64(ped));
    nativePush64(ToArg64(0.0f));
    nativePush64(ToArg64(5.0f));
    nativePush64(ToArg64(0.5f));
    uint64_t* vr = nativeCall();
    Vec3 pos{};
    if (vr) std::memcpy(&pos, vr, sizeof(pos));

    nativeInit(0xE83D4F9BA2A38914ULL); // GET_ENTITY_HEADING
    nativePush64(ToArg64(ped));
    uint64_t* hr = nativeCall();
    float heading = hr ? *reinterpret_cast<float*>(hr) : 0.0f;

    nativeInit(0xAF35D0D2583051B0ULL); // CREATE_VEHICLE
    nativePush64(ToArg64(hash));
    nativePush64(ToArg64(pos.x));
    nativePush64(ToArg64(pos.y));
    nativePush64(ToArg64(pos.z));
    nativePush64(ToArg64(heading));
    nativePush64(ToArg64(1));
    nativePush64(ToArg64(0));
    uint64_t* veh_r = nativeCall();
    int veh = veh_r ? static_cast<int>(*veh_r) : 0;

    nativeInit(0xE532F5D78798DAABULL); // SET_MODEL_AS_NO_LONGER_NEEDED
    nativePush64(ToArg64(hash));
    nativeCall();
    return static_cast<uint64_t>(veh);
}
static const char* kRoomInboxFile = "kurdrp_room_bus.txt";
static uint64_t g_last_pkt_seq = 0;

bool IsRoomHost() {
    nativeInit(0x8DB8CFFD58B62552ULL); // NETWORK_IS_HOST
    uint64_t* r = nativeCall();
    if (r && (*r != 0)) return true;
    nativeInit(0x10FAB35428CCC9D7ULL); // NETWORK_IS_SESSION_STARTED
    uint64_t* s = nativeCall();
    return !(s && (*s != 0));
}

static void AppendRoomBus(const std::string& target, const std::string& pkt) {
    static uint64_t local_seq = 1;
    uint64_t seq = (GetTickCount64() << 12) | (local_seq++ & 0xFFFULL);
    std::string encoded = pkt;
    std::replace(encoded.begin(), encoded.end(), '\n', '\x1E');
    std::ofstream out(kRoomInboxFile, std::ios::app);
    out << seq << "\t" << g_account_id << "\t" << target << "\t" << encoded << "\n";
}

void SendRoomPacketToHost(const std::string& pkt) {
    AppendRoomBus("HOST", pkt);
}

void BroadcastRoomPacket(const std::string& pkt) {
    AppendRoomBus("ALL", pkt);
}

void SendRoomPacketToPeer(const std::string& peer, const std::string& pkt) {
    AppendRoomBus(peer, pkt);
}

static void PollRoomBus() {
    if (!fs::exists(kRoomInboxFile)) return;
    std::ifstream in(kRoomInboxFile);
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        size_t t1 = line.find('\t');
        size_t t2 = (t1 == std::string::npos) ? std::string::npos : line.find('\t', t1 + 1);
        size_t t3 = (t2 == std::string::npos) ? std::string::npos : line.find('\t', t2 + 1);
        if (t3 == std::string::npos) continue;

        uint64_t seq = std::stoull(line.substr(0, t1));
        if (seq <= g_last_pkt_seq) continue;
        g_last_pkt_seq = seq;

        std::string sender = line.substr(t1 + 1, t2 - t1 - 1);
        std::string target = line.substr(t2 + 1, t3 - t2 - 1);
        if (sender == g_account_id) continue;

        bool for_me = (target == "ALL") ||
                      (target == g_account_id) ||
                      (target == "HOST" && IsRoomHost());
        if (!for_me) continue;

        std::string pkt = line.substr(t3 + 1);
        std::replace(pkt.begin(), pkt.end(), '\x1E', '\n');
        OnRoomPacketReceived(sender, pkt);
    }
}
enum class MenuPage { Closed, Main, GarageBuy, Parking, BazarRoot, BazarBuy, BazarSell };

static MenuPage g_page = MenuPage::Closed;
static size_t g_cursor = 0;
static int g_sell_price = 0;

static void DrawTextLine(float x, float y, float scale, const char* text, int r, int g, int b, int a) {
    nativeInit(0x66E0276CC5F6B9DAULL); // SET_TEXT_FONT
    nativePush64(ToArg64(0));
    nativeCall();

    nativeInit(0x07C837F9A01C34C9ULL); // SET_TEXT_SCALE
    nativePush64(ToArg64(scale));
    nativePush64(ToArg64(scale));
    nativeCall();

    nativeInit(0xBE6B23FFA53FB442ULL); // SET_TEXT_COLOUR
    nativePush64(ToArg64(r));
    nativePush64(ToArg64(g));
    nativePush64(ToArg64(b));
    nativePush64(ToArg64(a));
    nativeCall();

    nativeInit(0x25FBB336DF1804CBULL); // BEGIN_TEXT_COMMAND_DISPLAY_TEXT
    nativePush64(ToArg64("STRING"));
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL); // ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME
    nativePush64(ToArg64(text));
    nativeCall();

    nativeInit(0xCD015E5BB0D96A57ULL); // END_TEXT_COMMAND_DISPLAY_TEXT
    nativePush64(ToArg64(x));
    nativePush64(ToArg64(y));
    nativeCall();
}

static bool KeyPressedOnce(int vk) {
    return (GetAsyncKeyState(vk) & 1) != 0;
}

static void RenderAndTickMenu() {
    if (KeyPressedOnce(VK_F7)) {
        g_page = (g_page == MenuPage::Closed) ? MenuPage::Main : MenuPage::Closed;
        g_cursor = 0;
    }
    if (g_page == MenuPage::Closed) return;

    if (KeyPressedOnce('X')) {
        g_page = (g_page == MenuPage::Main || g_page == MenuPage::Closed) ? MenuPage::Closed : MenuPage::Main;
        g_cursor = 0;
        return;
    }

    char buf[256];
    if (g_page == MenuPage::Main) {
        DrawTextLine(0.03f, 0.08f, 0.42f, "KURDRP - GARAGE & ONLINE BAZAR", 255, 215, 0, 255);
        DrawTextLine(0.03f, 0.13f, 0.34f, "~g~[A / E]~w~ Garage Krini Sayara (FiveM View)", 255, 255, 255, 255);
        DrawTextLine(0.03f, 0.17f, 0.34f, "~g~[A / E]~w~ Krin/Froshtn | ~g~[RT / GAS]~w~ Froshtn", 255, 255, 255, 255);
        DrawTextLine(0.03f, 0.21f, 0.34f, "~b~[A / E]~w~ Parking (Sayarakani Xot)", 255, 255, 255, 255);
        if (KeyPressedOnce('E') || KeyPressedOnce(VK_RETURN)) { g_page = MenuPage::GarageBuy; g_cursor = 0; }
        else if (KeyPressedOnce('A')) { g_page = MenuPage::BazarRoot; g_cursor = 0; }
        else if (KeyPressedOnce('F')) { g_page = MenuPage::Parking; g_cursor = 0; }
    } else if (g_page == MenuPage::GarageBuy) {
        if (KeyPressedOnce(VK_DOWN)) g_cursor = (g_cursor + 1) % kCatalogCount;
        if (KeyPressedOnce(VK_UP)) g_cursor = (g_cursor + kCatalogCount - 1) % kCatalogCount;
        const auto& c = kCatalog[g_cursor];
        DrawTextLine(0.03f, 0.08f, 0.40f, "GARAGE SAYARA (KRIN)", 255, 215, 0, 255);
        std::snprintf(buf, sizeof(buf), "%s%s - $%d", "> ", c.label, c.min_price);
        DrawTextLine(0.03f, 0.13f, 0.35f, buf, 255, 255, 255, 255);
        std::snprintf(buf, sizeof(buf), "Cash: $%d | Min: $%d | Max: $%d", NativeGetCash(), c.min_price, c.max_price);
        DrawTextLine(0.03f, 0.17f, 0.31f, buf, 200, 255, 200, 255);
        DrawTextLine(0.03f, 0.21f, 0.30f, "[A / ENTER] Krin | [X] Laydan", 180, 180, 180, 255);
        if (KeyPressedOnce('A') || KeyPressedOnce(VK_RETURN)) GarageBuyVehicle(g_cursor);
    } else if (g_page == MenuPage::Parking) {
        DrawTextLine(0.03f, 0.08f, 0.40f, "PARKING (1x SPAWN)", 120, 200, 255, 255);
        if (g_owned.empty()) {
            DrawTextLine(0.03f, 0.13f, 0.34f, "Hich sayarayaki amada niya.", 255, 255, 255, 255);
        } else {
            if (KeyPressedOnce(VK_DOWN)) g_cursor = (g_cursor + 1) % g_owned.size();
            const auto& oc = g_owned[g_cursor];
            std::snprintf(buf, sizeof(buf), "%s#%d %s", "> ", static_cast<int>(g_cursor + 1), oc.label.c_str());
            DrawTextLine(0.03f, 0.13f, 0.35f, buf, 255, 255, 255, 255);
            DrawTextLine(0.03f, 0.18f, 0.30f, "[DOWN] Gorin | [A/E] Spawn | [X] Laydan", 180, 180, 180, 255);
            if (KeyPressedOnce('A') || KeyPressedOnce('E')) ParkingSpawnSingle(g_cursor);
        }
    } else if (g_page == MenuPage::BazarRoot) {
        if (KeyPressedOnce(VK_DOWN) || KeyPressedOnce(VK_UP)) g_cursor = (g_cursor == 0) ? 1 : 0;
        DrawTextLine(0.03f, 0.08f, 0.40f, "ONLINE BAZAR", 255, 215, 0, 255);
        DrawTextLine(0.03f, 0.13f, 0.34f, g_cursor == 0 ? "> 1. KRIN (Sayaray Xalk)" : "  1. KRIN (Sayaray Xalk)", 255, 255, 255, 255);
        DrawTextLine(0.03f, 0.17f, 0.34f, g_cursor == 1 ? "> 2. FROSHTN (Sayarakani Xot)" : "  2. FROSHTN (Sayarakani Xot)", 255, 255, 255, 255);
        DrawTextLine(0.03f, 0.21f, 0.30f, "[A / ENTER] Krdnawa | [X] Laydan", 180, 180, 180, 255);
        if (KeyPressedOnce('A') || KeyPressedOnce(VK_RETURN)) {
            g_page = (g_cursor == 0) ? MenuPage::BazarBuy : MenuPage::BazarSell;
            g_cursor = 0;
            g_sell_price = 0;
        }
    } else if (g_page == MenuPage::BazarBuy) {
        std::vector<MarketListing> open_items;
        {
            std::lock_guard<std::mutex> lk(g_lock);
            for (const auto& l : g_one_state.listings) {
                if (l.state == ListingState::Open) open_items.push_back(l);
            }
        }
        DrawTextLine(0.03f, 0.08f, 0.40f, "ONLINE BAZAR - [KRIN]", 255, 215, 0, 255);
        if (open_items.empty()) {
            DrawTextLine(0.03f, 0.13f, 0.34f, "Hich sayarayak bo froshtn niya.", 255, 255, 255, 255);
        } else {
            if (KeyPressedOnce(VK_DOWN)) g_cursor = (g_cursor + 1) % open_items.size();
            const auto& item = open_items[g_cursor % open_items.size()];
            if (item.seller_acc == g_account_id) {
                std::snprintf(buf, sizeof(buf), "%s%s - $%d [Sayarakay To]", "> ", item.label.c_str(), item.price);
            } else {
                std::snprintf(buf, sizeof(buf), "%s%s - $%d (%s)", "> ", item.label.c_str(), item.price, item.seller_acc.c_str());
            }
            DrawTextLine(0.03f, 0.13f, 0.34f, buf, 255, 255, 255, 255);
            DrawTextLine(0.03f, 0.18f, 0.30f, "[A/ENTER] Krin yan Garanaway Sayarakay To | [X] Laydan", 180, 180, 180, 255);
            if (KeyPressedOnce('A') || KeyPressedOnce(VK_RETURN)) BazarBuyOrCancel(item.listing_id);
        }
    } else if (g_page == MenuPage::BazarSell) {
        DrawTextLine(0.03f, 0.08f, 0.40f, "ONLINE BAZAR - [FROSHTN]", 255, 215, 0, 255);
        if (g_owned.empty()) {
            DrawTextLine(0.03f, 0.13f, 0.34f, "Hich sayarayakt niya bo froshtn.", 255, 255, 255, 255);
        } else {
            if (KeyPressedOnce(VK_DOWN)) { g_cursor = (g_cursor + 1) % g_owned.size(); g_sell_price = 0; }
            const auto& oc = g_owned[g_cursor];
            int min_p = 10000, max_p = 1000000;
            for (size_t i = 0; i < kCatalogCount; ++i) {
                if (oc.model == kCatalog[i].model) {
                    min_p = kCatalog[i].min_price;
                    max_p = kCatalog[i].max_price;
                    break;
                }
            }
            if (g_sell_price < min_p || g_sell_price > max_p) g_sell_price = min_p;
            if (KeyPressedOnce(VK_LEFT)) g_sell_price = (std::max)(min_p, g_sell_price - 5000);
            if (KeyPressedOnce(VK_RIGHT)) g_sell_price = (std::min)(max_p, g_sell_price + 5000);
            std::snprintf(buf, sizeof(buf), "Nrx: $%d [Min $%d - Max $%d]", g_sell_price, min_p, max_p);
            DrawTextLine(0.03f, 0.13f, 0.34f, oc.label.c_str(), 255, 255, 255, 255);
            DrawTextLine(0.03f, 0.17f, 0.32f, buf, 200, 255, 200, 255);
            DrawTextLine(0.03f, 0.21f, 0.30f, "[DOWN] Sayara | [LEFT/RIGHT] Nrx", 180, 180, 180, 255);
            DrawTextLine(0.03f, 0.25f, 0.30f, "[F / A] Froshtn (1x) | [X] Laydan", 180, 180, 180, 255);
            if (KeyPressedOnce('F') || KeyPressedOnce('A')) BazarListOwnedCar(g_cursor, g_sell_price, min_p, max_p);
        }
    }
}

static void ScriptMain() {
    OnAsiStartup();
    while (true) {
        PollRoomBus();
        RenderAndTickMenu();
        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        scriptRegister(hModule, ScriptMain);
    } else if (ul_reason_for_call == DLL_PROCESS_DETACH) {
        scriptUnregister(hModule);
    }
    return TRUE;
}
