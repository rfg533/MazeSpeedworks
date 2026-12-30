// Engine and drive type swaps from Engine n' Drivetrain Swaps by Tokochev23, part of Maze Speedworks since 1.3.4.
// Shop items, pages, settings and the shared hooks are in MazeSpeedworks.cpp.
//
// MIT License
//
// Copyright (c) 2026 Tokochev23
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
#pragma once

namespace swaps {

constexpr uint32_t ENGINE_SLOT = 0x1324C9DA;
constexpr uint32_t STAGE_TAG = 0x38BBA913;
constexpr uint32_t ENGINE_TABLE = 0x88D3A1A3;
constexpr uint32_t GEARBOX_TABLE = 0x6FDD2F18;
constexpr uint32_t DRIVE_TABLE = 0xEDF48412;
constexpr int SOUND_GROUPS = 20;
constexpr uint32_t CAR_SOUND_COMMANDS = 0xF0A244EF;

// The workshop only lets the player rev the engine on pages it knows. This is one of them, and no menu uses it.
constexpr uint32_t SWAP_PAGE = 0x3FB2FE21;
constexpr uint32_t SWAP_PAGE_TEXT = HashName("ENGINE_SWAPS_PAGE_TEXT");
// The game has a title for this one and its workshop script knows it, but it isn't in any menu.
constexpr uint32_t DRIVE_PAGE = 0x726CF09E;
constexpr uint32_t DRIVE_PAGE_TEXT = HashName("ENGINE_SWAPS_DRIVE_PAGE_TEXT");
constexpr uint32_t DRIVES_GROUP = HashName("ENGINE_SWAPS_DRIVES");
constexpr uint32_t SWAPS_GROUP = HashName("ENGINE_SWAPS_GROUP");
constexpr uint32_t UPGRADES_GROUP = HashName("ENGINE_SWAPS_UPGRADES");

constexpr uintptr_t RVA_PARTS_IN_SLOT = 0x3817190;
constexpr uintptr_t RVA_PARTS_IN_SLOT_BY_SHOP = 0x3817A10;
constexpr uintptr_t RVA_PARTS_IN_SLOT_RETURN = 0x4AB067A;
constexpr uintptr_t RVA_PARTS_IN_SLOT_BY_SHOP_RETURN = 0x4AB08DE;
constexpr uintptr_t RVA_PART_TAGS = 0x4AAAB00;
constexpr uintptr_t RVA_APPLY_PARTS = 0x3D3B740;
constexpr uintptr_t RVA_CAR_SOUND_UPDATE = 0x3D19DF0;
constexpr uintptr_t RVA_PICK_CAR_SOUND = 0xDEF480;
constexpr uintptr_t RVA_REMOVE_CAR_SOUND = 0x98EC90;
constexpr uintptr_t RVA_ENABLE_SOUND_GROUP = 0x835AA0;
constexpr uintptr_t RVA_OPEN_SOUND_COMMANDS = 0x4E52AA0;
constexpr uintptr_t RVA_CLOSE_SOUND_COMMANDS = 0x4E529A0;
constexpr uintptr_t RVA_FITTED_PARTS = 0x4E68150;
constexpr uintptr_t RVA_MODEL_INDEX = 0x380F180;
constexpr uintptr_t RVA_MODEL_TABLES = 0x5289D30;
constexpr uintptr_t RVA_GAME_ALLOC = 0x4D9C140;
constexpr uintptr_t RVA_NEW_PART = 0x2010FB0;
constexpr uintptr_t RVA_PART_METHODS = 0x63E2310;
constexpr uintptr_t RVA_PART_CATALOGUE_METHODS = 0x63E8350;
constexpr size_t PART_SIZE = 0x78;
constexpr uintptr_t RVA_GAME_FREE = 0x4D9C130;

template <typename T>
struct GameArray {
    uint32_t capacity;
    uint32_t count;
    T* items;
};

struct Part {
    uint8_t unknown0[0x1A];
    bool isNew; // its tags still have to be looked up
    uint8_t unknown1B[5];
    uint32_t id;
};

struct FittedParts {
    uint8_t unknown[0x304];
    uint32_t count;
    Part** items;
    uint8_t unknown310[0x40];
    uint32_t model;
};

struct GameCar {
    uint8_t unknown[0x9C];
    uint32_t id;
};

// One table of a car's handling: engine, gearbox, brakes and so on.
struct Table {
    virtual void Unknown0() = 0;
    virtual void Unknown1() = 0;
    virtual uint32_t Kind() = 0;
    virtual Table* Clone() = 0;
};

struct EngineTable : Table {
    uint8_t unknown8[0x24];
    float riseRate; // how fast the revs may climb and drop, in rpm per second. 0 is no limit.
    uint8_t unknown30[4];
    float fallRate;
};

struct Differential {
    float values[3];
};

struct DriveTable : Table {
    uint8_t unknown8[0x58];
    float front;     // 0 to 1
    float frontAxle; // twice that
    float rearAxle;  // twice what is left
    uint8_t unknown6C[4];
    Differential frontDifferential;
    uint8_t unknown7C[0xC];
    Differential rearDifferential;
};

struct ModelTables {
    uint8_t unknown0[8];
    uint32_t model;
    uint8_t unknownC[8];
    uint32_t count;
    Table** items;
};

struct CarTables {
    uint8_t unknown0[8];
    uintptr_t car;
    uint8_t unknown10[0x14];
    uint32_t count;
    Table** items;
    uint8_t unknown30[0x28];
    ModelTables* model;
    bool ownCopies;
};

struct CarSound {
    uint8_t unknown0[0xB0];
    uintptr_t car;
    uint8_t unknownB8[0xF8];
    uint8_t groups[0x128];
    uint32_t activeGroups;
    uint8_t unknown2DC[0x350];
    uint32_t forcedName;
};

struct CarSoundSlot {
    uint8_t unknown0[8];
    uintptr_t car;
    uint8_t unknown10[0x18];
    CarSound* sound;
};

using PartsInSlotFn = void* (*)(uint32_t car, uint32_t slot, GameArray<uint32_t>* out);
using PartsInSlotByShopFn = void* (*)(uint32_t car, uint32_t slot, void* shops, GameArray<Part*>* out);
using PartTagsFn = bool (*)(uint32_t tag, uint32_t part, void* out);
using ApplyPartsFn = uintptr_t (*)(CarTables* tables, void* effects, uintptr_t c, uintptr_t d);
using CarSoundUpdateFn = uintptr_t (*)(CarSoundSlot* slot, uintptr_t b, uintptr_t c, uintptr_t d);
using PickCarSoundFn = uintptr_t (*)(CarSound* sound, uint32_t defaultName);

std::atomic<bool> g_on{false}; // off when the original mod is installed too, or when a hook failed
bool g_sold[ENGINE_COUNT];
int g_price[ENGINE_COUNT];
bool g_driveSold[DRIVE_TYPE_COUNT];
int g_drivePrice[DRIVE_TYPE_COUNT];
PartsInSlotFn g_origPartsInSlot = nullptr;
PartsInSlotByShopFn g_origPartsInSlotByShop = nullptr;
PartTagsFn g_origPartTags = nullptr;
ApplyPartsFn g_origApplyParts = nullptr;
CarSoundUpdateFn g_origCarSoundUpdate = nullptr;
PickCarSoundFn g_origPickCarSound = nullptr;

struct PartList {
    uint32_t parts[128];
    uint32_t count;

    void Add(uint32_t part) {
        if (count < 128) parts[count++] = part;
    }
};

// What the two engine pages offer the last car a workshop asked about, and everything it could buy on them.
PartList g_upgrades, g_swaps, g_stock;
bool g_onSwapPage = false;
uint64_t g_listedAt = 0;
std::atomic<int> g_shopFamily{-1};

struct ItemLook {
    uint32_t item;
    uint32_t name;
    int price;
};
std::vector<ItemLook> g_usualLooks;

struct SwappedCar {
    uintptr_t car;
    uint32_t id;
    uint32_t donor; // 0 when the car just got its own kind back
    bool restartSound;
};
std::vector<SwappedCar> g_swapped;
std::atomic<size_t> g_swappedCount{0};
std::atomic<uint32_t> g_pendingRestarts{0};
SRWLOCK g_swappedLock = SRWLOCK_INIT;

template <typename T>
T GameFunction(uintptr_t rva) {
    return reinterpret_cast<T>(g_game + rva);
}

// The game keeps flags in the low bits of its car pointers.
uintptr_t CarAddress(uintptr_t pointer) { return pointer & ~(uintptr_t)15; }

// ---- What engine a car has ----

const std::unordered_map<uint32_t, int>& ModelFamilyMap() {
    static const auto map = [] {
        std::unordered_map<uint32_t, int> m;
        m.reserve(sizeof(CARS) / sizeof(CARS[0]) * 2);
        for (const Car& car : CARS) m[car.model] = car.family;
        return m;
    }();
    return map;
}

struct PartInfo {
    int engine;
    int family;
};

const std::unordered_map<uint32_t, PartInfo>& PartInfoMap() {
    static const auto map = [] {
        std::unordered_map<uint32_t, PartInfo> m;
        m.reserve(256);
        for (int family = 0; family < FAMILY_COUNT; family++) {
            for (uint32_t stage : FAMILIES[family].stages) m[stage] = {-1, family};
        }
        for (int engine = 0; engine < ENGINE_COUNT; engine++) {
            for (int stage = 0; stage < 4; stage++) m[OwnPart(engine, stage)] = {engine, -1};
        }
        return m;
    }();
    return map;
}

int FamilyOfPart(uint32_t part) {
    const auto& map = PartInfoMap();
    auto it = map.find(part);
    return it == map.end() ? -1 : it->second.family;
}

int FamilyOfModel(uint32_t model) {
    const auto& map = ModelFamilyMap();
    auto it = map.find(model);
    return it == map.end() ? -1 : it->second;
}

int OwnEngine(uint32_t part) {
    const auto& map = PartInfoMap();
    auto it = map.find(part);
    return it == map.end() ? -1 : it->second.engine;
}

int EngineFrom(uint32_t donor) {
    for (int engine = 0; engine < ENGINE_COUNT; engine++) {
        if (ENGINES[engine].donor == donor) return engine;
    }
    return -1;
}

// Which of our engines a part stands for in a car of this family, or -1 when it's a stage of the car's own engine.
int EngineOfPart(uint32_t part, int family) {
    int engine = OwnEngine(part);
    if (engine >= 0) return engine;
    // My first builds used a stage of another family as the swap. My save still has those.
    int other = FamilyOfPart(part);
    return other < 0 || other == family ? -1 : EngineFrom(FAMILIES[other].donor);
}

uint32_t PartOfStage(uint32_t part, int stage) {
    int engine = OwnEngine(part);
    return engine >= 0 ? OwnPart(engine, stage) : FAMILIES[FamilyOfPart(part)].stages[stage];
}

const FittedParts* PartsOf(uint32_t car) { return GameFunction<const FittedParts* (*)(uint32_t)>(RVA_FITTED_PARTS)(car); }

// The engine part a car has, or 0 when it runs as it left the factory.
uint32_t FittedEngine(const FittedParts* parts) {
    if (!parts || !parts->items) return 0;
    const auto& map = PartInfoMap();
    for (uint32_t i = 0; i < parts->count; i++) {
        uint32_t id = parts->items[i] ? parts->items[i]->id : 0;
        if (id && map.find(id) != map.end()) return id;
    }
    return 0;
}

// The car whose engine this one should run on, or 0 when it has its own.
uint32_t FindDonor(uint32_t car, uint32_t model) {
    int family = FamilyOfModel(model);
    int engine = family < 0 ? -1 : EngineOfPart(FittedEngine(PartsOf(car)), family);
    return engine < 0 ? 0 : ENGINES[engine].donor;
}

// ---- Which wheels drive a car ----

int DriveOfPart(uint32_t part) {
    uint32_t type = part - DrivePart(0);
    return type < DRIVE_TYPE_COUNT ? (int)type : -1;
}

// The drive type a car was given in a workshop, or -1.
int FittedDrive(const FittedParts* parts) {
    if (!parts || !parts->items) return -1;
    for (uint32_t i = 0; i < parts->count; i++) {
        int type = parts->items[i] ? DriveOfPart(parts->items[i]->id) : -1;
        if (type >= 0) return type;
    }
    return -1;
}

// ---- Our parts ----

void AddCopy(const PartDefinition& original, uint32_t part, uint32_t item) {
    // Never freed, the game keeps using it even after the plugin is reloaded.
    auto* own = new PartDefinition(original);
    own->id = part;
    own->item = item;
    if (auto* added = (Part*)g_origAddPart(own)) added->isNew = true;
}

// The game adds its parts one by one while it loads, before it creates the cars in a save. Ours go in right after the part
// they're copied from. Saves only keep part ids, and the game skips the ones it doesn't know.
void AddParts(PartDefinition* definition) {
    if (definition->id == GAME_DRIVE_PART) {
        for (int type = 0; type < DRIVE_TYPE_COUNT; type++) AddCopy(*definition, DrivePart(type), DriveItem(type));
    }
    int family = FamilyOfPart(definition->id);
    if (family < 0) return;
    const uint32_t* stages = FAMILIES[family].stages;
    int stage = (int)(std::find(stages, stages + 4, definition->id) - stages);
    for (int engine = 0; engine < ENGINE_COUNT; engine++) {
        if (ENGINES[engine].family != family) continue;
        AddCopy(*definition, OwnPart(engine, stage), OwnItem(engine, stage));
    }
}

// ---- Power and gears ----

void CopyTable(CarTables* to, const ModelTables* from, uint32_t kind) {
    for (uint32_t i = 0; i < to->count; i++) {
        if (!to->items[i] || to->items[i]->Kind() != kind) continue;
        for (uint32_t j = 0; j < from->count; j++) {
            if (!from->items[j] || from->items[j]->Kind() != kind) continue;
            if (Table* copy = from->items[j]->Clone()) {
                to->items[i] = copy;
                to->ownCopies = true;
            }
            return;
        }
    }
}

const ModelTables* TablesOf(uint32_t model) {
    int index = GameFunction<int (*)(uint32_t)>(RVA_MODEL_INDEX)(model);
    return index > 0 ? GameFunction<const ModelTables* (*)(int)>(RVA_MODEL_TABLES)(index) : nullptr;
}

Table* FindTable(Table* const* items, uint32_t count, uint32_t kind) {
    for (uint32_t i = 0; i < count; i++) {
        if (items[i] && items[i]->Kind() == kind) return items[i];
    }
    return nullptr;
}

EngineTable* FindEngineTable(Table* const* items, uint32_t count) { return (EngineTable*)FindTable(items, count, ENGINE_TABLE); }

// Upgrades add a few percent of the car's original value. If the new engine has no limit (0), that turns into a tiny one
// and it takes forever to rev.
void KeepRevsFree(const ModelTables* from, CarTables* to) {
    const EngineTable* original = FindEngineTable(from->items, from->count);
    EngineTable* engine = FindEngineTable(to->items, to->count);
    if (!original || !engine || engine == FindEngineTable(to->model->items, to->model->count)) return; // shared by every car of its model
    if (original->riseRate == 0) engine->riseRate = 0;
    if (original->fallRate == 0) engine->fallRate = 0;
}

// The caller holds the lock.
void ForgetSwap(size_t i) {
    if (g_swapped[i].restartSound) g_pendingRestarts.fetch_sub(1, std::memory_order_acq_rel);
    g_swapped.erase(g_swapped.begin() + i);
    g_swappedCount = g_swapped.size();
}

void RememberSwap(uintptr_t car, uint32_t id, uint32_t donor) {
    AcquireSRWLockExclusive(&g_swappedLock);
    size_t i = 0;
    while (i < g_swapped.size() && g_swapped[i].car != car) i++;
    // The game reuses the memory of cars that are gone.
    if (i < g_swapped.size() && g_swapped[i].id != id) {
        ForgetSwap(i);
        i = g_swapped.size();
    }
    if (i == g_swapped.size()) {
        if (donor) {
            g_swapped.push_back({car, id, donor, true});
            g_pendingRestarts.fetch_add(1, std::memory_order_release);
        }
    } else if (g_swapped[i].donor != donor) {
        if (!g_swapped[i].restartSound) g_pendingRestarts.fetch_add(1, std::memory_order_release);
        g_swapped[i] = {car, id, donor, true};
    }
    g_swappedCount = g_swapped.size();
    ReleaseSRWLockExclusive(&g_swappedLock);
}

void ForgetGoneCars() {
    AcquireSRWLockShared(&g_swappedLock);
    std::vector<SwappedCar> swapped = g_swapped;
    ReleaseSRWLockShared(&g_swappedLock);
    // Don't hold the lock while asking the game. Its other threads may be waiting for it in our hooks.
    for (const SwappedCar& gone : swapped) {
        if (PartsOf(gone.id)) continue;
        AcquireSRWLockExclusive(&g_swappedLock);
        for (size_t i = 0; i < g_swapped.size(); i++) {
            if (g_swapped[i].car != gone.car || g_swapped[i].id != gone.id) continue;
            ForgetSwap(i);
            break;
        }
        ReleaseSRWLockExclusive(&g_swappedLock);
    }
}

// Taken from the game's own cars. An axle without power is all zeros.
constexpr Differential NO_POWER = {0.0f, 0.0f, 0.0f};
constexpr Differential FRONT_ONLY = {0.75f, 0.75f, 1.0f};
constexpr Differential REAR_ONLY = {0.36f, 0.36f, 1.0f};
constexpr Differential BOTH_AXLES = {0.7f, 0.7f, 1.0f};

void ChangeDrive(CarTables* tables, int type) {
    float front = DRIVE_TYPES[type].front;
    for (uint32_t i = 0; i < tables->count; i++) {
        if (!tables->items[i] || tables->items[i]->Kind() != DRIVE_TABLE) continue;
        auto* drive = (DriveTable*)tables->items[i]->Clone();
        if (!drive) return;
        drive->front = front;
        drive->frontAxle = 2 * front;
        drive->rearAxle = 2 * (1 - front);
        drive->frontDifferential = front == 0 ? NO_POWER : front == 1 ? FRONT_ONLY : BOTH_AXLES;
        drive->rearDifferential = front == 1 ? NO_POWER : front == 0 ? REAR_ONLY : BOTH_AXLES;
        tables->items[i] = drive;
        tables->ownCopies = true;
        return;
    }
}

// Runs when a car spawns and after every part change, right before the game applies the parts to the car's tables.
uintptr_t ApplyPartsHook(CarTables* tables, void* effects, uintptr_t c, uintptr_t d) {
    uintptr_t car = CarAddress(tables->car);
    const ModelTables* model = nullptr;
    if (car && tables->model) {
        uint32_t id = ((GameCar*)car)->id;
        uint32_t donor = FindDonor(id, tables->model->model);
        model = donor ? TablesOf(donor) : nullptr;
        if (model) {
            CopyTable(tables, model, ENGINE_TABLE);
            CopyTable(tables, model, GEARBOX_TABLE);
        }
        RememberSwap(car, id, donor);
        int drive = FittedDrive(PartsOf(id));
        if (drive >= 0) ChangeDrive(tables, drive);
    }
    uintptr_t result = g_origApplyParts(tables, effects, c, d);
    if (model) KeepRevsFree(model, tables);
    return result;
}

// ---- Sound ----

uint32_t SoundOf(uintptr_t car) {
    uint32_t donor = 0;
    AcquireSRWLockShared(&g_swappedLock);
    for (const SwappedCar& swapped : g_swapped) {
        if (swapped.car == car) donor = swapped.donor;
    }
    ReleaseSRWLockShared(&g_swappedLock);
    return donor;
}

bool TakeSoundRestart(uintptr_t car) {
    bool restart = false;
    AcquireSRWLockExclusive(&g_swappedLock);
    for (size_t i = 0; i < g_swapped.size(); i++) {
        if (g_swapped[i].car != car) continue;
        restart = g_swapped[i].restartSound;
        if (restart) g_pendingRestarts.fetch_sub(1, std::memory_order_acq_rel);
        g_swapped[i].restartSound = false;
        if (!g_swapped[i].donor) g_swapped.erase(g_swapped.begin() + i);
        break;
    }
    g_swappedCount = g_swapped.size();
    ReleaseSRWLockExclusive(&g_swappedLock);
    return restart;
}

uintptr_t PickCarSoundHook(CarSound* sound, uint32_t defaultName) {
    if (g_swappedCount) {
        if (uint32_t donor = SoundOf(sound->car)) sound->forcedName = donor;
    }
    return g_origPickCarSound(sound, defaultName);
}

// Sound commands are lost unless one of these is open, and the game only opens its own inside the update below. There are
// 16 engine sound slots. Lose the command that stops one and it's never freed, until every car in the game goes silent.
struct SoundCommands {
    alignas(16) uint8_t state[0x30];
    alignas(16) uint8_t commands[0x1000];
    SoundCommands() {
        GameFunction<void (*)(void*, uint32_t, void*, uint32_t)>(RVA_OPEN_SOUND_COMMANDS)(state, CAR_SOUND_COMMANDS, commands, sizeof(commands));
    }
    ~SoundCommands() { GameFunction<void (*)(void*)>(RVA_CLOSE_SOUND_COMMANDS)(state); }
};

// The game only picks a car's sound once. After a swap we remove the old one, and this update creates it again.
uintptr_t CarSoundUpdateHook(CarSoundSlot* slot, uintptr_t b, uintptr_t c, uintptr_t d) {
    uint32_t groups = 0;
    if (g_pendingRestarts.load(std::memory_order_acquire) && TakeSoundRestart(CarAddress(slot->car)) && slot->sound) {
        groups = slot->sound->activeGroups;
        SoundCommands open;
        GameFunction<void (*)(CarSoundSlot*)>(RVA_REMOVE_CAR_SOUND)(slot);
    }
    uintptr_t result = g_origCarSoundUpdate(slot, b, c, d);
    // The game turns these on when a car gets close enough to hear. This one already was, so it would stay silent.
    if (groups && slot->sound) {
        SoundCommands open;
        for (int group = 0; group < SOUND_GROUPS; group++) {
            if (!(groups >> group & 1)) continue;
            GameFunction<void (*)(void*, int, bool)>(RVA_ENABLE_SOUND_GROUP)(slot->sound->groups, group, true);
        }
    }
    return result;
}

// ---- Workshop ----

Part* FindPart(uint32_t id) { return (Part*)FindEntry(RVA_PART_CATALOGUE, id); }

// ---- Our parts after a late start ----

struct PartCatalogue {
    void** methods;
    uint8_t unknown8[8];
    uint32_t capacity;
    uint32_t count;
    uint32_t* offsets; // from the catalogue base, sorted by id
    bool keepsSorted;
    bool unsorted;
    uint8_t unknown22[2];
    bool unfinished; // new parts still have to look up what they consist of
};
static_assert(offsetof(PartCatalogue, offsets) == 0x18 && offsetof(PartCatalogue, unfinished) == 0x24);

struct LatePart {
    const PartDefinition* original;
    uint32_t part, item;
};

// The parts of ours the game doesn't have. False while the ones they're copied from aren't there yet.
bool MissingParts(std::vector<LatePart>* missing) {
    auto need = [&](uint32_t original, uint32_t part, uint32_t item) {
        auto* from = (CatalogueEntry*)FindPart(original);
        if (!from || !from->definition) return false;
        if (!FindPart(part)) missing->push_back({(const PartDefinition*)from->definition, part, item});
        return true;
    };
    for (int type = 0; type < DRIVE_TYPE_COUNT; type++) {
        if (!need(GAME_DRIVE_PART, DrivePart(type), DriveItem(type))) return false;
    }
    for (int engine = 0; engine < ENGINE_COUNT; engine++) {
        for (int stage = 0; stage < 4; stage++) {
            if (!need(FAMILIES[ENGINES[engine].family].stages[stage], OwnPart(engine, stage), OwnItem(engine, stage))) return false;
        }
    }
    return true;
}

// AddParts does this while the game loads its own parts. Later on other threads are looking parts up, so the longer list is
// made on the side and swapped in when it's done. Returns how many parts were added, or -1 when it's too early.
int AddLateParts() {
    auto* catalogue = *(PartCatalogue**)(g_game + RVA_PART_CATALOGUE);
    auto* base = *(uint8_t**)(g_game + RVA_CATALOGUE_BASE);
    if (!catalogue || !base || !catalogue->count || !catalogue->offsets || catalogue->unsorted || catalogue->unfinished) return -1;
    std::vector<LatePart> missing;
    if (!MissingParts(&missing)) return -1;
    if (missing.empty()) return 0;
    const uint8_t newPart[] = {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x8B, 0x5A, 0x08};
    auto** partMethods = (void**)(g_game + RVA_PART_METHODS);
    if (!catalogue->keepsSorted || catalogue->methods != (void**)(g_game + RVA_PART_CATALOGUE_METHODS) || memcmp(g_game + RVA_NEW_PART, newPart, sizeof(newPart))) {
        LogLine("a", "The game's part catalogue isn't the one we know, so the engines and drive types are left out.");
        return 0;
    }
    auto alloc = GameFunction<void* (*)(size_t, size_t)>(RVA_GAME_ALLOC);
    std::vector<uint32_t> offsets(catalogue->offsets, catalogue->offsets + catalogue->count);
    for (const LatePart& late : missing) {
        void* memory = alloc(16, PART_SIZE);
        if (!memory) return 0;
        uint64_t offset = (uint64_t)memory - (uint64_t)base;
        if (offset == 0 || offset > UINT32_MAX) {
            LogLine("a", "The game's memory isn't laid out as expected, so the engines and drive types are left out.");
            return 0;
        }
        // Never freed, the game keeps using it even after the plugin is reloaded.
        auto* own = new PartDefinition(*late.original);
        own->id = late.part;
        own->item = late.item;
        auto* part = GameFunction<Part* (*)(void*, PartDefinition*)>(RVA_NEW_PART)(memory, own);
        // What the game does with new parts after loading.
        if (*(void***)part == partMethods) ((void (*)(Part*, int))partMethods[4])(part, 0);
        part->isNew = false;
        offsets.push_back((uint32_t)offset);
    }
    std::sort(offsets.begin(), offsets.end(), [&](uint32_t a, uint32_t b) { return ((Part*)(base + a))->id < ((Part*)(base + b))->id; });
    const uint32_t count = (uint32_t)offsets.size(), capacity = count + 64;
    auto* items = (uint32_t*)alloc(16, capacity * sizeof(uint32_t));
    if (!items) return 0;
    std::copy(offsets.begin(), offsets.end(), items);
    // The game reads the count first and then the list. The old list stays, another thread may be reading it.
    InterlockedExchangePointer((void**)&catalogue->offsets, items);
    InterlockedExchange((volatile LONG*)&catalogue->capacity, (LONG)capacity);
    InterlockedExchange((volatile LONG*)&catalogue->count, (LONG)count);
    return (int)missing.size();
}

uint32_t PartId(uint32_t id) { return id; }
uint32_t PartId(const Part* part) { return part->id; }

template <typename T>
bool Contains(const GameArray<T>& parts, uint32_t id) {
    for (uint32_t i = 0; i < parts.count; i++) {
        if (PartId(parts.items[i]) == id) return true;
    }
    return false;
}

template <typename T>
void Push(GameArray<T>* parts, T part) {
    if (parts->count == parts->capacity) {
        // The caller frees this list, so a bigger one has to come from the game's allocator. If the items sit right after
        // the header, the list is on the caller's stack and must not be freed.
        uint32_t capacity = parts->count + ENGINE_COUNT * 4;
        auto* items = (T*)GameFunction<void* (*)(size_t, size_t)>(RVA_GAME_ALLOC)(alignof(T), capacity * sizeof(T));
        if (!items) return;
        std::copy(parts->items, parts->items + parts->count, items);
        if ((void*)parts->items != parts + 1) GameFunction<void (*)(void*)>(RVA_GAME_FREE)(parts->items);
        parts->items = items;
        parts->capacity = capacity;
    }
    parts->items[parts->count++] = part;
}

void Append(GameArray<uint32_t>* parts, uint32_t id) { Push(parts, id); }

void Append(GameArray<Part*>* parts, uint32_t id) {
    if (Part* part = FindPart(id)) Push(parts, part);
}

uint32_t NameLabel(int engine) { return HashName("ENGINE_SWAPS") + engine; }
uint32_t DriveLabel(int type) { return HashName("ENGINE_SWAPS_DRIVE") + type; }

// Changes what an item is called and costs, and returns what it was.
ItemLook DressItem(const ItemLook& look) {
    ItemLook usual = look;
    if (auto* item = FindRow<ShopItem>(NAMES, look.item)) {
        for (uint16_t i = 0; i < item->textCount; i++) {
            if (!item->texts[i].count) continue;
            usual.name = item->texts[i].labels[0];
            item->texts[i].labels[0] = look.name;
        }
    }
    if (auto* item = FindRow<ItemCosts>(COSTS, look.item)) {
        for (uint16_t i = 0; i < item->costCount; i++) {
            Cost& cost = item->costs[i];
            if (!cost.priceCount || cost.prices[0].currency != DOLLARS) continue;
            usual.price = cost.prices[0].amount;
            cost.prices[0].amount = look.price;
        }
    }
    return usual;
}

uint32_t ItemOfPart(uint32_t part) {
    int engine = OwnEngine(part);
    if (engine >= 0) return OwnItem(engine, part - OwnPart(engine, 0));
    const Family& family = FAMILIES[FamilyOfPart(part)];
    return family.items[std::find(family.stages, family.stages + 4, part) - family.stages];
}

// Both pages sell the same parts. One calls them "Engine Upgrade Stage 1", the other "'60s V8 Engine 5.7L".
void DressItems(bool forSwapPage) {
    for (const ItemLook& usual : g_usualLooks) DressItem(usual);
    g_usualLooks.clear();
    if (!forSwapPage) return;
    for (uint32_t i = 0; i < g_swaps.count; i++) {
        uint32_t part = g_swaps.parts[i];
        int engine = EngineOfPart(part, g_shopFamily);
        if (engine >= 0) g_usualLooks.push_back(DressItem({ItemOfPart(part), NameLabel(engine), g_price[engine]}));
    }
}

template <typename T>
void AddEngines(uint32_t car, GameArray<T>* parts) {
    int family = -1;
    g_upgrades.count = g_swaps.count = g_stock.count = 0;
    for (uint32_t i = 0; i < parts->count; i++) {
        uint32_t part = PartId(parts->items[i]);
        if (family < 0) family = FamilyOfPart(part);
        g_upgrades.Add(part);
        g_stock.Add(part);
    }
    if (family < 0) return; // motorcycles, and cars without engine upgrades
    g_shopFamily = family;

    const FittedParts* carParts = PartsOf(car);
    uint32_t fitted = FittedEngine(carParts);
    int swap = fitted ? EngineOfPart(fitted, family) : -1;
    if (fitted && swap < 0) g_swaps.Add(fitted);
    for (int engine = 0; engine < ENGINE_COUNT; engine++) {
        bool sold = g_sold[engine] && FindPart(OwnPart(engine, 0)) && (!carParts || carParts->model != ENGINES[engine].donor);
        if (engine == swap) g_swaps.Add(fitted);
        else if (sold) g_swaps.Add(OwnPart(engine, 0));
        if (sold) {
            for (int stage = 0; stage < 4; stage++) g_stock.Add(OwnPart(engine, stage));
        }
    }
    if (swap >= 0) {
        g_upgrades.count = 0;
        for (int stage = 0; stage < 4; stage++) {
            g_upgrades.Add(PartOfStage(fitted, stage));
            g_stock.Add(PartOfStage(fitted, stage));
        }
    }
    // A page only shows parts that are in both its group and this list. Same for the stock.
    for (uint32_t i = 0; i < g_stock.count; i++) {
        if (!Contains(*parts, g_stock.parts[i])) Append(parts, g_stock.parts[i]);
    }
}

template <typename T>
void AddDriveTypes(uint32_t car, GameArray<T>* parts) {
    // The game's own part does nothing and has no name.
    T* end = std::remove_if(parts->items, parts->items + parts->count, [](T part) { return PartId(part) == GAME_DRIVE_PART; });
    parts->count = (uint32_t)(end - parts->items);

    const FittedParts* carParts = PartsOf(car);
    if (!carParts || FamilyOfModel(carParts->model) < 0) return;
    const ModelTables* model = TablesOf(carParts->model);
    auto* factory = model ? (DriveTable*)FindTable(model->items, model->count, DRIVE_TABLE) : nullptr;
    if (!factory) return;
    int fitted = FittedDrive(carParts);
    for (int type = 0; type < DRIVE_TYPE_COUNT; type++) {
        bool sold = g_driveSold[type] && type != FactoryDrive(factory->front);
        if ((sold || type == fitted) && !Contains(*parts, DrivePart(type))) Append(parts, DrivePart(type));
    }
}

// Other game code uses these functions too, so we only change the answer when a script is asking. There may be another
// plugin's hook in between, so check a few callers up.
bool CalledFrom(uintptr_t rva, void* retAddr) {
    if (retAddr == g_game + rva) return true;
    if (g_gameSize && retAddr >= g_game && retAddr < g_game + g_gameSize) return false;
    void* callers[6] = {};
    int count = RtlCaptureStackBackTrace(1, 6, callers, nullptr);
    for (int i = 0; i < count; i++) {
        if (callers[i] == g_game + rva) return true;
    }
    return false;
}

template <typename T>
void OnWorkshopList(uint32_t car, uint32_t slot, GameArray<T>* parts) {
    g_onSwapPage = false;
    if (slot == ENGINE_SLOT) AddEngines(car, parts);
    if (slot == DRIVE_SLOT) AddDriveTypes(car, parts);
}

void* PartsInSlotHook(uint32_t car, uint32_t slot, GameArray<uint32_t>* out) {
    void* result = g_origPartsInSlot(car, slot, out);
    if (CalledFrom(RVA_PARTS_IN_SLOT_RETURN, _ReturnAddress())) {
        OnWorkshopList(car, slot, out);
        g_listedAt = slot == ENGINE_SLOT ? GetTickCount64() : 0;
    }
    return result;
}

void* PartsInSlotByShopHook(uint32_t car, uint32_t slot, void* shops, GameArray<Part*>* out) {
    void* result = g_origPartsInSlotByShop(car, slot, shops, out);
    if (CalledFrom(RVA_PARTS_IN_SLOT_BY_SHOP_RETURN, _ReturnAddress())) OnWorkshopList(car, slot, out);
    return result;
}

// To show a page, the workshop asks for the parts in its slot and then for its group. When a car comes in it also asks for
// just the groups, once, and anything missing there can't be bought until the next visit. So that time we return every
// stage of every engine, or you couldn't upgrade a new engine right after the swap.
bool PartsInGroup(PartGroup* out, uint32_t group) {
    if (group == DRIVES_GROUP) {
        static const uint32_t parts[] = {DrivePart(FRONT_WHEEL), DrivePart(REAR_WHEEL), DrivePart(FOUR_BY_FOUR), DrivePart(ALL_WHEEL)};
        *out = {parts, DRIVE_TYPE_COUNT, sizeof(uint32_t)};
        return true;
    }
    if (group != SWAPS_GROUP && group != UPGRADES_GROUP) return false;
    bool showing = g_listedAt && GetTickCount64() - g_listedAt < 1000;
    g_listedAt = 0;
    g_onSwapPage = showing && group == SWAPS_GROUP;
    DressItems(g_onSwapPage);
    const PartList& page = group == SWAPS_GROUP ? g_swaps : g_upgrades;
    const PartList& list = showing || !page.count ? page : g_stock;
    *out = {list.parts, list.count, sizeof(uint32_t)};
    return true;
}

// The workshop treats two parts with the same stage as the same part, which would mark every engine as applied.
bool PartTagsHook(uint32_t tag, uint32_t part, void* out) {
    if (tag == STAGE_TAG && DriveOfPart(part) >= 0) return false;
    if (tag == STAGE_TAG && g_onSwapPage && PartInfoMap().find(part) != PartInfoMap().end()) return false;
    return g_origPartTags(tag, part, out);
}

// Full Engine only lists the parts of a group, so it can show the upgrades of the engine the car has now.
void OpenUpgrades(ShopPage* engines) {
    ShopPage* upgrades = engines->pages[0];
    if (upgrades->id != ENGINE_SLOT) return;
    upgrades->id = UPGRADES_GROUP;
    upgrades->text = ENGINE_SLOT;
}

void CloseUpgrades(ShopPage* engines) {
    ShopPage* upgrades = engines->pages[0];
    if (upgrades->id != UPGRADES_GROUP) return;
    upgrades->id = ENGINE_SLOT;
    upgrades->text = 0;
}

// Copied from Full Engine to keep its flags and the "Stock Engine" entry.
ShopPage* NewPage(const ShopPage* engines, uint32_t id, uint32_t text, uint32_t group, uint32_t slot, uint32_t stock) {
    auto* parts = new ShopPage{};
    parts->id = group;
    parts->type = PAGE_OF_PARTS;
    parts->text = slot;
    auto* page = new ShopPage(*engines);
    page->id = id;
    page->text = text;
    page->pages = new ShopPage* {parts};
    page->pageCount = page->pageCapacity = 1;
    page->items = CopyArray(engines->items, engines->itemCount);
    page->itemCapacity = page->itemCount;
    if (stock && page->itemCount) page->items[0].item = stock;
    return page;
}

ShopPage* NewSwapPage(const ShopPage* engines) { return NewPage(engines, SWAP_PAGE, SWAP_PAGE_TEXT, SWAPS_GROUP, ENGINE_SLOT, 0); }
ShopPage* NewDrivePage(const ShopPage* engines) { return NewPage(engines, DRIVE_PAGE, DRIVE_PAGE_TEXT, DRIVES_GROUP, DRIVE_SLOT, STOCK_DRIVE); }

void SetNames() {
    maze::SetName(SWAP_PAGE, "Engine Swap");
    maze::SetName(SWAP_PAGE_TEXT, "Fit another car's engine, with its power, gears and sound. Upgrade it under Full Engine.");
    for (int engine = 0; engine < ENGINE_COUNT; engine++) maze::SetName(NameLabel(engine), ENGINES[engine].title);
    maze::SetName(DRIVE_PAGE, "Drive Type");
    maze::SetName(DRIVE_PAGE_TEXT, "Choose which wheels get the power. Front, rear or all four.");
    maze::SetName(STOCK_DRIVE, "Stock Drive Type");
    for (int type = 0; type < DRIVE_TYPE_COUNT; type++) maze::SetName(DriveLabel(type), DRIVE_TYPES[type].title);
}

// Both mods would add the same parts. The ids are the same on purpose: a car keeps its engine whichever mod is there.
bool OriginalInstalled() {
    std::string path = PathNextToPlugin(".asi");
    path.replace(path.find_last_of("\\/") + 1, std::string::npos, "EngineDrivetrainSwaps.asi");
    return GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES || GetModuleHandleA("EngineDrivetrainSwaps.asi");
}

} // namespace swaps
