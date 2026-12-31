// Maze Speedworks by maze179, a ViceHook plugin for GTA VI build 1.0.2.1.
//
// The game already has body armour, bulletproof tyres and bulletproof glass, and lists them for 206 car models, but no
// shop sells them. This puts them in the workshop. The parts are the game's own, so a save stays valid without the mod.
//
// The shop structures, offsets and the way to add items and pages come from Engine n' Drivetrain Swaps by Tokochev23
// (MIT, see LICENSE.txt).
//
// 1.1.0 adds tuning. The game's height and wheel parts carry their own values. Its brake and weight parts carry zeros,
// so brake force (with the calipers), brake balance, grip and weight are set through ViceHook on the car the player drives, by the parts that car has.
// Stiffness and the nitrous tank are written into three unused, empty part records each.
//
// 1.3.0 adds steering, handbrake, gearing, launch and grip balance. They use engine parts that the game lists but never
// sells and that change nothing. The engine map uses the unsold air filters, which do add power.
//
// 1.3.4 includes the engine and drive type swaps of that mod, in EngineTable.h and EngineSwaps.h. With the original
// installed too, ours stay off.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <xinput.h>
#include <psapi.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include "main.h"
#include "natives.h"
#include "Notes.h"
#include "Tune.h"

#define MOD_VERSION "1.5.0"

namespace {

constexpr uint32_t HashName(const char* text) {
    uint32_t hash = 0;
    for (; *text; text++) {
        hash += (uint8_t)*text;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    hash += hash << 3;
    hash ^= hash >> 11;
    return hash + (hash << 15);
}

#include "EngineTable.h"

// ---- What the mod sells ----

constexpr uint32_t ARMOUR_SLOT = 0x76694229; // body_armour
constexpr uint32_t TYRE_SLOT = 0xC496B855;   // tyre_armour
constexpr uint32_t WINDOW_SLOT = 0xBF7DCC43; // windows
constexpr uint32_t BRAKE_SLOT = 0x3A25339A;
constexpr uint32_t WEIGHT_SLOT = 0x9C0E774C;
constexpr uint32_t GRIP_SLOT = 0x53964537;      // fuel system: listed by the game, but its parts are empty
constexpr uint32_t STIFFNESS_SLOT = 0x8A9ADBB6; // exhaust manifold: the same
constexpr uint32_t TANK_SLOT = 0x21637767;      // cooling: the same
constexpr uint32_t SUSPENSION_SLOT = 0xE6DE018F;
constexpr uint32_t WHEEL_SIZE_SLOT = 0x70CC453C;
constexpr uint32_t WHEEL_WIDTH_SLOT = 0xAFF34718;
constexpr uint32_t CAMBER_SLOT = 0x22102152;
constexpr uint32_t TRACK_SLOT = 0x2709D15C;
constexpr uint32_t CALIPER_SLOT = 0xE2F7859B;
constexpr uint32_t STEERING_SLOT = 0x6D5207FA;  // ignition: unsold, changes nothing
constexpr uint32_t HANDBRAKE_SLOT = 0x3BE36A74; // camshafts: the same
constexpr uint32_t GEARING_SLOT = 0x895FE9CB;   // cylinder head: the same
constexpr uint32_t LAUNCH_SLOT = 0x2B3E2378;    // pistons: the same
constexpr uint32_t BALANCE_SLOT = 0xEFF9F698;   // valves: the same
constexpr uint32_t POWER_SLOT = 0x235E97C9;     // air filter: unsold, adds power
constexpr uint32_t DRIFT_SLOT = 0x845694EE;     // intake manifold: the same, we take its power out
// The game has all of these parts for one axle as well, it just never sells them.
constexpr uint32_t FRONT_HEIGHT_SLOT = 0x5DABD1FE;
constexpr uint32_t FRONT_CAMBER_SLOT = 0xF75A745A;
constexpr uint32_t FRONT_TRACK_SLOT = 0x45331854;
constexpr uint32_t FRONT_SIZE_SLOT = 0x011A656D;
constexpr uint32_t FRONT_WIDTH_SLOT = 0x5B3D6626;
constexpr uint32_t REAR_HEIGHT_SLOT = 0xD2BA6A19;
constexpr uint32_t REAR_CAMBER_SLOT = 0x96C92330;
constexpr uint32_t REAR_TRACK_SLOT = 0x7C20A488;
constexpr uint32_t REAR_SIZE_SLOT = 0xF58F0E57;
constexpr uint32_t REAR_WIDTH_SLOT = 0x3E67C803;

struct Good {
    const char* key;   // in the .ini
    const char* title; // in the workshop
    uint32_t part;     // the game's part
    uint32_t item;     // its shop item
    int price;
};
enum { ARMOUR_1, ARMOUR_2, ARMOUR_3, ARMOUR_4, TYRES, GLASS,
       CALIPERS_1, CALIPERS_2, CALIPERS_3, CALIPERS_4, CALIPERS_5, CALIPERS_6,
       BIAS_1, BIAS_2, BIAS_3, BIAS_4, BIAS_5, BIAS_6,
       BIAS_7, BIAS_8, WEIGHT_1, WEIGHT_2, WEIGHT_3, WEIGHT_4,
       WEIGHT_5, GRIP_1, GRIP_2, GRIP_3, HEIGHT_1, HEIGHT_2,
       HEIGHT_3, HEIGHT_4, HEIGHT_5, HEIGHT_6, HEIGHT_7, HEIGHT_8,
       HEIGHT_9, HEIGHT_10, STIFFNESS_1, STIFFNESS_2, STIFFNESS_3, TANK_1,
       TANK_2, TANK_3, SIZE_1, SIZE_2, SIZE_3, SIZE_4,
       SIZE_5, SIZE_6, SIZE_7, WIDTH_1, WIDTH_2, WIDTH_3,
       WIDTH_4, WIDTH_5, CAMBER_1, CAMBER_2, CAMBER_3, CAMBER_4,
       CAMBER_5, CAMBER_6, CAMBER_7, TRACK_1, TRACK_2, TRACK_3,
       TRACK_4, TRACK_5, TRACK_6, STEERING_1, STEERING_2, STEERING_3,
       HANDBRAKE_1, HANDBRAKE_2, HANDBRAKE_3, GEARING_1, GEARING_2, GEARING_3,
       LAUNCH_1, LAUNCH_2, LAUNCH_3, BALANCE_1, BALANCE_2, BALANCE_3,
       POWER_1, POWER_2, POWER_3,
       FRONT_HEIGHT_1, FRONT_HEIGHT_2, FRONT_HEIGHT_3, FRONT_HEIGHT_4, FRONT_HEIGHT_5, FRONT_HEIGHT_6,
       FRONT_HEIGHT_7, FRONT_CAMBER_1, FRONT_CAMBER_2, FRONT_CAMBER_3, FRONT_CAMBER_4, FRONT_CAMBER_5,
       FRONT_TRACK_1, FRONT_TRACK_2, FRONT_TRACK_3, FRONT_TRACK_4, FRONT_TRACK_5, FRONT_SIZE_1, FRONT_SIZE_2,
       FRONT_SIZE_3, FRONT_SIZE_4, FRONT_SIZE_5, FRONT_WIDTH_1, FRONT_WIDTH_2, FRONT_WIDTH_3, FRONT_WIDTH_4,
       FRONT_WIDTH_5, REAR_HEIGHT_1, REAR_HEIGHT_2, REAR_HEIGHT_3, REAR_HEIGHT_4, REAR_HEIGHT_5,
       REAR_HEIGHT_6, REAR_HEIGHT_7, REAR_CAMBER_1, REAR_CAMBER_2, REAR_CAMBER_3, REAR_CAMBER_4,
       REAR_CAMBER_5, REAR_TRACK_1, REAR_TRACK_2, REAR_TRACK_3, REAR_TRACK_4, REAR_TRACK_5, REAR_SIZE_1,
       REAR_SIZE_2, REAR_SIZE_3, REAR_SIZE_4, REAR_SIZE_5, REAR_WIDTH_1, REAR_WIDTH_2, REAR_WIDTH_3,
       REAR_WIDTH_4, REAR_WIDTH_5, DRIFT_1, DRIFT_2, DRIFT_3, GOOD_COUNT };
constexpr Good GOODS[GOOD_COUNT] = {
    {"Armour1", "Body Armour, Stage 1", 0xCDFB47AB, HashName("workshop_armour_item_1"), 4000},
    {"Armour2", "Body Armour, Stage 2", 0xDB37E224, HashName("workshop_armour_item_2"), 8000},
    {"Armour3", "Body Armour, Stage 3", 0xF9951EE2, HashName("workshop_armour_item_3"), 14000},
    {"Armour4", "Body Armour, Stage 4", 0x06F8B9A9, HashName("workshop_armour_item_4"), 22000},
    {"BulletproofTyres", "Bulletproof Tyres", 0x814A5969, HashName("workshop_armour_item_tyres"), 6000},
    {"BulletproofGlass", "Bulletproof Glass", 0xB8F23806, 0x8E14171F, 2500},
    {"Calipers4Piston1", "4-Piston Calipers, Style 1, +20% Force", 0xFB34BC59, HashName("workshop_tuning_item_zacisk4tlok1"), 2500},
    {"Calipers4Piston2", "4-Piston Calipers, Style 2, +30% Force", 0x0EF5E3DB, HashName("workshop_tuning_item_zacisk4tlok2"), 4000},
    {"Calipers4Piston3", "4-Piston Calipers, Style 3, +40% Force", 0xFAA5BB2F, HashName("workshop_tuning_item_zacisk4tlok3"), 6000},
    {"Calipers6Piston1", "6-Piston Calipers, Style 1, +50% Force", 0xE60939AE, HashName("workshop_tuning_item_zacisk6tlok1"), 8000},
    {"Calipers6Piston2", "6-Piston Calipers, Style 2, +60% Force", 0x93E49562, HashName("workshop_tuning_item_zacisk6tlok2"), 10000},
    {"Calipers6Piston3", "6-Piston Calipers, Style 3, +70% Force", 0xC49476C1, HashName("workshop_tuning_item_zacisk6tlok3"), 12000},
    {"BrakeBalance40", "Front 40%, Rear 60%", 0xF621A912, HashName("workshop_tuning_item_rozklad40"), 1000},
    {"BrakeBalance45", "Front 45%, Rear 55%", 0x73B3A434, HashName("workshop_tuning_item_rozklad45"), 1000},
    {"BrakeBalance50", "Front 50%, Rear 50%", 0x337F59A5, HashName("workshop_tuning_item_rozklad50"), 1000},
    {"BrakeBalance55", "Front 55%, Rear 45%", 0xD5471D36, HashName("workshop_tuning_item_rozklad55"), 1000},
    {"BrakeBalance60", "Front 60%, Rear 40%", 0xCF4C59E0, HashName("workshop_tuning_item_rozklad60"), 1000},
    {"BrakeBalance65", "Front 65%, Rear 35%", 0x075449EB, HashName("workshop_tuning_item_rozklad65"), 1000},
    {"BrakeBalance70", "Front 70%, Rear 30%", 0x1890EC64, HashName("workshop_tuning_item_rozklad70"), 1000},
    {"BrakeBalance75", "Front 75%, Rear 25%", 0xE9C70ED1, HashName("workshop_tuning_item_rozklad75"), 1000},
    {"Weight5", "Weight Reduction, -5%", 0x4D055823, HashName("workshop_tuning_item_masa5"), 3000},
    {"Weight10", "Weight Reduction, -10%", 0xA3D0BA5D, HashName("workshop_tuning_item_masa10"), 6500},
    {"Weight15", "Weight Reduction, -15%", 0x0479470C, HashName("workshop_tuning_item_masa15"), 11000},
    {"Weight20", "Weight Reduction, -20%", 0xDABC7393, HashName("workshop_tuning_item_masa20"), 17000},
    {"Weight25", "Weight Reduction, -25%", 0xE7430CA0, HashName("workshop_tuning_item_masa25"), 25000},
    {"Grip1", "Sport Compound, +8% Grip", 0x46501005, HashName("workshop_tuning_item_przyczepnosc1"), 3000},
    {"Grip2", "Semi-Slick Compound, +16% Grip", 0x6AA6D8B2, HashName("workshop_tuning_item_przyczepnosc2"), 7000},
    {"Grip3", "Race Compound, +25% Grip", 0x90782454, HashName("workshop_tuning_item_przyczepnosc3"), 14000},
    {"HeightMinus3", "Ride Height -3 cm", 0x31C205C7, HashName("workshop_tuning_item_wysokoscminus3"), 1500},
    {"HeightMinus5", "Ride Height -5 cm", 0x2E337EAA, HashName("workshop_tuning_item_wysokoscminus5"), 2000},
    {"HeightMinus8", "Ride Height -8 cm", 0xB6A20F91, HashName("workshop_tuning_item_wysokoscminus8"), 3000},
    {"HeightMinus12", "Ride Height -12 cm", 0x502A439B, HashName("workshop_tuning_item_wysokoscminus12"), 4000},
    {"HeightMinus16", "Ride Height -16 cm", 0x1732D1AD, HashName("workshop_tuning_item_wysokoscminus16"), 5000},
    {"HeightMinus20", "Ride Height -20 cm", 0x8FB548DC, HashName("workshop_tuning_item_wysokoscminus20"), 6000},
    {"HeightPlus4", "Ride Height +4 cm", 0x6A52D3B9, HashName("workshop_tuning_item_wysokoscplus4"), 2000},
    {"HeightPlus8", "Ride Height +8 cm", 0x5A7A3490, HashName("workshop_tuning_item_wysokoscplus8"), 3000},
    {"HeightPlus12", "Ride Height +12 cm", 0x1AE61FFD, HashName("workshop_tuning_item_wysokoscplus12"), 4000},
    {"HeightPlus20", "Ride Height +20 cm", 0x5C912476, HashName("workshop_tuning_item_wysokoscplus20"), 6000},
    {"Stiffness1", "Sport Suspension, +15% Stiffness", 0x33680B61, HashName("workshop_tuning_item_sztywnosc1"), 2500},
    {"Stiffness2", "Firm Suspension, +30% Stiffness", 0x5D8EDFB2, HashName("workshop_tuning_item_sztywnosc2"), 5000},
    {"Stiffness3", "Race Suspension, +50% Stiffness", 0x621AE8C6, HashName("workshop_tuning_item_sztywnosc3"), 9000},
    {"NOS2", "Nitrous Tank x2", 0x80DB8940, HashName("workshop_tuning_item_nos2"), 4000},
    {"NOS3", "Nitrous Tank x3", 0x85859298, HashName("workshop_tuning_item_nos3"), 8000},
    {"NOS4", "Nitrous Tank x4", 0xF2E6ED55, HashName("workshop_tuning_item_nos4"), 14000},
    {"WheelSizeMinus5", "Wheels -5 cm", 0x2A16C4D4, HashName("workshop_tuning_item_rozmiarminus5"), 1500},
    {"WheelSizeMinus25", "Wheels -2.5 cm", 0x0E320D0B, HashName("workshop_tuning_item_rozmiarminus25"), 1000},
    {"WheelSizePlus25", "Wheels +2.5 cm", 0x5DA0AA08, HashName("workshop_tuning_item_rozmiarplus25"), 1500},
    {"WheelSizePlus5", "Wheels +5 cm", 0x391FE107, HashName("workshop_tuning_item_rozmiarplus5"), 2500},
    {"WheelSizePlus75", "Wheels +7.5 cm", 0x0F980DF8, HashName("workshop_tuning_item_rozmiarplus75"), 3500},
    {"WheelSizePlus10", "Wheels +10 cm", 0xEAC5444F, HashName("workshop_tuning_item_rozmiarplus10"), 4500},
    {"WheelSizePlus15", "Wheels +15 cm", 0x80976C8D, HashName("workshop_tuning_item_rozmiarplus15"), 6000},
    {"WheelWidthMinus3", "Wheel Width -3 cm", 0xED3E1ED2, HashName("workshop_tuning_item_szerokoscminus3"), 1000},
    {"WheelWidthPlus3", "Wheel Width +3 cm", 0x8436FB70, HashName("workshop_tuning_item_szerokoscplus3"), 1500},
    {"WheelWidthPlus6", "Wheel Width +6 cm", 0x51F996F6, HashName("workshop_tuning_item_szerokoscplus6"), 2500},
    {"WheelWidthPlus9", "Wheel Width +9 cm", 0x088A841D, HashName("workshop_tuning_item_szerokoscplus9"), 3500},
    {"WheelWidthPlus12", "Wheel Width +12 cm", 0x2646BF95, HashName("workshop_tuning_item_szerokoscplus12"), 4500},
    {"CamberMinus3", "Camber -3", 0x8B0E94B1, HashName("workshop_tuning_item_pochylenieminus3"), 1500},
    {"CamberMinus6", "Camber -6", 0x64D74843, HashName("workshop_tuning_item_pochylenieminus6"), 1500},
    {"CamberMinus12", "Camber -12", 0x434F8534, HashName("workshop_tuning_item_pochylenieminus12"), 1500},
    {"CamberMinus18", "Camber -18", 0x2FD3DE3D, HashName("workshop_tuning_item_pochylenieminus18"), 1500},
    {"CamberPlus3", "Camber +3", 0x9B50CE8F, HashName("workshop_tuning_item_pochylenieplus3"), 1500},
    {"CamberPlus6", "Camber +6", 0xAE01F3F1, HashName("workshop_tuning_item_pochylenieplus6"), 1500},
    {"CamberPlus12", "Camber +12", 0xB0B2794E, HashName("workshop_tuning_item_pochylenieplus12"), 1500},
    {"TrackWidthMinus2", "Track Width -2 cm", 0xDCB69B82, HashName("workshop_tuning_item_rozstawminus2"), 1000},
    {"TrackWidthPlus2", "Track Width +2 cm", 0xF7FDEF5A, HashName("workshop_tuning_item_rozstawplus2"), 1000},
    {"TrackWidthPlus4", "Track Width +4 cm", 0xE75B4E15, HashName("workshop_tuning_item_rozstawplus4"), 2000},
    {"TrackWidthPlus6", "Track Width +6 cm", 0xBCC77232, HashName("workshop_tuning_item_rozstawplus6"), 3000},
    {"TrackWidthPlus8", "Track Width +8 cm", 0x670046A1, HashName("workshop_tuning_item_rozstawplus8"), 4000},
    {"TrackWidthPlus10", "Track Width +10 cm", 0x38376910, HashName("workshop_tuning_item_rozstawplus10"), 5000},
    {"SteeringLock15", "Steering Lock +15%", 0x18D1A8E5, HashName("workshop_tuning_item_skret15"), 2000},
    {"SteeringLock30", "Steering Lock +30%", 0x2A7A4C36, HashName("workshop_tuning_item_skret30"), 4000},
    {"SteeringLock45", "Steering Lock +45%", 0x800B7757, HashName("workshop_tuning_item_skret45"), 7000},
    {"Handbrake50", "Handbrake, +50% Force", 0x44E89032, HashName("workshop_tuning_item_reczny50"), 1500},
    {"Handbrake100", "Handbrake, +100% Force", 0x82548B49, HashName("workshop_tuning_item_reczny100"), 3000},
    {"Handbrake200", "Handbrake, +200% Force", 0xA80CD6B9, HashName("workshop_tuning_item_reczny200"), 5000},
    {"GearsLong", "Long Gears, -10%", 0x7FD1BE0B, HashName("workshop_tuning_item_biegidlugie"), 4000},
    {"GearsShort", "Short Gears, +10%", 0x898BD17F, HashName("workshop_tuning_item_biegikrotkie"), 4000},
    {"GearsExtraShort", "Extra Short Gears, +20%", 0x9B2674B4, HashName("workshop_tuning_item_biegibardzokrotkie"), 7000},
    {"LaunchControl1", "Launch Control, -25% Wheelspin", 0x40098841, HashName("workshop_tuning_item_start1"), 3000},
    {"LaunchControl2", "Launch Control, -50% Wheelspin", 0x89CE9BCA, HashName("workshop_tuning_item_start2"), 6000},
    {"LaunchControl3", "Launch Control, -75% Wheelspin", 0xAE856537, HashName("workshop_tuning_item_start3"), 10000},
    {"GripBalanceFront", "+4% Grip to the Front", 0x6C04AE77, HashName("workshop_tuning_item_balansprzod"), 2000},
    {"GripBalanceRear1", "+3% Grip to the Rear", 0x7B524D12, HashName("workshop_tuning_item_balanstyl1"), 2000},
    {"GripBalanceRear2", "+6% Grip to the Rear", 0xE9E22A28, HashName("workshop_tuning_item_balanstyl2"), 3000},
    {"EngineMap1", "Engine Map, Stage 1", 0x0B40BE95, HashName("workshop_tuning_item_mapa1"), 6000},
    {"EngineMap2", "Engine Map, Stage 2", 0x7726165E, HashName("workshop_tuning_item_mapa2"), 13000},
    {"EngineMap3", "Engine Map, Stage 3", 0xF8FA1A08, HashName("workshop_tuning_item_mapa3"), 24000},
    // New goods go last: the number is in the label, and saves know the items.
    {"FrontHeightMinus3", "Front Ride Height -3 cm", 0x5A0338FA, HashName("workshop_tuning_item_frontheightminus3"), 1000},
    {"FrontHeightMinus5", "Front Ride Height -5 cm", 0xE0BAC66B, HashName("workshop_tuning_item_frontheightminus5"), 1200},
    {"FrontHeightMinus8", "Front Ride Height -8 cm", 0x35E8F0C6, HashName("workshop_tuning_item_frontheightminus8"), 1800},
    {"FrontHeightMinus12", "Front Ride Height -12 cm", 0x19D7BE28, HashName("workshop_tuning_item_frontheightminus12"), 2400},
    {"FrontHeightPlus4", "Front Ride Height +4 cm", 0x5E279035, HashName("workshop_tuning_item_frontheightplus4"), 1200},
    {"FrontHeightPlus8", "Front Ride Height +8 cm", 0x7B444A82, HashName("workshop_tuning_item_frontheightplus8"), 1800},
    {"FrontHeightPlus12", "Front Ride Height +12 cm", 0x502DF2EA, HashName("workshop_tuning_item_frontheightplus12"), 2400},
    {"FrontCamberMinus3", "Front Camber -3", 0x5DEBC3CF, HashName("workshop_tuning_item_frontcamberminus3"), 900},
    {"FrontCamberMinus6", "Front Camber -6", 0x4BBA9F6D, HashName("workshop_tuning_item_frontcamberminus6"), 900},
    {"FrontCamberMinus12", "Front Camber -12", 0x6ECC6590, HashName("workshop_tuning_item_frontcamberminus12"), 900},
    {"FrontCamberPlus3", "Front Camber +3", 0x75DACCA4, HashName("workshop_tuning_item_frontcamberplus3"), 900},
    {"FrontCamberPlus6", "Front Camber +6", 0x851D6B29, HashName("workshop_tuning_item_frontcamberplus6"), 900},
    {"FrontTrackMinus2", "Front Track Width -2 cm", 0x4ECB3B89, HashName("workshop_tuning_item_fronttrackminus2"), 600},
    {"FrontTrackPlus2", "Front Track Width +2 cm", 0x4B6C956F, HashName("workshop_tuning_item_fronttrackplus2"), 600},
    {"FrontTrackPlus4", "Front Track Width +4 cm", 0x84620759, HashName("workshop_tuning_item_fronttrackplus4"), 1200},
    {"FrontTrackPlus6", "Front Track Width +6 cm", 0x20BF3F39, HashName("workshop_tuning_item_fronttrackplus6"), 1800},
    {"FrontTrackPlus8", "Front Track Width +8 cm", 0x21ADC11A, HashName("workshop_tuning_item_fronttrackplus8"), 2400},
    {"FrontWheelSizeMinus5", "Front Wheels -5 cm", 0x9EE4013A, HashName("workshop_tuning_item_frontwheelsizeminus5"), 900},
    {"FrontWheelSizeMinus25", "Front Wheels -2.5 cm", 0xC357CA21, HashName("workshop_tuning_item_frontwheelsizeminus25"), 600},
    {"FrontWheelSizePlus25", "Front Wheels +2.5 cm", 0xA9E12A19, HashName("workshop_tuning_item_frontwheelsizeplus25"), 900},
    {"FrontWheelSizePlus5", "Front Wheels +5 cm", 0x0E717334, HashName("workshop_tuning_item_frontwheelsizeplus5"), 1500},
    {"FrontWheelSizePlus10", "Front Wheels +10 cm", 0xC57E6153, HashName("workshop_tuning_item_frontwheelsizeplus10"), 2700},
    {"FrontWheelWidthMinus3", "Front Wheel Width -3 cm", 0x989C98D2, HashName("workshop_tuning_item_frontwheelwidthminus3"), 600},
    {"FrontWheelWidthPlus3", "Front Wheel Width +3 cm", 0x764949CD, HashName("workshop_tuning_item_frontwheelwidthplus3"), 900},
    {"FrontWheelWidthPlus6", "Front Wheel Width +6 cm", 0x58BC89F8, HashName("workshop_tuning_item_frontwheelwidthplus6"), 1500},
    {"FrontWheelWidthPlus9", "Front Wheel Width +9 cm", 0xFE04593D, HashName("workshop_tuning_item_frontwheelwidthplus9"), 2100},
    {"FrontWheelWidthPlus12", "Front Wheel Width +12 cm", 0x4002785E, HashName("workshop_tuning_item_frontwheelwidthplus12"), 2700},
    {"RearHeightMinus3", "Rear Ride Height -3 cm", 0xE777DE43, HashName("workshop_tuning_item_rearheightminus3"), 1000},
    {"RearHeightMinus5", "Rear Ride Height -5 cm", 0xBB4905E6, HashName("workshop_tuning_item_rearheightminus5"), 1200},
    {"RearHeightMinus8", "Rear Ride Height -8 cm", 0xA8D86101, HashName("workshop_tuning_item_rearheightminus8"), 1800},
    {"RearHeightMinus12", "Rear Ride Height -12 cm", 0xB12B006A, HashName("workshop_tuning_item_rearheightminus12"), 2400},
    {"RearHeightPlus4", "Rear Ride Height +4 cm", 0x0572EC75, HashName("workshop_tuning_item_rearheightplus4"), 1200},
    {"RearHeightPlus8", "Rear Ride Height +8 cm", 0x17E3914E, HashName("workshop_tuning_item_rearheightplus8"), 1800},
    {"RearHeightPlus12", "Rear Ride Height +12 cm", 0xA4BEAC5E, HashName("workshop_tuning_item_rearheightplus12"), 2400},
    {"RearCamberMinus3", "Rear Camber -3", 0xE5A62741, HashName("workshop_tuning_item_rearcamberminus3"), 900},
    {"RearCamberMinus6", "Rear Camber -6", 0x6BF1B3DA, HashName("workshop_tuning_item_rearcamberminus6"), 900},
    {"RearCamberMinus12", "Rear Camber -12", 0xCE8DF911, HashName("workshop_tuning_item_rearcamberminus12"), 900},
    {"RearCamberPlus3", "Rear Camber +3", 0xB7A12501, HashName("workshop_tuning_item_rearcamberplus3"), 900},
    {"RearCamberPlus6", "Rear Camber +6", 0xA526000B, HashName("workshop_tuning_item_rearcamberplus6"), 900},
    {"RearTrackMinus2", "Rear Track Width -2 cm", 0x67363815, HashName("workshop_tuning_item_reartrackminus2"), 600},
    {"RearTrackPlus2", "Rear Track Width +2 cm", 0x35F6AA0C, HashName("workshop_tuning_item_reartrackplus2"), 600},
    {"RearTrackPlus4", "Rear Track Width +4 cm", 0x2B39D89E, HashName("workshop_tuning_item_reartrackplus4"), 1200},
    {"RearTrackPlus6", "Rear Track Width +6 cm", 0x8F3C1B29, HashName("workshop_tuning_item_reartrackplus6"), 1800},
    {"RearTrackPlus8", "Rear Track Width +8 cm", 0xC4DE8661, HashName("workshop_tuning_item_reartrackplus8"), 2400},
    {"RearWheelSizeMinus5", "Rear Wheels -5 cm", 0x593400DF, HashName("workshop_tuning_item_rearwheelsizeminus5"), 900},
    {"RearWheelSizeMinus25", "Rear Wheels -2.5 cm", 0x7CB747E5, HashName("workshop_tuning_item_rearwheelsizeminus25"), 600},
    {"RearWheelSizePlus25", "Rear Wheels +2.5 cm", 0x12CF46AA, HashName("workshop_tuning_item_rearwheelsizeplus25"), 900},
    {"RearWheelSizePlus5", "Rear Wheels +5 cm", 0xA6B5EE81, HashName("workshop_tuning_item_rearwheelsizeplus5"), 1500},
    {"RearWheelSizePlus10", "Rear Wheels +10 cm", 0x8C12B92F, HashName("workshop_tuning_item_rearwheelsizeplus10"), 2700},
    {"RearWheelWidthMinus3", "Rear Wheel Width -3 cm", 0xD3D199D3, HashName("workshop_tuning_item_rearwheelwidthminus3"), 600},
    {"RearWheelWidthPlus3", "Rear Wheel Width +3 cm", 0x1B70DCCF, HashName("workshop_tuning_item_rearwheelwidthplus3"), 900},
    {"RearWheelWidthPlus6", "Rear Wheel Width +6 cm", 0xB3DE6D67, HashName("workshop_tuning_item_rearwheelwidthplus6"), 1500},
    {"RearWheelWidthPlus9", "Rear Wheel Width +9 cm", 0xDEEFE3CE, HashName("workshop_tuning_item_rearwheelwidthplus9"), 2100},
    {"RearWheelWidthPlus12", "Rear Wheel Width +12 cm", 0x4DEC0388, HashName("workshop_tuning_item_rearwheelwidthplus12"), 2700},
    {"DriftSteering1", "Quick Steering", 0x9DE4BB8E, HashName("workshop_tuning_item_drift1"), 3000},
    {"DriftSteering2", "Drift Steering", 0xAFD25F69, HashName("workshop_tuning_item_drift2"), 6000},
    {"DriftSteering3", "Pro Drift Steering", 0xC27384AB, HashName("workshop_tuning_item_drift3"), 9000},
};
constexpr uint32_t GoodLabel(int good) { return HashName("workshop_armour_name") + good; }

struct Page {
    uint32_t id; // also the label of its title
    uint32_t text;
    uint32_t group;
    uint32_t slot;
    uint32_t stock; // the entry that takes the part off again
    int first, last;
    const char* title;
    const char* about;
    const char* stockTitle;
};
constexpr Page PAGES[] = {
    {HashName("menu_body_armour"), HashName("workshop_armour_body_text"), HashName("workshop_armour_body_group"), ARMOUR_SLOT,
     HashName("workshop_armour_stock_body"), ARMOUR_1, ARMOUR_4, "Body Armour",
     "Strengthens the body, chassis and engine. Stage 1 takes about 25% less damage, stage 4 at least 80% less.", "No Armour"},
    {HashName("menu_tyre_armour"), HashName("workshop_armour_tyre_text"), HashName("workshop_armour_tyre_group"), TYRE_SLOT,
     HashName("workshop_armour_stock_tyres"), TYRES, TYRES, "Bulletproof Tyres",
     "Tyres that bullets can't burst.", "Standard Tyres"},
    {HashName("workshop_armour_glass_page"), HashName("workshop_armour_glass_text"), HashName("workshop_armour_glass_group"), WINDOW_SLOT,
     HashName("workshop_armour_stock_glass"), GLASS, GLASS, "Bulletproof Glass",
     "Windows that stop bullets.", "Standard Glass"},
    {HashName("workshop_tuning_calipers_page"), HashName("workshop_tuning_calipers_text"), HashName("workshop_tuning_calipers_group"), CALIPER_SLOT,
     HashName("workshop_tuning_calipers_stock"), CALIPERS_1, CALIPERS_6, "Brakes & Calipers",
     "Bigger calipers behind the rims and stronger braking. Works best with grippy tyres.", "Stock Brakes"},
    {HashName("workshop_tuning_bias_page"), HashName("workshop_tuning_bias_text"), HashName("workshop_tuning_bias_group"), BRAKE_SLOT,
     HashName("workshop_tuning_bias_stock"), BIAS_1, BIAS_8, "Brake Balance",
     "How much of the braking goes to the front wheels. Less at the front makes the rear slide more easily.", "Stock Balance"},
    {HashName("workshop_tuning_weight_page"), HashName("workshop_tuning_weight_text"), HashName("workshop_tuning_weight_group"), WEIGHT_SLOT,
     HashName("workshop_tuning_weight_stock"), WEIGHT_1, WEIGHT_5, "Weight Reduction",
     "A lighter car pulls away and turns faster, but is easier to push around.", "Stock Weight"},
    {HashName("workshop_tuning_grip_page"), HashName("workshop_tuning_grip_text"), HashName("workshop_tuning_grip_group"), GRIP_SLOT,
     HashName("workshop_tuning_grip_stock"), GRIP_1, GRIP_3, "Tyre Grip",
     "Tyre compound: shorter braking and faster corners.", "Stock Compound"},
    {HashName("workshop_tuning_height_page"), HashName("workshop_tuning_height_text"), HashName("workshop_tuning_height_group"), SUSPENSION_SLOT,
     HashName("workshop_tuning_height_stock"), HEIGHT_1, HEIGHT_10, "Ride Height",
     "Lowering also makes the suspension stiffer. Raising keeps the stock stiffness.", "Stock Height"},
    {HashName("workshop_tuning_stiffness_page"), HashName("workshop_tuning_stiffness_text"), HashName("workshop_tuning_stiffness_group"), STIFFNESS_SLOT,
     HashName("workshop_tuning_stiffness_stock"), STIFFNESS_1, STIFFNESS_3, "Suspension Stiffness",
     "Stiffer springs and dampers: less body roll, a rougher ride on bumps.", "Stock Stiffness"},
    {HashName("workshop_tuning_tank_page"), HashName("workshop_tuning_tank_text"), HashName("workshop_tuning_tank_group"), TANK_SLOT,
     HashName("workshop_tuning_tank_stock"), TANK_1, TANK_3, "Nitrous Tank",
     "More nitrous per fill. The car needs nitrous fitted.", "Stock Tank"},
    {HashName("workshop_tuning_size_page"), HashName("workshop_tuning_size_text"), HashName("workshop_tuning_size_group"), WHEEL_SIZE_SLOT,
     HashName("workshop_tuning_size_stock"), SIZE_1, SIZE_7, "Overall Wheel Size",
     "Bigger or smaller wheels. The biggest may clip the arches.", "Stock Size"},
    {HashName("workshop_tuning_width_page"), HashName("workshop_tuning_width_text"), HashName("workshop_tuning_width_group"), WHEEL_WIDTH_SLOT,
     HashName("workshop_tuning_width_stock"), WIDTH_1, WIDTH_5, "Wheel Width",
     "How wide the wheels are. Mostly looks.", "Stock Width"},
    {HashName("workshop_tuning_camber_page"), HashName("workshop_tuning_camber_text"), HashName("workshop_tuning_camber_group"), CAMBER_SLOT,
     HashName("workshop_tuning_camber_stock"), CAMBER_1, CAMBER_7, "Wheel Camber",
     "How far the wheels lean. Mostly looks.", "Stock Camber"},
    {HashName("workshop_tuning_track_page"), HashName("workshop_tuning_track_text"), HashName("workshop_tuning_track_group"), TRACK_SLOT,
     HashName("workshop_tuning_track_stock"), TRACK_1, TRACK_6, "Track Width",
     "Wheels pushed out or tucked into the arches.", "Stock Track"},
    {HashName("workshop_tuning_steering_page"), HashName("workshop_tuning_steering_text"), HashName("workshop_tuning_steering_group"), STEERING_SLOT,
     HashName("workshop_tuning_steering_stock"), STEERING_1, STEERING_3, "Steering Lock",
     "How far the front wheels turn. Useful for drifting and tight hairpins.", "Stock Steering"},
    {HashName("workshop_tuning_handbrake_page"), HashName("workshop_tuning_handbrake_text"), HashName("workshop_tuning_handbrake_group"), HANDBRAKE_SLOT,
     HashName("workshop_tuning_handbrake_stock"), HANDBRAKE_1, HANDBRAKE_3, "Handbrake",
     "A stronger handbrake locks the rear wheels sooner and makes it easier to start a slide.", "Stock Handbrake"},
    {HashName("workshop_tuning_gearing_page"), HashName("workshop_tuning_gearing_text"), HashName("workshop_tuning_gearing_group"), GEARING_SLOT,
     HashName("workshop_tuning_gearing_stock"), GEARING_1, GEARING_3, "Gearing",
     "Short gears pull harder but run out sooner. Long gears are for fast roads.", "Stock Gears"},
    {HashName("workshop_tuning_launch_page"), HashName("workshop_tuning_launch_text"), HashName("workshop_tuning_launch_group"), LAUNCH_SLOT,
     HashName("workshop_tuning_launch_stock"), LAUNCH_1, LAUNCH_3, "Launch Control",
     "Less wheelspin when pulling away, so the car gets off the line better.", "No Launch Control"},
    {HashName("workshop_tuning_balance_page"), HashName("workshop_tuning_balance_text"), HashName("workshop_tuning_balance_group"), BALANCE_SLOT,
     HashName("workshop_tuning_balance_stock"), BALANCE_1, BALANCE_3, "Grip Balance",
     "More grip at the front makes the rear slide more easily. More at the rear is steadier.", "Stock Grip Balance"},
    {HashName("workshop_tuning_power_page"), HashName("workshop_tuning_power_text"), HashName("workshop_tuning_power_group"), POWER_SLOT,
     HashName("workshop_tuning_power_stock"), POWER_1, POWER_3, "Engine Map",
     "More power from the same engine. Works together with engine and turbo upgrades.", "Stock Map"},
    {HashName("workshop_tuning_front_height_page"), HashName("workshop_tuning_front_height_text"), HashName("workshop_tuning_front_height_group"), FRONT_HEIGHT_SLOT,
     HashName("workshop_tuning_front_height_stock"), FRONT_HEIGHT_1, FRONT_HEIGHT_7, "Front Ride Height",
     "Ride height of the front end only. Adds to Ride Height for the whole car.", "Stock Height"},
    {HashName("workshop_tuning_front_camber_page"), HashName("workshop_tuning_front_camber_text"), HashName("workshop_tuning_front_camber_group"), FRONT_CAMBER_SLOT,
     HashName("workshop_tuning_front_camber_stock"), FRONT_CAMBER_1, FRONT_CAMBER_5, "Front Wheel Camber",
     "How far the front wheels lean.", "Stock Camber"},
    {HashName("workshop_tuning_front_track_page"), HashName("workshop_tuning_front_track_text"), HashName("workshop_tuning_front_track_group"), FRONT_TRACK_SLOT,
     HashName("workshop_tuning_front_track_stock"), FRONT_TRACK_1, FRONT_TRACK_5, "Front Track Width",
     "Pushes only the front wheels out or tucks them in.", "Stock Track"},
    {HashName("workshop_tuning_front_size_page"), HashName("workshop_tuning_front_size_text"), HashName("workshop_tuning_front_size_group"), FRONT_SIZE_SLOT,
     HashName("workshop_tuning_front_size_stock"), FRONT_SIZE_1, FRONT_SIZE_5, "Front Wheel Size",
     "Bigger or smaller front wheels only.", "Stock Size"},
    {HashName("workshop_tuning_front_width_page"), HashName("workshop_tuning_front_width_text"), HashName("workshop_tuning_front_width_group"), FRONT_WIDTH_SLOT,
     HashName("workshop_tuning_front_width_stock"), FRONT_WIDTH_1, FRONT_WIDTH_5, "Front Wheel Width",
     "How wide the front wheels are.", "Stock Width"},
    {HashName("workshop_tuning_rear_height_page"), HashName("workshop_tuning_rear_height_text"), HashName("workshop_tuning_rear_height_group"), REAR_HEIGHT_SLOT,
     HashName("workshop_tuning_rear_height_stock"), REAR_HEIGHT_1, REAR_HEIGHT_7, "Rear Ride Height",
     "Ride height of the rear end only. Adds to Ride Height for the whole car.", "Stock Height"},
    {HashName("workshop_tuning_rear_camber_page"), HashName("workshop_tuning_rear_camber_text"), HashName("workshop_tuning_rear_camber_group"), REAR_CAMBER_SLOT,
     HashName("workshop_tuning_rear_camber_stock"), REAR_CAMBER_1, REAR_CAMBER_5, "Rear Wheel Camber",
     "How far the rear wheels lean.", "Stock Camber"},
    {HashName("workshop_tuning_rear_track_page"), HashName("workshop_tuning_rear_track_text"), HashName("workshop_tuning_rear_track_group"), REAR_TRACK_SLOT,
     HashName("workshop_tuning_rear_track_stock"), REAR_TRACK_1, REAR_TRACK_5, "Rear Track Width",
     "Pushes only the rear wheels out or tucks them in.", "Stock Track"},
    {HashName("workshop_tuning_rear_size_page"), HashName("workshop_tuning_rear_size_text"), HashName("workshop_tuning_rear_size_group"), REAR_SIZE_SLOT,
     HashName("workshop_tuning_rear_size_stock"), REAR_SIZE_1, REAR_SIZE_5, "Rear Wheel Size",
     "Bigger or smaller rear wheels only.", "Stock Size"},
    {HashName("workshop_tuning_rear_width_page"), HashName("workshop_tuning_rear_width_text"), HashName("workshop_tuning_rear_width_group"), REAR_WIDTH_SLOT,
     HashName("workshop_tuning_rear_width_stock"), REAR_WIDTH_1, REAR_WIDTH_5, "Rear Wheel Width",
     "How wide the rear wheels are.", "Stock Width"},
    {HashName("workshop_tuning_drift_page"), HashName("workshop_tuning_drift_text"), HashName("workshop_tuning_drift_group"), DRIFT_SLOT,
     HashName("workshop_tuning_drift_stock"), DRIFT_1, DRIFT_3, "Drift Steering",
     "Faster steering that keeps more of its lock at speed.", "Stock Steering"},
};

// NATIVE: the part's own values do it. STIFFNESS, TANK and POWER are written into the part's record. The rest goes through ViceHook.
enum Action { NATIVE, STIFFNESS, TANK, POWER, BRAKE_FORCE, BRAKE_BIAS, MASS, GRIP, STEERING, HANDBRAKE, GEARING, LAUNCH, GRIP_BALANCE, DRIFT };
struct Effect {
    int good;
    Action action;
    float value;
};
constexpr Effect EFFECTS[] = {
    {CALIPERS_1, BRAKE_FORCE, 1.20f},
    {CALIPERS_2, BRAKE_FORCE, 1.30f},
    {CALIPERS_3, BRAKE_FORCE, 1.40f},
    {CALIPERS_4, BRAKE_FORCE, 1.50f},
    {CALIPERS_5, BRAKE_FORCE, 1.60f},
    {CALIPERS_6, BRAKE_FORCE, 1.70f},
    {BIAS_1, BRAKE_BIAS, 0.40f},
    {BIAS_2, BRAKE_BIAS, 0.45f},
    {BIAS_3, BRAKE_BIAS, 0.50f},
    {BIAS_4, BRAKE_BIAS, 0.55f},
    {BIAS_5, BRAKE_BIAS, 0.60f},
    {BIAS_6, BRAKE_BIAS, 0.65f},
    {BIAS_7, BRAKE_BIAS, 0.70f},
    {BIAS_8, BRAKE_BIAS, 0.75f},
    {WEIGHT_1, MASS, 0.95f},
    {WEIGHT_2, MASS, 0.90f},
    {WEIGHT_3, MASS, 0.85f},
    {WEIGHT_4, MASS, 0.80f},
    {WEIGHT_5, MASS, 0.75f},
    {GRIP_1, GRIP, 1.08f},
    {GRIP_2, GRIP, 1.16f},
    {GRIP_3, GRIP, 1.25f},
    {HEIGHT_1, NATIVE, 0.00f},
    {HEIGHT_2, NATIVE, 0.00f},
    {HEIGHT_3, NATIVE, 0.00f},
    {HEIGHT_4, NATIVE, 0.00f},
    {HEIGHT_5, NATIVE, 0.00f},
    {HEIGHT_6, NATIVE, 0.00f},
    {HEIGHT_7, NATIVE, 0.00f},
    {HEIGHT_8, NATIVE, 0.00f},
    {HEIGHT_9, NATIVE, 0.00f},
    {HEIGHT_10, NATIVE, 0.00f},
    {STIFFNESS_1, STIFFNESS, 0.15f},
    {STIFFNESS_2, STIFFNESS, 0.30f},
    {STIFFNESS_3, STIFFNESS, 0.50f},
    {TANK_1, TANK, 1.00f},
    {TANK_2, TANK, 2.00f},
    {TANK_3, TANK, 3.00f},
    {SIZE_1, NATIVE, 0.00f},
    {SIZE_2, NATIVE, 0.00f},
    {SIZE_3, NATIVE, 0.00f},
    {SIZE_4, NATIVE, 0.00f},
    {SIZE_5, NATIVE, 0.00f},
    {SIZE_6, NATIVE, 0.00f},
    {SIZE_7, NATIVE, 0.00f},
    {WIDTH_1, NATIVE, 0.00f},
    {WIDTH_2, NATIVE, 0.00f},
    {WIDTH_3, NATIVE, 0.00f},
    {WIDTH_4, NATIVE, 0.00f},
    {WIDTH_5, NATIVE, 0.00f},
    {CAMBER_1, NATIVE, 0.00f},
    {CAMBER_2, NATIVE, 0.00f},
    {CAMBER_3, NATIVE, 0.00f},
    {CAMBER_4, NATIVE, 0.00f},
    {CAMBER_5, NATIVE, 0.00f},
    {CAMBER_6, NATIVE, 0.00f},
    {CAMBER_7, NATIVE, 0.00f},
    {TRACK_1, NATIVE, 0.00f},
    {TRACK_2, NATIVE, 0.00f},
    {TRACK_3, NATIVE, 0.00f},
    {TRACK_4, NATIVE, 0.00f},
    {TRACK_5, NATIVE, 0.00f},
    {TRACK_6, NATIVE, 0.00f},
    {STEERING_1, STEERING, 1.15f},
    {STEERING_2, STEERING, 1.30f},
    {STEERING_3, STEERING, 1.45f},
    {HANDBRAKE_1, HANDBRAKE, 1.50f},
    {HANDBRAKE_2, HANDBRAKE, 2.00f},
    {HANDBRAKE_3, HANDBRAKE, 3.00f},
    {GEARING_1, GEARING, 0.90f},
    {GEARING_2, GEARING, 1.10f},
    {GEARING_3, GEARING, 1.20f},
    {LAUNCH_1, LAUNCH, 0.75f},
    {LAUNCH_2, LAUNCH, 0.50f},
    {LAUNCH_3, LAUNCH, 0.25f},
    {BALANCE_1, GRIP_BALANCE, 0.04f},
    {BALANCE_2, GRIP_BALANCE, -0.03f},
    {BALANCE_3, GRIP_BALANCE, -0.06f},
    {POWER_1, POWER, 25.00f},
    {POWER_2, POWER, 50.00f},
    {POWER_3, POWER, 80.00f},
    {FRONT_HEIGHT_1, NATIVE, 0.00f},
    {FRONT_HEIGHT_2, NATIVE, 0.00f},
    {FRONT_HEIGHT_3, NATIVE, 0.00f},
    {FRONT_HEIGHT_4, NATIVE, 0.00f},
    {FRONT_HEIGHT_5, NATIVE, 0.00f},
    {FRONT_HEIGHT_6, NATIVE, 0.00f},
    {FRONT_HEIGHT_7, NATIVE, 0.00f},
    {FRONT_CAMBER_1, NATIVE, 0.00f},
    {FRONT_CAMBER_2, NATIVE, 0.00f},
    {FRONT_CAMBER_3, NATIVE, 0.00f},
    {FRONT_CAMBER_4, NATIVE, 0.00f},
    {FRONT_CAMBER_5, NATIVE, 0.00f},
    {FRONT_TRACK_1, NATIVE, 0.00f},
    {FRONT_TRACK_2, NATIVE, 0.00f},
    {FRONT_TRACK_3, NATIVE, 0.00f},
    {FRONT_TRACK_4, NATIVE, 0.00f},
    {FRONT_TRACK_5, NATIVE, 0.00f},
    {FRONT_SIZE_1, NATIVE, 0.00f},
    {FRONT_SIZE_2, NATIVE, 0.00f},
    {FRONT_SIZE_3, NATIVE, 0.00f},
    {FRONT_SIZE_4, NATIVE, 0.00f},
    {FRONT_SIZE_5, NATIVE, 0.00f},
    {FRONT_WIDTH_1, NATIVE, 0.00f},
    {FRONT_WIDTH_2, NATIVE, 0.00f},
    {FRONT_WIDTH_3, NATIVE, 0.00f},
    {FRONT_WIDTH_4, NATIVE, 0.00f},
    {FRONT_WIDTH_5, NATIVE, 0.00f},
    {REAR_HEIGHT_1, NATIVE, 0.00f},
    {REAR_HEIGHT_2, NATIVE, 0.00f},
    {REAR_HEIGHT_3, NATIVE, 0.00f},
    {REAR_HEIGHT_4, NATIVE, 0.00f},
    {REAR_HEIGHT_5, NATIVE, 0.00f},
    {REAR_HEIGHT_6, NATIVE, 0.00f},
    {REAR_HEIGHT_7, NATIVE, 0.00f},
    {REAR_CAMBER_1, NATIVE, 0.00f},
    {REAR_CAMBER_2, NATIVE, 0.00f},
    {REAR_CAMBER_3, NATIVE, 0.00f},
    {REAR_CAMBER_4, NATIVE, 0.00f},
    {REAR_CAMBER_5, NATIVE, 0.00f},
    {REAR_TRACK_1, NATIVE, 0.00f},
    {REAR_TRACK_2, NATIVE, 0.00f},
    {REAR_TRACK_3, NATIVE, 0.00f},
    {REAR_TRACK_4, NATIVE, 0.00f},
    {REAR_TRACK_5, NATIVE, 0.00f},
    {REAR_SIZE_1, NATIVE, 0.00f},
    {REAR_SIZE_2, NATIVE, 0.00f},
    {REAR_SIZE_3, NATIVE, 0.00f},
    {REAR_SIZE_4, NATIVE, 0.00f},
    {REAR_SIZE_5, NATIVE, 0.00f},
    {REAR_WIDTH_1, NATIVE, 0.00f},
    {REAR_WIDTH_2, NATIVE, 0.00f},
    {REAR_WIDTH_3, NATIVE, 0.00f},
    {REAR_WIDTH_4, NATIVE, 0.00f},
    {REAR_WIDTH_5, NATIVE, 0.00f},
    {DRIFT_1, DRIFT, 1.00f},
    {DRIFT_2, DRIFT, 2.00f},
    {DRIFT_3, DRIFT, 3.00f},
};
constexpr int PAGE_COUNT = sizeof(PAGES) / sizeof(PAGES[0]);

// The group that lists all of the above for a car, and the shop that sells the four engine stages.
constexpr uint32_t ARMOUR_KIT_GROUP = 0x8F2D035F;
constexpr uint32_t SUSPENSION_KIT_GROUP = 0x8B0B9C57; // cars that have it also get the brake, weight and tank parts
constexpr uint32_t KIT_GROUPS[] = {ARMOUR_KIT_GROUP, SUSPENSION_KIT_GROUP, 0x5B02F902, 0x4F461749, 0xA8C6F574, 0xD97F54B6, 0xF0723F5A, 0xA0083EE5, 0x1B9E6579};
// The same for one axle. Without them only the pages of the axles would stay empty.
constexpr uint32_t AXLE_GROUPS[] = {0xD6788034, 0x3181AD29, 0xEB04A0C5, 0x65A8C4E9, 0xA3ADBCDB, 0x6225B79D, 0x50FED869, 0x18E0D4D6, 0x92311F74, 0x64EEE84D,
                                    0xFC233131, 0xF62BD15F, 0xA295F84E, 0x304AC946, 0xE0E3A697, 0xF7113969};
constexpr uint32_t FRONT_WIDTH_GROUP = 0xE0E3A697, REAR_WIDTH_GROUP = 0xF7113969;
constexpr uint64_t WORKSHOP_BIT = 1ull << 11;

// Items ours are copied from: the unused Drive Type part (it fits every car), an engine for the name row the former
// doesn't have, the turbo for the category (a dirty engine bay marks some others as sold out) and "Stock Transmission".
constexpr uint32_t DRIVE_PART = 0x85D084F4;
constexpr uint32_t DRIVE_ITEM = 0xA374FAA5;
constexpr uint32_t ENGINE_ITEM = 0x1EE11BE3;
constexpr uint32_t TURBO_ITEM = 0xD543D54B;
constexpr uint32_t STOCK_TRANSMISSION = 0x14A41567;

constexpr uint32_t FULL_ENGINE_PAGE = 0x4F831ED0;
constexpr uint32_t PAGE_OF_PARTS = 0xF797A3D8;
constexpr uint32_t DOLLARS = 0x7C407083;

// ---- Offsets into game_scarlett_master.exe ----

constexpr uint32_t GAME_BUILD = 1794606036; // PE timestamp of 1.0.2.1
constexpr uintptr_t RVA_ADD_PART = 0xA79280;
constexpr uintptr_t RVA_PARTS_IN_GROUP = 0x4AAF800;
constexpr uintptr_t RVA_UNLOCK_ITEMS = 0x1DF7560;
constexpr uintptr_t RVA_UNLOCK_TEST = 0x6132B0;
constexpr uintptr_t RVA_UNLOCK_SET = 0xA922F90;
constexpr uintptr_t UNLOCK_SET_LOCK = 0x28;
constexpr uintptr_t RVA_FIND_UNLOCK = 0x93E950;
constexpr uintptr_t RVA_ADD_UNLOCK = 0x2B24F80; // the caller holds the lock
constexpr uintptr_t RVA_LOCK = 0x4B40;
constexpr uintptr_t RVA_UNLOCK = 0x4D9DAB0;
constexpr uintptr_t RVA_SHOP_PAGES = 0xABB8E50;
constexpr uintptr_t RVA_COST_DATABASE = 0xABB9AA8;
constexpr uintptr_t RVA_ITEM_DATABASE = 0xABB75A0;
constexpr uintptr_t RVA_STOCK_DATABASE = 0xABB81F8;
constexpr uintptr_t RVA_PART_CATALOGUE = 0xAB83EB8;
constexpr uintptr_t RVA_CATALOGUE_BASE = 0xAB83EC0;
constexpr uintptr_t RVA_MODEL_CATALOGUE = 0xA922F20;
constexpr uintptr_t RVA_RECORDS = 0x8FE66B8; // part records: values, then a hash map of id to index

struct PartDefinition {
    void* methods;
    uint32_t id;
    uint32_t slot;
    uint32_t item;
    uint8_t unknown14[0x2C];
    uint64_t shops; // one bit for each kind of shop that sells it
};
static_assert(offsetof(PartDefinition, shops) == 0x40);

struct CatalogueEntry {
    uint8_t unknown0[0x10];
    uint8_t* definition;
    uint8_t unknown18[8];
    uint32_t id;
};

struct Catalogue {
    uint8_t unknown[0x14];
    uint32_t count;
    uint32_t* offsets; // sorted by id
};

template <typename T>
struct List {
    uint32_t capacity;
    uint32_t count;
    T* items;
};

struct ItemText {
    uint32_t type;
    uint32_t* labels;
    uint16_t count;
};
struct ShopItem {
    uint32_t id;
    uint8_t unknown4[0xC];
    ItemText* texts;
    uint16_t textCount;
    uint8_t unknown1A[0x16];
};
struct Money {
    uint32_t currency;
    int amount;
};
struct Cost {
    uint8_t unknown0[0x10];
    Money* prices;
    uint16_t priceCount;
    uint8_t unknown1A[0x16];
};
struct ItemCosts {
    uint32_t id;
    uint8_t unknown4[0x14];
    Cost* costs;
    uint16_t costCount;
};
struct ItemKind {
    uint32_t id;
    uint8_t unknown4[4];
    void* category;
    uint32_t sameId;
    uint32_t categoryId;
    uint8_t unknown18[0x50];
};
struct ItemContent {
    uint32_t item;
    uint8_t unknown4[0x2C];
};
struct ItemBundle {
    uint32_t id;
    uint8_t unknown4[0x1C];
    ItemContent* contents;
    uint16_t contentCount;
    uint8_t unknown2A[0x16];
};
static_assert(sizeof(ShopItem) == 0x30 && sizeof(Cost) == 0x30 && sizeof(ItemCosts) == 0x28 && sizeof(ItemKind) == 0x68 &&
              sizeof(ItemBundle) == 0x40 && sizeof(ItemContent) == 0x30);

struct TableRows {
    uint32_t* data;
    uint16_t count;
    uint16_t capacity;
};
struct ShopTable {
    uintptr_t database;
    size_t offset;
    size_t rowSize;
};
enum { KINDS, NAMES, BUNDLES, COSTS, TABLE_COUNT = 5 };
constexpr ShopTable SHOP_TABLES[TABLE_COUNT] = {
    {RVA_ITEM_DATABASE, 0x58, 0x68}, {RVA_ITEM_DATABASE, 0x110, 0x30}, {RVA_COST_DATABASE, 0x18, 0x40},
    {RVA_COST_DATABASE, 0x30, 0x28}, {RVA_COST_DATABASE, 0x90, 0x20},
};
struct Stock {
    uint32_t shop;
    uint8_t unknown4[0x2C];
    TableRows items;
    uint8_t unknown40[0x30];
};
static_assert(sizeof(Stock) == 0x70);
constexpr size_t STOCK_ROW_SIZE = 0x18;
struct StockDatabase {
    uint8_t unknown[0x18];
    Stock* stocks;
    uint16_t count;
};

struct ShopPageItem {
    uint32_t item;
    uint32_t unknown4[5];
};
struct ShopPage {
    uint32_t id;
    uint32_t type;
    uint32_t flags;
    uint32_t text; // the label below the title, or the slot of a page that shows a group
    uint8_t unknown10[8];
    ShopPage** pages;
    uint16_t pageCount;
    uint16_t pageCapacity;
    ShopPageItem* items;
    uint16_t itemCount;
    uint16_t itemCapacity;
};
struct ShopLayout {
    uint32_t id;
    ShopPage** pages;
    uint16_t pageCount;
    uint8_t unknown12[0x16];
};
struct ShopPages {
    uint8_t unknown[0x10];
    ShopLayout* layouts;
    uint16_t count;
};
static_assert(sizeof(ShopLayout) == 0x28);

struct PartGroup {
    const uint32_t* parts;
    uint32_t count;
    uint32_t partSize;
};

using AddPartFn = void* (*)(PartDefinition* definition);
using UnlockItemsFn = uintptr_t (*)(uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d);
using UnlockTestFn = bool (*)(const void* set, uint32_t id, uint8_t flags);
using PartsInGroupFn = void* (*)(PartGroup* out, uint32_t group);

HMODULE g_module = nullptr;
uint8_t* g_game = nullptr;
size_t g_gameSize = 0;
bool g_ready = false;
std::atomic<bool> g_failed{false};
bool g_sold[GOOD_COUNT];
int g_price[GOOD_COUNT];
uint32_t g_pageParts[PAGE_COUNT][GOOD_COUNT];
uint32_t g_pagePartCount[PAGE_COUNT];
std::vector<int> g_hookIds;
std::mutex g_startLock;
bool g_started = false; // no more tries
bool g_quietTry = false; // the first try may fail, the next ones say why
std::atomic<bool> g_stopTrying{false};
AddPartFn g_origAddPart = nullptr;
UnlockItemsFn g_origUnlockItems = nullptr;
PartsInGroupFn g_origPartsInGroup = nullptr;
UnlockTestFn g_testUnlock = nullptr;
// The game's own functions for its list of unlocked items: one byte of flags for each item.
uint8_t* (*g_findUnlock)(void* set, uint32_t id) = nullptr;
uint8_t* (*g_addUnlock)(void* set, uint32_t id) = nullptr;
void (*g_lock)(void* lock) = nullptr;
void (*g_unlock)(void* lock) = nullptr;
std::vector<uint32_t> g_ownIds; // sorted, for the unlock test
bool g_lateStart = false;       // test builds: act as if the game had loaded before the mod
std::atomic<bool> g_inTime{false};

std::string PathNextToPlugin(const char* extension) {
    char path[MAX_PATH] = {};
    GetModuleFileNameA(g_module, path, MAX_PATH);
    std::string result(path);
    result.replace(result.find_last_of('.'), std::string::npos, extension);
    return result;
}

void LogLine(const char* mode, const char* fmt, ...) {
    FILE* f = nullptr;
    if (fopen_s(&f, PathNextToPlugin(".log").c_str(), mode) != 0 || !f) return;
    va_list args;
    va_start(args, fmt);
    vfprintf(f, fmt, args);
    va_end(args);
    fputc('\n', f);
    fclose(f);
}

// ---- Parts ----

template <typename T>
T* CopyArray(const T* items, size_t count) {
    T* copy = new T[count ? count : 1];
    std::copy(items, items + count, copy);
    return copy;
}

int GoodOfPart(uint32_t part) {
    for (int good = 0; good < GOOD_COUNT; good++) {
        if (GOODS[good].part == part) return good;
    }
    return -1;
}

// The game's own parts, given a shop item and marked as sold by the workshop.
void OpenPart(PartDefinition* definition) {
    int good = definition ? GoodOfPart(definition->id) : -1;
    if (good < 0) return;
    if (!definition->item) definition->item = GOODS[good].item;
    definition->shops |= WORKSHOP_BIT;
}

CatalogueEntry* FindEntry(uintptr_t rva, uint32_t id) {
    auto* catalogue = *(Catalogue**)(g_game + rva);
    auto* base = *(uint8_t**)(g_game + RVA_CATALOGUE_BASE);
    if (!catalogue || !base || !catalogue->offsets) return nullptr;
    uint32_t low = 0, high = catalogue->count;
    while (low < high) {
        uint32_t middle = low + (high - low) / 2;
        uint32_t offset = catalogue->offsets[middle];
        if (!offset) return nullptr;
        auto* entry = (CatalogueEntry*)(base + offset);
        if (entry->id == id) return entry;
        if (entry->id < id) low = middle + 1;
        else high = middle;
    }
    return nullptr;
}

// A model has a few kits, a kit has groups of parts, and both the group and the part say which shops may sell them.
// Models share the groups' definitions.
// KIT is the definition of the kit the groups are in, if any.
void AddGroups(const List<CatalogueEntry*>& groups, uint8_t* kit, std::map<uint32_t, std::vector<uint8_t*>>* found, std::vector<uint8_t*>* kits) {
    for (uint32_t i = 0; groups.items && i < groups.count; i++) {
        CatalogueEntry* group = groups.items[i];
        if (!group || !group->definition) continue;
        bool axle = std::find(std::begin(AXLE_GROUPS), std::end(AXLE_GROUPS), group->id) != std::end(AXLE_GROUPS);
        if (!axle && std::find(std::begin(KIT_GROUPS), std::end(KIT_GROUPS), group->id) == std::end(KIT_GROUPS)) continue;
        if (kit && group->id == SUSPENSION_KIT_GROUP && std::find(kits->begin(), kits->end(), kit) == kits->end()) kits->push_back(kit);
        auto& all = (*found)[group->id];
        if (std::find(all.begin(), all.end(), group->definition) == all.end()) all.push_back(group->definition);
    }
}

std::map<uint32_t, std::vector<uint8_t*>> FindGroups(std::vector<uint8_t*>* suspensionKits) {
    std::map<uint32_t, std::vector<uint8_t*>> found;
    auto* catalogue = *(Catalogue**)(g_game + RVA_MODEL_CATALOGUE);
    auto* base = *(uint8_t**)(g_game + RVA_CATALOGUE_BASE);
    if (!catalogue || !base || !catalogue->offsets) return found;
    for (uint32_t i = 0; i < catalogue->count; i++) {
        if (!catalogue->offsets[i]) continue;
        uint8_t* model = base + catalogue->offsets[i];
        auto& kits = *(List<uint8_t*>*)(model + 0x48);
        for (uint32_t j = 0; kits.items && j < kits.count; j++) {
            if (kits.items[j]) AddGroups(*(List<CatalogueEntry*>*)(kits.items[j] + 0x28), *(uint8_t**)(kits.items[j] + 0x10), &found, suspensionKits);
        }
        AddGroups(*(List<CatalogueEntry*>*)(model + 0x58), nullptr, &found, suspensionKits);
    }
    return found;
}

// Slots only a few cars have. We give them to every car with a height setting.
constexpr uint32_t ADDED_SLOTS[] = {BRAKE_SLOT, WEIGHT_SLOT, GRIP_SLOT, STIFFNESS_SLOT, TANK_SLOT, STEERING_SLOT,
                                    HANDBRAKE_SLOT, GEARING_SLOT, LAUNCH_SLOT, BALANCE_SLOT, POWER_SLOT, DRIFT_SLOT};
constexpr uint32_t AXLE_SLOTS[] = {FRONT_HEIGHT_SLOT, FRONT_CAMBER_SLOT, FRONT_TRACK_SLOT, FRONT_SIZE_SLOT, FRONT_WIDTH_SLOT, REAR_HEIGHT_SLOT, REAR_CAMBER_SLOT, REAR_TRACK_SLOT, REAR_SIZE_SLOT, REAR_WIDTH_SLOT};

// Groups and kits name the slots their parts go in, both in the same place.
template <size_t N>
void ExtendSlots(uint8_t* definition, const uint32_t (&added)[N]) {
    auto& slots = *(List<uint32_t>*)(definition + 0x10);
    std::vector<uint32_t> all(slots.items, slots.items + slots.count);
    for (uint32_t slot : added) {
        if (std::find(all.begin(), all.end(), slot) == all.end()) all.push_back(slot);
    }
    if (all.size() == slots.count) return;
    slots.items = CopyArray(all.data(), all.size());
    slots.count = slots.capacity = (uint32_t)all.size();
}

// Lists the parts of those slots.
template <size_t N>
void ExtendGroup(uint8_t* definition, const uint32_t (&added)[N]) {
    auto& parts = *(List<uint32_t>*)(definition + 0x20);
    std::vector<uint32_t> all(parts.items, parts.items + parts.count);
    for (const Page& page : PAGES) {
        if (std::find(std::begin(added), std::end(added), page.slot) == std::end(added)) continue;
        for (int good = page.first; good <= page.last; good++) {
            if (std::find(all.begin(), all.end(), GOODS[good].part) == all.end()) all.push_back(GOODS[good].part);
        }
    }
    if (all.size() == parts.count) return;
    auto* items = new uint32_t[all.size()]; // the old list is never freed, the game may be reading it
    std::copy(all.begin(), all.end(), items);
    parts.items = items;
    parts.count = parts.capacity = (uint32_t)all.size();
}

// ---- Part records: what a part changes on the car ----

struct Change {
    uint32_t field;
    uint32_t mode; // 0 sets, 1 adds, 2 adds a share
    float value;
    uint32_t unknownC[17];
};
static_assert(sizeof(Change) == 0x50);
struct Record {
    void* methods;
    uint32_t id;
    uint32_t unknownC;
    List<uint8_t*> components;
    uint8_t index[0x20]; // component type to its place in the list
};
static_assert(offsetof(Record, components) == 0x10 && offsetof(Record, index) == 0x20 && sizeof(Record) == 0x40);

constexpr uint32_t RECORD_OF_SUSPENSION = 0xC4A4D902;
constexpr uint32_t RECORD_OF_NITROUS = 0x587B20F4;
constexpr uint32_t ENGINE_FIELDS = 0x88D3A1A3; // nitrous included
constexpr uint32_t FIELD_SPRINGS = 0x8594ABE3, FIELD_DAMPERS = 0x4A8380AE, FIELD_TANK = 0x72360CA7, FIELD_POWER = 0x81B322E1;
constexpr uint32_t PART_EFFECT_SIZE = 0x18;

Record* FindRecord(uint32_t id) {
    auto* records = *(Record***)(g_game + RVA_RECORDS);
    uint32_t buckets = *(uint32_t*)(g_game + RVA_RECORDS + 0x10);
    auto* map = *(uint8_t**)(g_game + RVA_RECORDS + 0x18);
    if (!records || !map) return nullptr;
    for (uint32_t i = 0; i < buckets; i++) {
        const uint8_t* bucket = map + i * 0x90;
        for (int j = 0; j < 16; j++) {
            auto* pair = (const uint32_t*)(bucket + 0x10 + j * 8);
            if (bucket[j] < 0x80 && pair[0] == id) return records[pair[1]];
        }
    }
    return nullptr;
}

// The id of the record a part uses, 0 when it isn't the one we know.
uint32_t RecordOfPart(const CatalogueEntry* entry) {
    uint32_t count = *(const uint32_t*)((const uint8_t*)entry + 0x28);
    auto* items = *(CatalogueEntry* const* const*)((const uint8_t*)entry + 0x30);
    if (count != 1 || !items || !items[0] || !items[0]->definition) return 0;
    return *(const uint32_t*)(items[0]->definition + 0x10);
}

// Gives an empty record one component, a copy of the other record's with our changes in it.
bool FillRecord(Record* record, const Record* from, size_t entrySize, uint32_t key, const std::vector<Change>& changes) {
    if (record->components.count) return true; // filled before
    if (from->components.count != 1 || !from->components.items || !from->components.items[0]) return false;
    auto* component = new uint8_t[0x18];
    memcpy(component, from->components.items[0], 0x18);
    auto& entries = *(List<uint8_t>*)(component + 8);
    if (entries.count != 1 || !entries.items || *(uint32_t*)entries.items != key) return false;
    auto* entry = new uint8_t[entrySize];
    memcpy(entry, entries.items, entrySize);
    entries.items = entry;
    auto& list = *(List<Change>*)(entry + entrySize - 0x10);
    list.items = CopyArray(changes.data(), changes.size());
    list.count = list.capacity = (uint32_t)changes.size();
    memcpy(record->index, from->index, sizeof(record->index));
    record->components.items = new uint8_t* {component};
    record->components.capacity = 1;
    record->components.count = 1;
    return true;
}

// Changes how much power an air filter adds.
bool SetPower(Record* record, float value) {
    if (record->components.count != 1 || !record->components.items || !record->components.items[0]) return false;
    auto& entries = *(List<uint8_t>*)(record->components.items[0] + 8);
    if (entries.count != 1 || !entries.items || *(uint32_t*)entries.items != ENGINE_FIELDS) return false;
    auto& list = *(List<Change>*)(entries.items + 0x18);
    if (list.count != 1 || !list.items || list.items[0].field != FIELD_POWER || list.items[0].mode != 1) return false;
    list.items[0].value = value;
    return true;
}

// The manifolds change the power and one more thing. As steering parts they change nothing by themselves.
bool EmptyPart(uint32_t part) {
    CatalogueEntry* entry = FindEntry(RVA_PART_CATALOGUE, part);
    if (!entry) return false;
    auto& effects = *(List<CatalogueEntry*>*)((uint8_t*)entry + 0x28);
    if (!effects.items || !effects.items[0] || !effects.items[0]->definition) return false;
    Record* record = FindRecord(*(const uint32_t*)(effects.items[0]->definition + 0x10));
    if (!record || !SetPower(record, 0)) return false;
    if (*(uint32_t*)&effects > 1) *(uint32_t*)&effects = 1;
    if (effects.count > 1) effects.count = 1;
    return true;
}

bool FillRecords() {
    const Record* suspension = FindRecord(RECORD_OF_SUSPENSION);
    const Record* nitrous = FindRecord(RECORD_OF_NITROUS);
    if (!suspension || !nitrous) return false;
    bool good = true;
    for (const Effect& effect : EFFECTS) {
        if (effect.action != STIFFNESS && effect.action != TANK && effect.action != POWER) continue;
        const CatalogueEntry* entry = FindEntry(RVA_PART_CATALOGUE, GOODS[effect.good].part);
        uint32_t id = entry ? RecordOfPart(entry) : 0;
        Record* record = id ? FindRecord(id) : nullptr;
        if (!record) return false;
        // The game's own lowered springs come with twice the change on the dampers.
        if (effect.action == STIFFNESS) good &= FillRecord(record, suspension, 0x18, 8, {{FIELD_SPRINGS, 2, effect.value}, {FIELD_DAMPERS, 2, effect.value * 2}});
        else if (effect.action == POWER) good &= SetPower(record, effect.value);
        else good &= FillRecord(record, nitrous, 0x28, ENGINE_FIELDS, {{FIELD_TANK, 1, effect.value}});
    }
    for (int part : {DRIFT_1, DRIFT_2, DRIFT_3}) good &= EmptyPart(GOODS[part].part);
    return good;
}

// Changes when the game loads more models or loads them again.
uint64_t LoadedModels() {
    auto* models = *(Catalogue**)(g_game + RVA_MODEL_CATALOGUE);
    auto* parts = *(Catalogue**)(g_game + RVA_PART_CATALOGUE);
    if (!models || !models->offsets || !parts) return 0;
    uint64_t loaded = std::count_if(models->offsets, models->offsets + models->count, [](uint32_t offset) { return offset != 0; });
    return loaded ^ ((uint64_t)models << 12) ^ ((uint64_t)parts << 24);
}

const char* g_partsMissing = "";

bool OpenParts() {
    static bool done = false;
    static uint64_t seen = 0;
    uint64_t now = LoadedModels();
    if (done && now == seen) return true;
    for (const Good& good : GOODS) {
        CatalogueEntry* entry = FindEntry(RVA_PART_CATALOGUE, good.part);
        if (!entry) {
            g_partsMissing = "some of the parts";
            return done;
        }
        OpenPart((PartDefinition*)entry->definition);
    }
    std::vector<uint8_t*> suspensionKits;
    auto groups = FindGroups(&suspensionKits);
    size_t axles = std::count_if(std::begin(AXLE_GROUPS), std::end(AXLE_GROUPS), [&](uint32_t id) { return groups.count(id) != 0; });
    if (groups.size() - axles != std::size(KIT_GROUPS)) {
        g_partsMissing = "some of the kits";
        return done;
    }
    static bool filled = FillRecords();
    if (!filled && !done) LogLine("a", "The part records aren't the ones we know: stiffness, the nitrous tank or the engine map may do nothing, drift steering may add power.");
    for (uint8_t* definition : groups[SUSPENSION_KIT_GROUP]) {
        ExtendGroup(definition, ADDED_SLOTS);
        ExtendSlots(definition, ADDED_SLOTS);
    }
    for (uint8_t* definition : suspensionKits) {
        ExtendSlots(definition, ADDED_SLOTS);
        ExtendSlots(definition, AXLE_SLOTS);
    }
    // A few widths exist twice, and a car lists only one of the two.
    for (uint8_t* definition : groups[FRONT_WIDTH_GROUP]) ExtendGroup(definition, {FRONT_WIDTH_SLOT});
    for (uint8_t* definition : groups[REAR_WIDTH_GROUP]) ExtendGroup(definition, {REAR_WIDTH_SLOT});
    if (!done) LogLine("a", "Parts for one axle: %d of %d groups.", (int)axles, (int)std::size(AXLE_GROUPS));
    for (auto& [id, definitions] : groups) {
        for (uint8_t* definition : definitions) *(uint64_t*)(definition + 0x40) |= WORKSHOP_BIT;
    }
    LogLine("a", done ? "More car models are loaded, their parts are open too." : "Armour, tyres, glass and tuning are open to workshops.");
    seen = now;
    return done = true;
}

namespace swaps {
extern std::atomic<bool> g_on;
extern int g_drivePrice[DRIVE_TYPE_COUNT];
uint32_t DriveLabel(int type);
}

// ---- Shop items ----

struct OwnItem {
    uint32_t item, part;
    uint32_t originalItem, originalPart;
    uint32_t label; // 0 keeps the name of the original
    int price;      // below 0 keeps its price
    bool goods;
};

// One of the game's own items for the same place on the car. The workshop's camera goes by the item's category.
uint32_t CategoryItem(uint32_t item) {
    for (const Page& page : PAGES) {
        for (int good = page.first; good <= page.last; good++) {
            if (GOODS[good].item != item) continue;
            switch (page.slot) {
            // Not 0x2FA30D9B, the game's other brake upgrade: after a late start nothing in its category could be bought.
            case BRAKE_SLOT: return 0x7C93231C; // both axles from the side
            case SUSPENSION_SLOT: case STIFFNESS_SLOT: case FRONT_HEIGHT_SLOT: return 0x241C61F0;
            case TYRE_SLOT: case GRIP_SLOT: case WHEEL_SIZE_SLOT: case WHEEL_WIDTH_SLOT: case CAMBER_SLOT: case TRACK_SLOT:
            case STEERING_SLOT: case LAUNCH_SLOT: case BALANCE_SLOT: case DRIFT_SLOT: case CALIPER_SLOT:
            case FRONT_CAMBER_SLOT: case FRONT_TRACK_SLOT: case FRONT_SIZE_SLOT: case FRONT_WIDTH_SLOT: return 0x46A56927; // tyres
            case REAR_HEIGHT_SLOT: case REAR_CAMBER_SLOT: case REAR_TRACK_SLOT: case REAR_SIZE_SLOT: case REAR_WIDTH_SLOT: case HANDBRAKE_SLOT:
                return 0x6BDB9C85; // the exhausts' view has the rear wheel in it, the tyres' only a front one
            case ARMOUR_SLOT: case WINDOW_SLOT: case WEIGHT_SLOT: return GOODS[GLASS].item; // from the side
            default: return TURBO_ITEM;
            }
        }
    }
    return TURBO_ITEM;
}

std::vector<OwnItem> OwnItems() {
    std::vector<OwnItem> all;
    for (int good = 0; good < GOOD_COUNT; good++) all.push_back({GOODS[good].item, GOODS[good].part, DRIVE_ITEM, DRIVE_PART, GoodLabel(good), g_price[good], true});
    for (const Page& page : PAGES) all.push_back({page.stock, 0, STOCK_TRANSMISSION, 0, page.stock, 0, false});
    if (!swaps::g_on) return all;
    // An engine's name and price depend on the page it's on, see DressItems.
    for (int engine = 0; engine < swaps::ENGINE_COUNT; engine++) {
        const swaps::Family& family = swaps::FAMILIES[swaps::ENGINES[engine].family];
        for (int stage = 0; stage < 4; stage++) all.push_back({swaps::OwnItem(engine, stage), swaps::OwnPart(engine, stage), family.items[stage], family.stages[stage], 0, -1, false});
    }
    for (int type = 0; type < swaps::DRIVE_TYPE_COUNT; type++) all.push_back({swaps::DriveItem(type), swaps::DrivePart(type), DRIVE_ITEM, DRIVE_PART, swaps::DriveLabel(type), swaps::g_drivePrice[type], true});
    all.push_back({swaps::STOCK_DRIVE, 0, STOCK_TRANSMISSION, 0, swaps::STOCK_DRIVE, 0, false});
    return all;
}

TableRows* RowsOf(const ShopTable& table) {
    auto* database = *(uint8_t**)(g_game + table.database);
    auto* rows = database ? (TableRows*)(database + table.offset) : nullptr;
    return rows && rows->data ? rows : nullptr;
}

uint32_t* FindIn(const TableRows& rows, size_t rowSize, uint32_t id) {
    size_t length = rowSize / sizeof(uint32_t);
    size_t low = 0, high = rows.count;
    while (low < high) {
        size_t middle = (low + high) / 2;
        uint32_t* row = rows.data + middle * length;
        if (*row == id) return row;
        if (*row < id) low = middle + 1;
        else high = middle;
    }
    return nullptr;
}

template <typename Row>
Row* FindRow(int table, uint32_t id) {
    TableRows* rows = RowsOf(SHOP_TABLES[table]);
    return rows ? (Row*)FindIn(*rows, SHOP_TABLES[table].rowSize, id) : nullptr;
}

// Gives each of our items that isn't there yet a copy of the row its original has. Returns the items that got one.
std::vector<uint32_t> AddRows(TableRows* rows, size_t rowSize, bool names) {
    std::vector<uint32_t> items;
    if (!rows->data) return items;
    size_t length = rowSize / sizeof(uint32_t);
    std::map<uint32_t, std::vector<uint32_t>> added;
    for (const OwnItem& own : OwnItems()) {
        if (FindIn(*rows, rowSize, own.item)) continue;
        uint32_t from = names && own.goods ? ENGINE_ITEM : own.originalItem;
        const uint32_t* original = FindIn(*rows, rowSize, from);
        if (!original) continue;
        std::vector<uint32_t> row(original, original + length);
        std::replace(row.begin(), row.end(), from, own.item);
        if (own.originalPart) std::replace(row.begin(), row.end(), own.originalPart, own.part);
        added[row[0]] = row;
        items.push_back(own.item);
    }
    if (added.empty()) return items;
    size_t count = rows->count + added.size();
    if (count > 0xFFFF) {
        LogLine("a", "A shop table is full (%u rows).", (unsigned)rows->count);
        return {};
    }
    auto* data = new uint32_t[count * length];
    uint32_t* end = data;
    auto next = added.begin();
    for (size_t i = 0; i <= rows->count; i++) {
        const uint32_t* row = rows->data + i * length;
        for (; next != added.end() && (i == rows->count || next->first < *row); next++) end = std::copy(next->second.begin(), next->second.end(), end);
        if (i < rows->count) end = std::copy(row, row + length, end);
    }
    // The old rows are never freed. The game may still be reading them.
    rows->data = data;
    rows->count = rows->capacity = (uint16_t)count;
    return items;
}

bool Has(const std::vector<uint32_t>& items, uint32_t item) { return std::find(items.begin(), items.end(), item) != items.end(); }

bool ItemsMissing() {
    for (int i = 0; i < TABLE_COUNT; i++) {
        const TableRows* rows = RowsOf(SHOP_TABLES[i]);
        if (rows && (!FindIn(*rows, SHOP_TABLES[i].rowSize, GOODS[ARMOUR_1].item) || !FindIn(*rows, SHOP_TABLES[i].rowSize, GOODS[GOOD_COUNT - 1].item))) return true;
        if (rows && swaps::g_on && !FindIn(*rows, SHOP_TABLES[i].rowSize, swaps::OwnItem(0, 0))) return true;
    }
    return false;
}

// Another mod can rebuild a table after we filled it, so this runs again later and only adds what is missing.
void AddItems(const char* when) {
    static std::mutex mutex;
    std::lock_guard<std::mutex> lock(mutex);
    if (!ItemsMissing()) return;
    std::vector<uint32_t> added[TABLE_COUNT];
    for (int i = 0; i < TABLE_COUNT; i++) {
        if (TableRows* rows = RowsOf(SHOP_TABLES[i])) added[i] = AddRows(rows, SHOP_TABLES[i].rowSize, i == NAMES);
    }
    size_t stocked = 0;
    if (auto* database = *(StockDatabase**)(g_game + RVA_STOCK_DATABASE)) {
        for (uint16_t i = 0; i < database->count; i++) stocked += AddRows(&database->stocks[i].items, STOCK_ROW_SIZE, false).size();
    }
    for (const OwnItem& own : OwnItems()) {
        auto* like = own.goods ? FindRow<ItemKind>(KINDS, CategoryItem(own.item)) : nullptr;
        if (own.goods && !like) like = FindRow<ItemKind>(KINDS, TURBO_ITEM);
        if (auto* kind = Has(added[KINDS], own.item) && like ? FindRow<ItemKind>(KINDS, own.item) : nullptr) {
            kind->category = like->category;
            kind->categoryId = like->categoryId;
        }
        if (auto* item = Has(added[NAMES], own.item) ? FindRow<ShopItem>(NAMES, own.item) : nullptr) {
            item->texts = CopyArray(item->texts, item->textCount);
            for (uint16_t i = 0; i < item->textCount; i++) {
                ItemText& text = item->texts[i];
                if (!text.count) continue;
                text.labels = CopyArray(text.labels, text.count);
                if (own.label) text.labels[0] = own.label;
            }
        }
        if (auto* bundle = Has(added[BUNDLES], own.item) ? FindRow<ItemBundle>(BUNDLES, own.item) : nullptr) {
            bundle->contents = CopyArray(bundle->contents, bundle->contentCount);
            for (uint16_t i = 0; i < bundle->contentCount; i++) {
                if (bundle->contents[i].item == own.originalItem) bundle->contents[i].item = own.item;
            }
        }
        if (auto* item = FindRow<ItemCosts>(COSTS, own.item)) {
            bool fresh = Has(added[COSTS], own.item);
            if (fresh) item->costs = CopyArray(item->costs, item->costCount);
            for (uint16_t i = 0; i < item->costCount; i++) {
                Cost& cost = item->costs[i];
                if (!cost.priceCount) continue;
                if (fresh) cost.prices = CopyArray(cost.prices, cost.priceCount);
                if (own.price >= 0 && cost.prices[0].currency == DOLLARS) cost.prices[0].amount = own.price;
            }
        }
    }
    LogLine("a", "%s: items added to the shop tables: %d, %d, %d, %d, %d, stock %d.", when, (int)added[0].size(), (int)added[1].size(),
            (int)added[2].size(), (int)added[3].size(), (int)added[4].size(), (int)stocked);
}

#include "EngineSwaps.h"

// ---- Unlocks ----

// The game lists the unlocked items once, while it loads. The workshop leaves out an item that isn't in the list, so ours
// are added when the mod starts later than that. Returns how many are missing.
int AddUnlocks() {
    static bool told = false;
    auto* set = *(uint8_t**)(g_game + RVA_UNLOCK_SET);
    if (!set || !g_addUnlock) return (int)g_ownIds.size();
    g_lock(set + UNLOCK_SET_LOCK);
    const uint8_t* like = g_findUnlock(set, STOCK_TRANSMISSION);
    const uint8_t flags = like ? *like : 0;
    int added = 0, missing = 0;
    for (uint32_t id : g_ownIds) {
        if (g_findUnlock(set, id)) continue;
        uint8_t* own = flags ? g_addUnlock(set, id) : nullptr;
        if (own) *own = flags;
        own ? added++ : missing++;
    }
    g_unlock(set + UNLOCK_SET_LOCK);
    if (added) LogLine("a", "Added to the game's list of unlocked items: %d.", added);
    if (missing && flags && !told) {
        told = true;
        LogLine("a", "The game's list of unlocked items is full, %d of ours are left out. Fewer mods with shop items may help.", missing);
    }
    return missing;
}

void LogUnlocks() {
    const void* set = *(const void**)(g_game + RVA_UNLOCK_SET);
    if (!set || !g_testUnlock) return;
    auto flagsOf = [&](uint32_t id) {
        int flags = 0;
        for (int bit = 1; bit < 256; bit *= 2) flags |= g_testUnlock(set, id, (uint8_t)bit) ? bit : 0;
        return flags;
    };
    std::map<int, int> found;
    for (uint32_t id : g_ownIds) found[flagsOf(id)]++;
    char text[200];
    int length = 0;
    for (auto [flags, count] : found) {
        if (length < 160) length += snprintf(text + length, sizeof(text) - length, " %02X x%d,", flags, count);
    }
    LogLine("a", "Unlock flags the game gave our items:%s its own: %02X, %02X, %02X.", text, flagsOf(STOCK_TRANSMISSION), flagsOf(TURBO_ITEM), flagsOf(ENGINE_ITEM));
}

// ---- Workshop pages ----

// The Performance menu, in the order a player tunes a car. The game's own pages move in next to ours, so everything
// about the engine is under Engine, whoever made it. Eight menus fit on the screen without scrolling.
struct Menu {
    uint32_t id, text;
    const char* title;
    const char* about;
    std::vector<uint32_t> pages; // the ones a car or the game doesn't have are left out
};
constexpr uint32_t PAGE_OF_PAGES = 0xB9FDE434;
constexpr uint32_t GAME_INTAKE_PAGE = 0x39C8C303, GAME_TURBO_PAGE = 0x32116FF2, GAME_ENGINE_EXTRA_PAGE = 0xEB774D14, GAME_NITROUS_PAGE = 0xDDA6D9AC,
                   GAME_GEARBOX_PAGE = 0x1054B9E2, GAME_BRAKE_PAGE = 0x95ACEF42, GAME_BRAKE_PAGE_2 = 0x42EFEBCB, GAME_SUSPENSION_PAGE = 0x3BD7FF41,
                   GAME_TYRE_PAGE = 0x307BB0D0;
// The game's two menus inside Performance. Few cars have anything in them. Their pages go into ours.
constexpr uint32_t GAME_MENUS[] = {0xE9414C09, 0x160B282E};

uint32_t PageOfSlot(uint32_t slot) {
    for (const Page& page : PAGES) {
        if (page.slot == slot) return page.id;
    }
    return 0;
}

const std::vector<Menu>& Menus() {
    static const std::vector<Menu> menus = {
        {HashName("workshop_menu_engine"), HashName("workshop_menu_engine_text"), "Engine", "More power: engine stages, engine swaps, turbo and nitrous.",
         {FULL_ENGINE_PAGE, swaps::SWAP_PAGE, PageOfSlot(POWER_SLOT), GAME_TURBO_PAGE, GAME_INTAKE_PAGE, GAME_ENGINE_EXTRA_PAGE, GAME_NITROUS_PAGE, PageOfSlot(TANK_SLOT)}},
        {HashName("workshop_menu_drivetrain"), HashName("workshop_menu_drivetrain_text"), "Drivetrain", "Front, rear or all-wheel drive, gears and launch control.",
         {swaps::DRIVE_PAGE, GAME_GEARBOX_PAGE, PageOfSlot(GEARING_SLOT), PageOfSlot(LAUNCH_SLOT)}},
        {HashName("workshop_menu_brakes"), HashName("workshop_menu_brakes_text"), "Brakes", "Stop sooner, and choose which end does the work.",
         {PageOfSlot(CALIPER_SLOT), GAME_BRAKE_PAGE, GAME_BRAKE_PAGE_2, PageOfSlot(BRAKE_SLOT), PageOfSlot(HANDBRAKE_SLOT)}},
        {HashName("workshop_menu_suspension"), HashName("workshop_menu_suspension_text"), "Suspension", "Ride height for the whole car, the front or the rear, and stiffness.",
         {GAME_SUSPENSION_PAGE, PageOfSlot(SUSPENSION_SLOT), PageOfSlot(FRONT_HEIGHT_SLOT), PageOfSlot(REAR_HEIGHT_SLOT), PageOfSlot(STIFFNESS_SLOT)}},
        {HashName("workshop_menu_tyres"), HashName("workshop_menu_tyres_text"), "Wheels & Tyres", "Tyre grip, and how big and wide the wheels are.",
         {PageOfSlot(GRIP_SLOT), GAME_TYRE_PAGE, PageOfSlot(WHEEL_SIZE_SLOT), PageOfSlot(FRONT_SIZE_SLOT), PageOfSlot(REAR_SIZE_SLOT),
          PageOfSlot(WHEEL_WIDTH_SLOT), PageOfSlot(FRONT_WIDTH_SLOT), PageOfSlot(REAR_WIDTH_SLOT)}},
        {HashName("workshop_menu_stance"), HashName("workshop_menu_stance_text"), "Stance", "How the wheels sit: camber and track width, front and rear.",
         {PageOfSlot(CAMBER_SLOT), PageOfSlot(FRONT_CAMBER_SLOT), PageOfSlot(REAR_CAMBER_SLOT), PageOfSlot(TRACK_SLOT), PageOfSlot(FRONT_TRACK_SLOT), PageOfSlot(REAR_TRACK_SLOT)}},
        {HashName("workshop_menu_steering"), HashName("workshop_menu_steering_text"), "Steering & Drift", "Steering angle and speed, and which end slides first.",
         {PageOfSlot(STEERING_SLOT), PageOfSlot(DRIFT_SLOT), PageOfSlot(BALANCE_SLOT)}},
        {HashName("workshop_menu_body"), HashName("workshop_menu_body_text"), "Weight & Armour", "A lighter car, or one that takes more hits.",
         {PageOfSlot(WEIGHT_SLOT), PageOfSlot(ARMOUR_SLOT), PageOfSlot(WINDOW_SLOT), PageOfSlot(TYRE_SLOT)}},
    };
    return menus;
}

ShopPage* FindPage(const ShopPage* parent, uint32_t id) {
    for (uint16_t i = 0; i < parent->pageCount; i++) {
        if (parent->pages[i] && parent->pages[i]->id == id) return parent->pages[i];
    }
    return nullptr;
}

void SetPages(ShopPage* parent, const std::vector<ShopPage*>& pages) {
    // The old list is never freed, the game may be reading it. The count only goes up once the longer list is there.
    ShopPage** list = CopyArray(pages.data(), pages.size());
    if (pages.size() < parent->pageCount) parent->pageCount = (uint16_t)pages.size();
    parent->pages = list;
    parent->pageCount = parent->pageCapacity = (uint16_t)pages.size();
}

bool IsOwnMenu(uint32_t id) { return std::any_of(Menus().begin(), Menus().end(), [&](const Menu& menu) { return menu.id == id; }); }
bool IsOwnPage(uint32_t id) {
    if (swaps::g_on && (id == swaps::SWAP_PAGE || id == swaps::DRIVE_PAGE)) return true;
    return std::any_of(std::begin(PAGES), std::end(PAGES), [&](const Page& page) { return page.id == id; });
}

// Every page of a Performance menu, without the menus they are in.
std::vector<ShopPage*> PagesIn(const ShopPage* parent) {
    std::vector<ShopPage*> all;
    for (uint16_t i = 0; i < parent->pageCount; i++) {
        ShopPage* page = parent->pages[i];
        if (!page) continue;
        bool menu = page->type == PAGE_OF_PAGES && (IsOwnMenu(page->id) || std::find(std::begin(GAME_MENUS), std::end(GAME_MENUS), page->id) != std::end(GAME_MENUS));
        if (!menu) all.push_back(page);
        for (uint16_t j = 0; menu && j < page->pageCount; j++) {
            if (page->pages[j]) all.push_back(page->pages[j]);
        }
    }
    return all;
}

// How the game had each Performance menu, to put it back.
std::map<ShopPage*, std::vector<ShopPage*>> g_gamePages;

ShopPage* NewOwnPage(const Page& own, const ShopPage* engines) {
    auto* parts = new ShopPage{};
    parts->id = own.group;
    parts->type = PAGE_OF_PARTS;
    parts->text = own.slot;
    // Copied from Full Engine to keep its kind, flags and the entry of the stock part.
    auto* page = new ShopPage(*engines);
    page->id = own.id;
    page->text = own.text;
    page->pages = new ShopPage* {parts};
    page->pageCount = page->pageCapacity = 1;
    page->items = CopyArray(engines->items, engines->itemCount);
    page->itemCapacity = page->itemCount;
    if (page->itemCount) page->items[0].item = own.stock;
    return page;
}

void AddPages(ShopPage* performance, ShopPage* engines) {
    // Without our parts the pages would be empty. The game only takes new parts while it loads.
    bool swapsReady = swaps::g_on && engines->pages[0] && swaps::FindPart(swaps::OwnPart(0, 0));
    if (swapsReady) swaps::OpenUpgrades(engines);
    const ShopPage* first = FindPage(performance, Menus()[0].id);
    if (first && (!swapsReady || FindPage(first, swaps::SWAP_PAGE))) return;
    if (!first) g_gamePages[performance].assign(performance->pages, performance->pages + performance->pageCount);
    std::vector<ShopPage*> all = PagesIn(performance);
    auto have = [&](uint32_t id) { return std::any_of(all.begin(), all.end(), [&](const ShopPage* page) { return page->id == id; }); };
    if (swapsReady && !have(swaps::SWAP_PAGE)) all.push_back(swaps::NewSwapPage(engines));
    if (swapsReady && !have(swaps::DRIVE_PAGE)) all.push_back(swaps::NewDrivePage(engines));
    for (int i = 0; i < PAGE_COUNT; i++) {
        if (g_pagePartCount[i] && !have(PAGES[i].id)) all.push_back(NewOwnPage(PAGES[i], engines));
    }
    std::vector<ShopPage*> top;
    for (const Menu& own : Menus()) {
        std::vector<ShopPage*> pages;
        for (uint32_t id : own.pages) {
            auto page = std::find_if(all.begin(), all.end(), [&](const ShopPage* one) { return one->id == id; });
            if (page == all.end()) continue;
            pages.push_back(*page);
            all.erase(page);
        }
        if (pages.empty()) continue;
        auto* menu = new ShopPage{};
        menu->id = own.id;
        menu->type = PAGE_OF_PAGES;
        menu->text = own.text;
        SetPages(menu, pages);
        top.push_back(menu);
    }
    top.insert(top.end(), all.begin(), all.end()); // pages we don't know, another mod's too
    SetPages(performance, top);
}

// The game's menu as it was, with what other mods added since.
void DropPages(ShopPage* performance) {
    auto game = g_gamePages.find(performance);
    if (game == g_gamePages.end() || !FindPage(performance, Menus()[0].id)) return;
    std::vector<ShopPage*> pages = game->second, known = pages;
    for (ShopPage* menu : pages) {
        if (menu && menu->pages) known.insert(known.end(), menu->pages, menu->pages + menu->pageCount);
    }
    for (ShopPage* page : PagesIn(performance)) {
        if (!IsOwnPage(page->id) && std::find(known.begin(), known.end(), page) == known.end()) pages.push_back(page);
    }
    SetPages(performance, pages);
    g_gamePages.erase(game);
}

// Titles and texts of the game's own workshop pages. They tell the language the game is in.
std::vector<uint32_t> g_gameTexts;

int VisitPages(ShopPage* parent, int depth, bool add) {
    if (!parent || !parent->pages) return 0;
    for (uint16_t i = 0; add && i < parent->pageCount && g_gameTexts.size() < 200; i++) {
        const ShopPage* page = parent->pages[i];
        if (!page || IsOwnPage(page->id) || IsOwnMenu(page->id)) continue;
        for (uint32_t label : {page->id, page->text}) {
            if (label && std::find(g_gameTexts.begin(), g_gameTexts.end(), label) == g_gameTexts.end()) g_gameTexts.push_back(label);
        }
    }
    // Full Engine is in our own menu once we were here.
    const ShopPage* engineMenu = FindPage(parent, Menus()[0].id);
    const ShopPage* where = engineMenu ? engineMenu : parent;
    for (uint16_t i = 0; i < where->pageCount; i++) {
        ShopPage* page = where->pages[i];
        if (!page || page->id != FULL_ENGINE_PAGE || page->pageCount != 1 || !page->items) continue;
        if (add) {
            AddPages(parent, page);
        } else {
            DropPages(parent);
            if (swaps::g_on && page->pages[0]) swaps::CloseUpgrades(page);
        }
        return 1;
    }
    int found = 0;
    for (uint16_t i = 0; depth && i < parent->pageCount; i++) found += VisitPages(parent->pages[i], depth - 1, add);
    return found;
}

int UpdatePages(bool add) {
    auto* shops = *(ShopPages**)(g_game + RVA_SHOP_PAGES);
    if (!shops || !shops->layouts) return 0;
    int found = 0;
    for (uint16_t i = 0; i < shops->count; i++) {
        for (uint16_t j = 0; j < shops->layouts[i].pageCount; j++) found += VisitPages(shops->layouts[i].pages[j], 2, add);
    }
    return found;
}

// ---- Brakes, grip and weight of the car the player drives ----

struct Setting {
    Action action;
    uint32_t field;
    enum { SHARE, EXACT, ADD } how; // what our value is to the car's own
    float most;                     // never set more than this
    const char* name;
};
constexpr Setting SETTINGS[] = {
    {BRAKE_FORCE, VH_HANDLING_BRAKE_FORCE, Setting::SHARE, 9, "brakes"}, {BRAKE_BIAS, VH_HANDLING_BRAKE_BIAS, Setting::EXACT, 1, "front share"},
    {MASS, VH_HANDLING_MASS, Setting::SHARE, 1e6f, "mass"}, {GRIP, VH_HANDLING_GRIP, Setting::SHARE, 9, "grip"},
    {STEERING, VH_HANDLING_STEERING_LOCK, Setting::SHARE, 1.2f, "steering"}, {HANDBRAKE, VH_HANDLING_HANDBRAKE_FORCE, Setting::SHARE, 9, "handbrake"},
    {LAUNCH, VH_HANDLING_LOW_SPEED_TRACTION_LOSS, Setting::SHARE, 9, "wheelspin"}, {GRIP_BALANCE, VH_HANDLING_TRACTION_BIAS, Setting::ADD, 0.95f, "front grip"},
    // Gear 0 is reverse. No car has all of these.
    {GEARING, VH_HANDLING_GEAR_RATIO(1), Setting::SHARE, 99, "gear 1"}, {GEARING, VH_HANDLING_GEAR_RATIO(2), Setting::SHARE, 99, "gear 2"},
    {GEARING, VH_HANDLING_GEAR_RATIO(3), Setting::SHARE, 99, "gear 3"}, {GEARING, VH_HANDLING_GEAR_RATIO(4), Setting::SHARE, 99, "gear 4"},
    {GEARING, VH_HANDLING_GEAR_RATIO(5), Setting::SHARE, 99, "gear 5"}, {GEARING, VH_HANDLING_GEAR_RATIO(6), Setting::SHARE, 99, "gear 6"},
    {GEARING, VH_HANDLING_GEAR_RATIO(7), Setting::SHARE, 99, "gear 7"}, {GEARING, VH_HANDLING_GEAR_RATIO(8), Setting::SHARE, 99, "gear 8"},
    {GEARING, VH_HANDLING_GEAR_RATIO(9), Setting::SHARE, 99, "gear 9"}, {GEARING, VH_HANDLING_GEAR_RATIO(10), Setting::SHARE, 99, "gear 10"},
};
constexpr int SETTING_COUNT = sizeof(SETTINGS) / sizeof(SETTINGS[0]);
struct Tuned {
    float own[SETTING_COUNT];  // the car's value without us
    float ours[SETTING_COUNT]; // the last one we set, 0 when none
};
std::map<std::pair<uint64_t, uint64_t>, Tuned> g_tuned;

bool Near(float a, float b) { return std::abs(a - b) <= 0.0005f * std::max(1.0f, std::abs(b)); }

const Effect* g_wanted[SETTING_COUNT];

// What a value becomes with a part.
float Target(const Setting& setting, const Effect* part, float own) {
    if (!part) return own;
    float value = setting.how == Setting::EXACT ? part->value : setting.how == Setting::ADD ? own + part->value : own * part->value;
    return std::max(std::min(value, setting.most), 0.001f);
}

// ViceHook's way when it has one, else our own.
bool HandlingGet(Vehicle car, uint32_t field, float* value) { return vehicleHandlingGet(car, field, value) || tune::Get(&car, field, value); }
bool HandlingSet(Vehicle car, uint32_t field, float value) {
    float now = 0;
    return vehicleHandlingGet(car, field, &now) ? vehicleHandlingSet(car, field, value) != 0 : tune::Set(&car, field, value);
}
int g_putBack = 0; // how often the game took a value back

std::vector<uint32_t> g_carParts; // of the car read last
int g_drift = 0;                  // its drift steering, 0 when none

// Which of our parts the car has. Slow, so once a second and for a new car, more often in a workshop.
bool ReadParts(Vehicle car) {
    uint32_t parts[512];
    int count = getVehicleParts(car, parts, (int)std::size(parts));
    if (count < 0) return false;
    count = std::min(count, (int)std::size(parts));
    g_carParts.assign(parts, parts + count);
    g_drift = 0;
    for (int stage = 1; stage <= 3; stage++) {
        if (std::find(parts, parts + count, GOODS[DRIFT_1 + stage - 1].part) != parts + count) g_drift = stage;
    }
    for (int i = 0; i < SETTING_COUNT; i++) {
        g_wanted[i] = nullptr;
        for (const Effect& effect : EFFECTS) {
            if (effect.action == SETTINGS[i].action && std::find(parts, parts + count, GOODS[effect.good].part) != parts + count) g_wanted[i] = &effect;
        }
    }
    return true;
}

// Runs every frame: the game keeps putting the car's own brakes and grip back while it drives.
void HoldCar(Vehicle car) {
    if (g_tuned.size() > 200 && !g_tuned.count({car.a, car.b})) g_tuned.clear();
    Tuned& tuned = g_tuned[{car.a, car.b}];
    std::string changes;
    float gears = -1;
    for (int i = 0; i < SETTING_COUNT; i++) {
        const Setting& setting = SETTINGS[i];
        const Effect* wanted = g_wanted[i];
        float now = 0;
        if (setting.action == GEARING && (wanted || tuned.ours[i])) {
            if (gears < 0 && !HandlingGet(car, VH_HANDLING_GEAR_COUNT, &gears)) gears = 0;
            if (setting.field - VH_HANDLING_GEAR_RATIO(0) >= (uint32_t)gears) continue;
        }
        if ((!wanted && !tuned.ours[i]) || !HandlingGet(car, setting.field, &now)) continue;
        // Anything but what we set is the car's own: a new car under an old number, or the game's value back.
        if (!tuned.ours[i] || !Near(now, tuned.ours[i])) tuned.own[i] = now;
        float target = Target(setting, wanted, tuned.own[i]);
        if (!Near(now, target)) {
            if (!HandlingSet(car, setting.field, target)) continue;
            if (tuned.ours[i] && Near(target, tuned.ours[i])) {
                g_putBack++;
            } else {
                char text[80];
                snprintf(text, sizeof(text), " %s %.4g -> %.4g", setting.name, now, target);
                changes += text;
            }
        }
        tuned.ours[i] = wanted ? target : 0;
    }
    static int lines = 0;
    if (!changes.empty() && lines++ < 200) LogLine("a", "Car tuned:%s", changes.c_str());
}

// Writes how far the car went from 50 km/h to a stop, so the parts can be compared.
void MeasureBraking(Vehicle car) {
    constexpr float START = 50 / 3.6f;
    static Vehicle last;
    static float speedBefore = 0, distance = 0;
    static ULONGLONG timeBefore = 0;
    static bool running = false;
    static int lines = 0;
    ULONGLONG time = GetTickCount64();
    float speed = car.valid() ? ENTITY::GET_ENTITY_SPEED(car) : 0;
    if (car != last || !car.valid()) running = false;
    else if (speedBefore >= START && speed < START) running = true, distance = 0;
    else if (running) {
        distance += (speed + speedBefore) / 2 * (time - timeBefore) / 1000.0f;
        if (speed > speedBefore + 0.3f || distance > 120) running = false;
        else if (speed < 0.5f) {
            running = false;
            if (lines++ < 200) {
                float brakes = 0, share = 0, mass = 0, grip = 0;
                HandlingGet(car, VH_HANDLING_BRAKE_FORCE, &brakes);
                HandlingGet(car, VH_HANDLING_BRAKE_BIAS, &share);
                HandlingGet(car, VH_HANDLING_MASS, &mass);
                // The game puts its own grip back before every frame, and we ours, so ours is the one that counts.
                HandlingGet(car, VH_HANDLING_GRIP, &grip);
                for (int i = 0; i < SETTING_COUNT; i++) {
                    if (SETTINGS[i].action == GRIP && g_tuned[{car.a, car.b}].ours[i]) grip = g_tuned[{car.a, car.b}].ours[i];
                }
                LogLine("a", "Braking from 50 km/h: %.1f m (brakes %.3g, front share %.3g, mass %.4g, grip %.3g; put back %d times so far)", distance, brakes, share, mass, grip, g_putBack);
            }
        }
    }
    last = car;
    speedBefore = speed;
    timeBefore = time;
}

// Writes how long the car took from a standstill, for the engine map, the gearing and the launch control.
void MeasureStart(Vehicle car) {
    static Vehicle last;
    static ULONGLONG started = 0; // 0 when not measuring
    static bool standing = false;
    static float half = 0;
    static int lines = 0;
    ULONGLONG time = GetTickCount64();
    float speed = car.valid() ? ENTITY::GET_ENTITY_SPEED(car) * 3.6f : 0;
    if (car != last || !car.valid()) standing = false, started = 0;
    last = car;
    if (!car.valid()) return;
    if (speed < 1) {
        standing = true;
        started = 0;
        return;
    }
    if (standing) standing = false, started = time, half = 0;
    if (!started) return;
    float seconds = (time - started) / 1000.0f;
    if (!half && speed >= 50) half = seconds;
    if (seconds > 40) started = 0;
    if (speed < 100 || !started) return;
    started = 0;
    if (lines++ < 200) LogLine("a", "From standing: 50 km/h in %.2f s, 100 km/h in %.2f s.", half, seconds);
}

// Another mod can stop the calls that read a car's parts. The parts stay on the car, but brakes, grip and the like can't be set then.
void TellBlocked(bool read, ULONGLONG time) {
    static ULONGLONG since = 0;
    static bool told = false;
    if (read) since = 0;
    else if (!since) since = time;
    else if (!told && time - since > 15000) {
        told = true;
        LogLine("a", "The car's parts can't be read for 15 seconds. Another mod may have switched part handling off.");
        maze::Tell("Some tuning is paused", {"Another mod is blocking the car's parts right now.", "Restart the game. If it comes back, try without the mod you added last."});
    }
}

Vehicle DrivenCar() {
    Entity player = PLAYER::PLAYER_PED_ID();
    if (!player.valid()) return {};
    Vehicle car = PED::GET_VEHICLE_PED_IS_USING(player, FALSE);
    return car.valid() && VEHICLE::GET_PED_IN_VEHICLE_SEAT(car, -1) == player ? car : Vehicle{};
}

#include "DriftSteering.h"

// ---- The banner shown once when the mod is ready ----

constexpr const char* BANNER_TEXT = MOD_VERSION " loaded";
constexpr const char* BANNER_LINE = "Ultimate Tuning System";
constexpr float BANNER_SHAPE = 1200.0f / 220.0f; // of the picture MazeSpeedworks.png
bool g_bannerOn = true;

// Width to height of the game's window.
float WindowShape() {
    HWND window = GetForegroundWindow();
    DWORD process = 0;
    RECT r{};
    if (window && GetWindowThreadProcessId(window, &process) && process == GetCurrentProcessId() && GetClientRect(window, &r) && r.right > 0 && r.bottom > 0) return (float)r.right / r.bottom;
    return 16.0f / 9;
}

// The add-ons say by themselves when they work: Maze Engines has the engine models, Maze Wheels the rims, Maze Exhausts the exhausts.
std::string WorkingAddOns() {
    struct AddOn { const char* name; const char* question; int (*ready)(); };
    static AddOn addOns[] = {{"Engines", "MazeEnginesReady"}, {"Wheels", "MazeWheelsReady"}, {"Exhausts", "MazeExhaustsReady"}};
    HMODULE all[1024];
    DWORD size = 0;
    std::string names;
    for (AddOn& addOn : addOns) {
        if (!addOn.ready && (size || K32EnumProcessModules(GetCurrentProcess(), all, sizeof(all), &size))) {
            for (DWORD i = 0; !addOn.ready && i < std::min<DWORD>(size / sizeof(HMODULE), 1024); i++) addOn.ready = (int (*)())GetProcAddress(all[i], addOn.question);
        }
        if (addOn.ready && addOn.ready()) names += (names.empty() ? "+ " : "     + ") + std::string(addOn.name);
    }
    return names;
}

// Every frame while it returns true: slides in from the top, stays, and slides out.
bool DrawBanner(ULONGLONG time) {
    constexpr ULONGLONG SLIDE = 450, STAY = 7000;
    static ULONGLONG start = 0;
    static int picture = -1;
    if (!start) {
        start = time;
        picture = createTexture(PathNextToPlugin(".png").c_str());
        LogLine("a", "Banner: %s.", picture >= 0 ? "shown" : "shown without its picture");
    }
    ULONGLONG age = time - start;
    if (age >= STAY) return false;
    float in = std::min(1.0f, std::min(age, STAY - age) / (float)SLIDE);
    in = in * (2 - in);
    float screen = WindowShape();
    // Sizes in parts of the window's height, so it looks the same on a wide screen.
    float h = 0.07f, w = h * BANNER_SHAPE / screen, x = 0.5f - w / 2, y = -h + in * (h + 0.04f);
    if (picture >= 0) drawImage(picture, x, y, w, h, in);
    else {
        drawRect(x, y, w, h, 0x150F24E6);
        drawTextFont("Maze Speedworks", x + w * 0.21f, y + h * 0.2f, h * 0.36f, 0xFFFFFFFF, 0, 2);
    }
    const float left = x + w * 0.209f, size = h * 0.15f, row = y + h * 0.765f;
    drawTextFont(BANNER_LINE, left, y + h * 0.56f, h * 0.165f, 0xFFFFFFFF, 0, 3);
    drawTextFont(maze::T(BANNER_TEXT).c_str(), left, row, size, 0x1FE0D6FF, 0, 3);
    drawRect(x + w * 0.022f, y + h * 0.986f, w * 0.956f * (1 - age / (float)STAY), h * 0.014f, 0x1FE0D6FF); // the time it stays
    static std::string addOns;
    static ULONGLONG asked = 0;
    if (time - asked >= 500) asked = time, addOns = WorkingAddOns();
    if (!addOns.empty()) {
        // Next to the version, smaller when there isn't enough room.
        const float from = left + getTextWidthFont(BANNER_TEXT, size, 3) + w * 0.045f, room = x + w * 0.975f - from, width = getTextWidthFont(addOns.c_str(), size, 3);
        drawTextFont(addOns.c_str(), from, row, width > room ? size * room / width : size, 0xCFC4E6FF, 0, 3);
    }
    return true;
}

// The player is in the world and the picture is there, for two seconds in a row.
bool WorldReady(ULONGLONG time) {
    static ULONGLONG since = 0;
    bool ready = PLAYER::PLAYER_PED_ID().valid() && !CAM::IS_SCREEN_FADED_OUT() && !DLC::GET_IS_LOADING_SCREEN_ACTIVE();
    if (!ready) since = 0;
    else if (!since) since = time;
    return since && time - since >= 2000;
}


// ---- Updates ----
//
// At start, a thread of its own asks GitHub for the newest release (nothing else is sent). When it is newer, the player is
// asked. Only after a yes are the files downloaded, checked against GitHub's SHA-256 and put in place of the old ones.
// ViceHook runs a copy of the plugin, so the file isn't locked. The new version starts with the next game.
// [Updates] CheckAtStart=0 turns all of it off, and so does a "no" to ViceHook's own update check.

constexpr const char* EDITION = ""; // of the files in a release, so a translated copy never turns into another one
constexpr const char* ASK_TITLE = "Version %s is out";
constexpr const char* ASK_TEXT = "You have %s. Download the new one from GitHub?";
constexpr const char* ASK_KEYS = "Hold:  Enter or %s = download    Backspace or %s = not now    Delete or %s = skip this version";
constexpr const char* LOADING_TITLE = "Downloading version %s";
constexpr const char* LOADING_TEXT = "You can keep playing.";
constexpr const char* DONE_TITLE = "Version %s is ready";
constexpr const char* DONE_TEXT = "It starts working when you restart the game.";
constexpr const char* FAILED_TITLE = "The update didn't work";
constexpr const char* FAILED_TEXT = "Your current version stays. Details are in MazeSpeedworks.log.";

constexpr const wchar_t* RELEASE_PATH = L"/repos/rfg533/MazeSpeedworks/releases/latest";
constexpr const char* DOWNLOAD_PATH = "/rfg533/MazeSpeedworks/releases/download/";
constexpr size_t BIGGEST_FILE = 20 << 20;

struct UpdateFile {
    std::string name; // in the release
    std::wstring target;
    std::string sha256;
    size_t size = 0;
    std::vector<uint8_t> data;
};
enum UpdateState { UPDATE_NONE, UPDATE_OFFERED, UPDATE_LOADING, UPDATE_DONE, UPDATE_FAILED };
std::atomic<int> g_update{UPDATE_NONE};
std::atomic<bool> g_updateStop{false};
std::atomic<size_t> g_updateGot{0}, g_updateSize{0};
std::string g_updateTag; // these two are written before g_update says OFFERED, and only read after that
std::vector<UpdateFile> g_updateFiles;

bool WebGet(const wchar_t* host, const std::wstring& path, size_t most, std::vector<uint8_t>* out, std::atomic<size_t>* got) {
    out->clear();
    bool good = false;
    HINTERNET session = WinHttpOpen(L"MazeSpeedworks", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0);
    HINTERNET server = session ? WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0) : nullptr;
    HINTERNET request = server ? WinHttpOpenRequest(server, L"GET", path.c_str(), nullptr, nullptr, nullptr, WINHTTP_FLAG_SECURE) : nullptr;
    DWORD status = 0, size = sizeof(status);
    if (request) WinHttpSetTimeouts(request, 8000, 8000, 10000, 15000);
    if (request && WinHttpSendRequest(request, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(request, nullptr) &&
        WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &status, &size, nullptr) && status == 200) {
        std::vector<uint8_t> part(64 << 10);
        DWORD count = 0;
        while (!g_updateStop && WinHttpReadData(request, part.data(), (DWORD)part.size(), &count)) {
            if (!count) {
                good = true;
                break;
            }
            if (out->size() + count > most) break;
            out->insert(out->end(), part.begin(), part.begin() + count);
            if (got) *got += count;
        }
    }
    if (!good) LogLine("a", "Update: no answer from GitHub (status %u, error %u).", (unsigned)status, (unsigned)GetLastError());
    for (HINTERNET handle : {request, server, session}) if (handle) WinHttpCloseHandle(handle);
    return good;
}

// The value of the first "key": after FROM, and before END. A key inside a text has its quotes escaped, so it doesn't match.
std::string JsonValue(const std::string& json, const char* key, size_t from, size_t end, size_t* after = nullptr) {
    const std::string wanted = std::string("\"") + key + "\"";
    for (size_t at = json.find(wanted, from); at != std::string::npos && at < end; at = json.find(wanted, at + 1)) {
        size_t next = json.find_first_not_of(" \r\n\t", at + wanted.size());
        if ((at && json[at - 1] == '\\') || next == std::string::npos || json[next] != ':') continue;
        next = json.find_first_not_of(" \r\n\t", next + 1);
        if (next == std::string::npos) return {};
        size_t stop = json[next] == '"' ? json.find('"', next + 1) : json.find_first_of(",}] \r\n\t", next);
        if (stop == std::string::npos) return {};
        if (after) *after = stop;
        return json[next] == '"' ? json.substr(next + 1, stop - next - 1) : json.substr(next, stop - next);
    }
    return {};
}

// "v1.2.3" as numbers. FALSE for anything else: the tag also goes into an address.
bool ReadVersion(const std::string& text, int (&parts)[3]) {
    char rest = 0;
    const char* start = text.c_str() + (text[0] == 'v');
    return *start >= '0' && *start <= '9' && text.find_first_not_of("v.0123456789") == std::string::npos &&
           sscanf_s(start, "%5d.%5d.%5d%c", &parts[0], &parts[1], &parts[2], &rest, 1) == 3;
}

bool IsNewer(const std::string& tag, const char* current) {
    int theirs[3] = {}, ours[3] = {};
    if (!ReadVersion(tag, theirs) || !ReadVersion(current, ours)) return false;
    return std::lexicographical_compare(ours, ours + 3, theirs, theirs + 3);
}

// Fills in size and SHA-256 of each file. FALSE when the release doesn't have them all.
bool FindFiles(const std::string& json, std::vector<UpdateFile>* files) {
    size_t assets = json.find("\"assets\"");
    if (assets == std::string::npos) return false;
    for (UpdateFile& file : *files) {
        file.sha256.clear();
        for (size_t at = assets; at != std::string::npos;) {
            size_t after = std::string::npos;
            std::string name = JsonValue(json, "name", at, json.size(), &after);
            if (after == std::string::npos) break;
            at = after;
            if (name != file.name) continue;
            size_t end = std::min(json.find("\"browser_download_url\"", at), json.size());
            std::string digest = JsonValue(json, "digest", at, end);
            file.size = strtoul(JsonValue(json, "size", at, end).c_str(), nullptr, 10);
            if (digest.rfind("sha256:", 0) == 0 && digest.size() == 71 && file.size && file.size <= BIGGEST_FILE) file.sha256 = digest.substr(7);
            break;
        }
        if (file.sha256.empty()) return false;
    }
    return true;
}

std::string Sha256(const std::vector<uint8_t>& data) {
    uint8_t hash[32] = {};
    if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, (PUCHAR)data.data(), (ULONG)data.size(), hash, sizeof(hash)) != 0) return {};
    char text[65] = {};
    for (int i = 0; i < 32; i++) sprintf_s(text + i * 2, 3, "%02x", hash[i]);
    return text;
}

bool WriteFileAt(const std::wstring& path, const std::vector<uint8_t>& data) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    bool good = WriteFile(file, data.data(), (DWORD)data.size(), &written, nullptr) && written == data.size() && FlushFileBuffers(file);
    CloseHandle(file);
    return good;
}

bool Exists(const std::wstring& path) { return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES; }

bool ReadFileAt(const std::wstring& path, std::vector<uint8_t>* data) {
    data->clear();
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD size = GetFileSize(file, nullptr), got = 0;
    bool good = size <= BIGGEST_FILE;
    if (good) data->resize(size), good = ReadFile(file, data->data(), size, &got, nullptr) && got == size;
    CloseHandle(file);
    return good;
}

// All files or none. The old ones stay next to the new ones as .old. The game keeps the picture open while it runs, so a
// file like that waits as .next, and FinishUpdate puts it in place at the next start. The plugin itself never waits.
bool InstallFiles(const std::vector<UpdateFile>& files) {
    bool good = true;
    DWORD error = 0;
    std::string at;
    for (const UpdateFile& file : files) {
        if (!good) break;
        good = WriteFileAt(file.target + L".new", file.data);
        if (!good) error = GetLastError(), at = file.name;
    }
    std::vector<std::pair<std::wstring, bool>> done; // and if there was an old one
    std::vector<std::wstring> waiting;
    for (size_t i = 0; good && i < files.size(); i++) {
        const std::wstring &target = files[i].target, fresh = target + L".new", next = target + L".next";
        bool had = Exists(target);
        if (had) good = CopyFileW(target.c_str(), (target + L".old").c_str(), FALSE);
        bool placed = good && MoveFileExW(fresh.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        if (good && !placed && had && i + 1 == files.size()) {
            // VISE runs the plugin itself, not a copy. Windows doesn't replace a running file, but lets it be renamed.
            const std::wstring old = target + L".old";
            if (MoveFileExW(target.c_str(), old.c_str(), MOVEFILE_REPLACE_EXISTING)) {
                placed = MoveFileExW(fresh.c_str(), target.c_str(), MOVEFILE_WRITE_THROUGH);
                if (!placed) {
                    const DWORD why = GetLastError();
                    MoveFileExW(old.c_str(), target.c_str(), 0);
                    SetLastError(why);
                }
            }
        }
        if (placed) {
            DeleteFileW(next.c_str()); // from an update before this one
            done.push_back({target, had});
            continue;
        }
        error = GetLastError(), at = files[i].name;
        bool open = good && (error == ERROR_ACCESS_DENIED || error == ERROR_SHARING_VIOLATION || error == ERROR_USER_MAPPED_FILE);
        good = open && i + 1 < files.size() && MoveFileExW(fresh.c_str(), next.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        if (good) waiting.push_back(next), LogLine("a", "Update: %s is in use, it is put in place at the next start.", at.c_str());
    }
    if (good) return true;
    LogLine("a", "Update: couldn't write %s (error %u). The old files are put back.", at.c_str(), (unsigned)error);
    for (auto& [target, had] : done) {
        if (had) CopyFileW((target + L".old").c_str(), target.c_str(), FALSE);
        else DeleteFileW(target.c_str());
    }
    for (const std::wstring& next : waiting) DeleteFileW(next.c_str());
    for (const UpdateFile& file : files) DeleteFileW((file.target + L".new").c_str());
    return false;
}

// What this copy of the mod is made of. The names file only when VISE's copy is there.
std::vector<UpdateFile> OwnFiles() {
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(g_module, path, MAX_PATH);
    std::wstring own = path, folder = own.substr(0, own.find_last_of(L"\\/") + 1);
    std::string edition = EDITION;
    std::vector<UpdateFile> files;
#ifdef MAZE_TEST
    files.push_back({"MazeSpeedworks-1.2.0.zip", folder + L"MazeSpeedworks-update-test.zip"});
#else
    for (const wchar_t* scripts : {L"..\\scripts\\", L"scripts\\"}) {
        std::wstring names = folder + scripts + L"maze_speedworks_names.luau";
        if (Exists(names) && !maze::ViseHook((const void*)&textLabelSet)) files.push_back({"maze_speedworks_names" + edition + ".luau", names});
    }
    files.push_back({"MazeSpeedworks.png", own.substr(0, own.find_last_of(L'.')) + L".png"});
    files.push_back({"MazeSpeedworks" + edition + ".asi", own}); // last, so it never comes without the others
#endif
    return files;
}

#ifdef MAZE_TEST
constexpr const char* UPDATE_FROM = "1.0.0"; // to see the question with a release that isn't newer
#else
constexpr const char* UPDATE_FROM = MOD_VERSION;
#endif

void LookForUpdate() {
    std::vector<uint8_t> answer;
    if (!WebGet(L"api.github.com", RELEASE_PATH, 2 << 20, &answer, nullptr)) return;
    std::string json(answer.begin(), answer.end()), tag = JsonValue(json, "tag_name", 0, json.size());
    if (!IsNewer(tag, UPDATE_FROM)) {
        LogLine("a", "Update: %s is the newest release, this is " MOD_VERSION ".", tag.c_str());
        return;
    }
    char skipped[32];
    GetPrivateProfileStringA("Updates", "Skip", "", skipped, sizeof(skipped), PathNextToPlugin(".ini").c_str());
    if (tag == skipped) return LogLine("a", "Update: %s is out, but you skipped it.", skipped);
    std::vector<UpdateFile> files = OwnFiles();
    if (!FindFiles(json, &files)) return LogLine("a", "Update: %s is out, but without the files for this copy.", tag.c_str());
    LogLine("a", "Update: %s is out.", tag.c_str());
    g_updateTag = tag;
    g_updateFiles = files;
    g_update = UPDATE_OFFERED;
}

// Before anything opens the files: those that an update couldn't replace while the game ran.
void FinishUpdate(const std::vector<UpdateFile>& files) {
    for (const UpdateFile& file : files) {
        std::wstring next = file.target + L".next";
        if (!Exists(next)) continue;
        bool good = MoveFileExW(next.c_str(), file.target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        LogLine("a", "Update: %s %s.", file.name.c_str(), good ? "is in place now" : "still can't be replaced");
    }
}

bool LoadUpdate() {
    std::vector<UpdateFile> changed;
    for (UpdateFile file : g_updateFiles) {
        // What is the same already stays as it is.
        if (ReadFileAt(file.target, &file.data) && _stricmp(Sha256(file.data).c_str(), file.sha256.c_str()) == 0) {
            g_updateGot += file.size;
            continue;
        }
        std::string path = DOWNLOAD_PATH + g_updateTag + "/" + file.name; // both are plain ASCII
        if (!WebGet(L"github.com", std::wstring(path.begin(), path.end()), BIGGEST_FILE, &file.data, &g_updateGot)) return false;
        if (file.data.size() != file.size || _stricmp(Sha256(file.data).c_str(), file.sha256.c_str()) != 0) {
            LogLine("a", "Update: %s isn't the file GitHub describes. Nothing is changed.", file.name.c_str());
            return false;
        }
        changed.push_back(std::move(file));
    }
    return !g_updateStop && InstallFiles(changed);
}

// The thread keeps the plugin loaded until it ends, also when ViceHook reloads its plugins meanwhile.
DWORD WINAPI UpdateThread(void* load) {
    if (load) {
        bool good = LoadUpdate();
        LogLine("a", good ? "Update: %s is installed. It starts with the next game." : "Update: %s is not installed.", g_updateTag.c_str());
        g_update = good ? UPDATE_DONE : UPDATE_FAILED;
    } else {
        LookForUpdate();
    }
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&UpdateThread, &self);
    FreeLibraryAndExitThread(self, 0);
}

bool StartUpdateThread(bool load) {
    HMODULE self = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCWSTR)&UpdateThread, &self)) return false;
    HANDLE thread = CreateThread(nullptr, 0, UpdateThread, load ? self : nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    else FreeLibrary(self);
    return thread != nullptr;
}

// Off when the player turned it off here, or said no to ViceHook's own check.
void StartUpdateCheck() {
    std::string ini = PathNextToPlugin(".ini");
    char text[16];
    if (!GetPrivateProfileStringA("Updates", "CheckAtStart", "", text, sizeof(text), ini.c_str())) WritePrivateProfileStringA("Updates", "CheckAtStart", "1", ini.c_str());
    if (!GetPrivateProfileIntA("Updates", "CheckAtStart", 1, ini.c_str()) || updatesState() == 0) return LogLine("a", "Update: the check is off.");
    StartUpdateThread(false);
}

// The three answers and their keys. Pad buttons come to the same handler. The handler runs on the script thread.
enum { ANSWER_YES, ANSWER_LATER, ANSWER_SKIP, ANSWER_COUNT };
constexpr int ANSWER_KEYS[ANSWER_COUNT][2] = {{VK_RETURN, VK_GAMEPAD_A}, {VK_BACK, VK_GAMEPAD_B}, {VK_DELETE, VK_GAMEPAD_X}};
constexpr uint32_t ANSWER_PAD = 0x1000 | 0x2000 | 0x4000; // XINPUT_GAMEPAD_A, B and X
constexpr ULONGLONG HOLD = 800;
bool g_keyDown[ANSWER_COUNT];

void OnKey(DWORD key, WORD, BYTE, BOOL, BOOL, BOOL, BOOL isUp) {
    maze::NoteKey(key, isUp);
    for (int i = 0; i < ANSWER_COUNT; i++) {
        if ((int)key == ANSWER_KEYS[i][0] || (int)key == ANSWER_KEYS[i][1]) g_keyDown[i] = !isUp;
    }
}

// The answer whose key was held long enough, or -1. A key that was already down when the question came doesn't count.
int HeldAnswer(ULONGLONG time, bool listening, float* progress) {
    static bool fresh[ANSWER_COUNT];
    static ULONGLONG since[ANSWER_COUNT];
    int answer = -1;
    *progress = 0;
    for (int i = 0; i < ANSWER_COUNT; i++) {
        if (!listening) fresh[i] = false;
        else if (!g_keyDown[i]) fresh[i] = true;
        if (!listening || !fresh[i] || !g_keyDown[i]) {
            since[i] = 0;
            continue;
        }
        if (!since[i]) since[i] = time;
        *progress = std::max(*progress, std::min(1.0f, (time - since[i]) / (float)HOLD));
        if (time - since[i] >= HOLD) answer = i;
    }
    return answer;
}

void DrawFitted(const char* text, float middle, float y, float size, float room, uint32_t colour, int font) {
    float width = getTextWidthFont(text, size, font);
    if (width > room) size *= room / width;
    drawTextFont(text, middle, y, size, colour, 1, font);
}

#include "Panel.h"
#ifdef SPEEDWORKS_SELFTEST
#include "Selftest.h"
#endif

void DrawPanel(const char* title, const char* text, const char* keys, float progress) {
    float screen = WindowShape(), h = keys ? 0.135f : 0.1f, w = std::min(0.95f / screen, 0.95f) * (keys ? 1 : 0.62f), x = 0.5f - w / 2, y = 0.04f;
    drawRect(x, y, w, h, 0x1A0638EB);
    drawRect(x, y, w, 0.004f, 0xFF4FB4FF);
    DrawFitted(title, 0.5f, y + 0.018f, 0.03f, w * 0.94f, 0xFFFFFFFF, 2);
    DrawFitted(text, 0.5f, y + 0.058f, 0.021f, w * 0.94f, 0xE9DDF7FF, 0);
    if (keys) DrawFitted(keys, 0.5f, y + 0.097f, 0.018f, w * 0.94f, 0x62FFF2FF, 0);
    if (progress > 0) drawRect(x, y + h - 0.005f, w * std::min(progress, 1.0f), 0.005f, 0x62FFF2FF);
}

// Every frame once the player is in the world. TRUE while there is something on the screen.
bool ShowUpdate(ULONGLONG time) {
    constexpr ULONGLONG ASK_FOR = 40000, TELL_FOR = 9000;
    static int shown = UPDATE_NONE;
    static ULONGLONG start = 0;
    int state = g_update;
    if (state != shown) shown = state, start = time;
    if (state == UPDATE_NONE) return false;
    char title[128], text[192], keys[320];
    float progress = 0;
    if (state == UPDATE_OFFERED) {
        // Not while a menu has the keys.
        int answer = HeldAnswer(time, time - start > 500 && !inputOwnerTop(nullptr, 0), &progress);
        blockGameKey(VK_RETURN), blockGameKey(VK_BACK), blockGameKey(VK_DELETE);
        holdGamePad(g_module, nullptr, ANSWER_PAD);
        if (answer == ANSWER_YES) {
            g_updateGot = 0;
            size_t size = 0;
            for (const UpdateFile& file : g_updateFiles) size += file.size;
            g_updateSize = size;
            g_update = UPDATE_LOADING;
            if (!StartUpdateThread(true)) g_update = UPDATE_FAILED;
            return true;
        }
        if (answer == ANSWER_SKIP) WritePrivateProfileStringA("Updates", "Skip", g_updateTag.c_str(), PathNextToPlugin(".ini").c_str());
        if (answer >= 0 || time - start > ASK_FOR) {
            LogLine("a", answer == ANSWER_SKIP ? "Update: skipped." : "Update: not now.");
            g_update = UPDATE_NONE;
            return false;
        }
        bool playstation = getPadKind() == VH_PAD_PLAYSTATION;
        sprintf_s(title, ASK_TITLE, g_updateTag.c_str() + (g_updateTag[0] == 'v'));
        sprintf_s(text, ASK_TEXT, MOD_VERSION);
        snprintf(keys, sizeof(keys), maze::T(ASK_KEYS).c_str(), playstation ? "X" : "A", playstation ? "O" : "B", playstation ? "[]" : "X");
        DrawPanel(maze::T(title).c_str(), maze::T(text).c_str(), keys, progress);
        return true;
    }
    if (state != UPDATE_LOADING && time - start > TELL_FOR) {
        g_update = UPDATE_NONE;
        return false;
    }
    const char* format = state == UPDATE_LOADING ? LOADING_TITLE : state == UPDATE_DONE ? DONE_TITLE : FAILED_TITLE;
    snprintf(title, sizeof(title), format, g_updateTag.c_str() + (g_updateTag[0] == 'v'));
    size_t size = g_updateSize;
    if (state == UPDATE_LOADING && size) progress = (float)g_updateGot / size;
    DrawPanel(maze::T(title).c_str(), maze::T(state == UPDATE_LOADING ? LOADING_TEXT : state == UPDATE_DONE ? DONE_TEXT : FAILED_TEXT).c_str(), nullptr, progress);
    return true;
}

// ---- One guarded entry for everything that touches the game's data ----

enum Work { ITEMS_LOADING, ITEMS_IN_GAME, PARTS, PAGES_ADD, PAGES_REMOVE, NAMES_BACK, CARS, UNLOCK_OWN, UNLOCKS };

int DoWork(Work work) {
    switch (work) {
    case ITEMS_LOADING: AddItems("Loading"); return 1;
    case ITEMS_IN_GAME: AddItems("In game"); return 1;
    case PARTS: return OpenParts();
    case PAGES_ADD: return UpdatePages(true);
    case NAMES_BACK: swaps::DressItems(false); return 1;
    case CARS: swaps::ForgetGoneCars(); return 1;
    case UNLOCK_OWN: return AddUnlocks();
    case UNLOCKS: LogUnlocks(); return 1;
    default: return UpdatePages(false);
    }
}

int LateParts() {
    __try {
        return swaps::AddLateParts();
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        LogLine("a", "Unexpected data in the part catalogue, so the engines and drive types are left out.");
        return 0;
    }
}

int Guarded(Work work) {
    if (g_failed) return 0;
    __try {
        return DoWork(work);
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        g_failed = true;
        LogLine("a", "Unexpected data in step %d. The mod stops here.", (int)work);
        return 0;
    }
}

// ---- Hooks ----

void* AddPartHook(PartDefinition* definition) {
    if (g_lateStart) return g_origAddPart(definition);
    OpenPart(definition);
    void* part = g_origAddPart(definition);
    if (swaps::g_on) swaps::AddParts(definition);
    return part;
}

// The game unlocks its shop items once, while loading. Anything added later is never sold.
uintptr_t UnlockItemsHook(uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d) {
    if (!g_lateStart) {
        g_inTime = true;
        Guarded(ITEMS_LOADING);
        Guarded(PARTS);
    }
    return g_origUnlockItems(a, b, c, d);
}

void* PartsInGroupHook(PartGroup* out, uint32_t group) {
    panel::PageOpened(group);
    for (int i = 0; i < PAGE_COUNT; i++) {
        if (PAGES[i].group != group) continue;
        *out = {g_pageParts[i], g_pagePartCount[i], sizeof(uint32_t)};
        return out;
    }
    if (swaps::g_on && swaps::PartsInGroup(out, group)) return out;
    return g_origPartsInGroup(out, group);
}

bool IsJump(const uint8_t* code) { return code[0] == 0xE9 || (code[0] == 0xFF && code[1] == 0x25); }

uint8_t* FollowJumps(uint8_t* code) {
    for (int i = 0; i < 6 && IsJump(code); i++) {
        if (code[0] == 0xE9) code += 5 + *(int32_t*)(code + 1);
        else code = *(uint8_t**)(code + 6 + *(int32_t*)(code + 2));
    }
    return code;
}

// Takes a function of the game after a look at its first bytes. Another mod's jump there is fine, it leads on to the game.
template <typename T>
bool Take(uintptr_t rva, const uint8_t (&expected)[7], T* function) {
    uint8_t* code = g_game + rva;
    if (!IsJump(code) && memcmp(code, expected, sizeof(expected))) return false;
    *function = (T)code;
    return true;
}

template <typename T>
bool Hook(const char* name, uintptr_t rva, const uint8_t (&expected)[7], T detour, T* original) {
    uint8_t* target = g_game + rva;
    if (memcmp(target, expected, sizeof(expected)) != 0 && !IsJump(target)) {
        if (!g_quietTry) LogLine("a", "The %s function isn't the one we know.", name);
        return false;
    }
    int id = hookInstall(g_module, target, (void*)detour, (void**)original, nullptr, 0);
    if (id <= 0 && target[0] == 0xE9) {
        // VISE's stand-in for ViceHook goes in front of another mod's jump only when it's told the bytes there.
        uint8_t there[8];
        memcpy(there, target, sizeof(there));
        id = hookInstall(g_module, target, (void*)detour, (void**)original, there, sizeof(there));
    }
    if (id <= 0) {
        // ViceHook allows one plugin per function. The engine mod is there first, so go in front of its function.
        uint8_t* next = FollowJumps(target);
        if (next != target) id = hookInstall(g_module, next, (void*)detour, (void**)original, nullptr, 0);
        if (id > 0) LogLine("a", "The %s function is shared with another mod.", name);
    }
    if (id <= 0 && maze::Share(target, (void*)detour, (void**)original)) {
        LogLine("a", "The %s function is shared with another mod, by a jump of our own.", name);
        return true;
    }
    if (id <= 0) {
        if (!g_quietTry) LogLine("a", "Couldn't hook the %s function.", name);
        return false;
    }
    g_hookIds.push_back(id);
    return true;
}

// The game puts a driven car's own mass back every frame, so it is given ours there. Once, when a car shows that ViceHook can't.
tune::SetMassFn g_origSetMass = nullptr;
void __fastcall SetMassHook(uint8_t* body, float mass) { g_origSetMass(body, tune::MassFor(body, mass)); }
void TuneOurselves(Vehicle car) {
    static bool asked = false;
    float brakes = 0;
    if (asked || !car.valid()) return;
    asked = true;
    if (vehicleHandlingGet(car, VH_HANDLING_BRAKE_FORCE, &brakes)) return;
    if (!tune::Begin(g_game, g_gameSize)) {
        LogLine("a", "This ViceHook can't tune cars and the mod can't either: brakes, grip, weight, steering and gearing stay as they are.");
        return;
    }
    const bool held = Hook("mass", tune::RVA_SET_MASS, {0xC5, 0xFA, 0x11, 0x49, 0x4C, 0xE9, 0x06}, SetMassHook, &g_origSetMass);
    float mass = 0, grip = 0;
    HandlingGet(car, VH_HANDLING_BRAKE_FORCE, &brakes), HandlingGet(car, VH_HANDLING_MASS, &mass), HandlingGet(car, VH_HANDLING_GRIP, &grip);
    LogLine("a", "This ViceHook can't tune cars, so the mod does it itself. This one: brakes %.3g, mass %.4g, grip %.3g. Mass %s.", brakes, mass, grip, held ? "held" : "not held");
}

void RemoveHooks() {
    maze::Unshare();
    for (int id : g_hookIds) hookRemove(id);
    g_hookIds.clear();
}

void RestoreAll() {
    maze::LetGo();
    g_stopTrying = true;
    g_updateStop = true;
    Guarded(PAGES_REMOVE);
    if (swaps::g_on) Guarded(NAMES_BACK);
    RemoveHooks();
}

// ---- Setup ----

// [Shop] and [Prices] of the engines and drive types. Prices set in the original mod's file are taken over once.
void LoadSwapSettings(const std::string& ini) {
    std::string old = ini;
    old.replace(old.find_last_of("\\/") + 1, std::string::npos, "EngineDrivetrainSwaps.ini");
    auto load = [&](const std::string& key, const char* oldKey, int price, bool* sold, int* cost) {
        char text[16];
        if (!GetPrivateProfileStringA("Shop", key.c_str(), "", text, sizeof(text), ini.c_str()))
            WritePrivateProfileStringA("Shop", key.c_str(), GetPrivateProfileIntA("Shop", oldKey, 1, old.c_str()) ? "1" : "0", ini.c_str());
        if (!GetPrivateProfileStringA("Prices", key.c_str(), "", text, sizeof(text), ini.c_str()))
            WritePrivateProfileStringA("Prices", key.c_str(), std::to_string((int)GetPrivateProfileIntA("Prices", oldKey, price, old.c_str())).c_str(), ini.c_str());
        *sold = GetPrivateProfileIntA("Shop", key.c_str(), 1, ini.c_str()) != 0;
        *cost = std::clamp((int)GetPrivateProfileIntA("Prices", key.c_str(), price, ini.c_str()), 0, 10000000);
    };
    for (int engine = 0; engine < swaps::ENGINE_COUNT; engine++) {
        const swaps::Engine& own = swaps::ENGINES[engine];
        load(std::string("Engine") + own.name, own.name, own.price, &swaps::g_sold[engine], &swaps::g_price[engine]);
    }
    for (int type = 0; type < swaps::DRIVE_TYPE_COUNT; type++) {
        const swaps::DriveType& own = swaps::DRIVE_TYPES[type];
        load(own.name, own.name, own.price, &swaps::g_driveSold[type], &swaps::g_drivePrice[type]);
    }
}

void LoadSettings() {
    std::string ini = PathNextToPlugin(".ini");
    if (GetFileAttributesA(ini.c_str()) == INVALID_FILE_ATTRIBUTES) {
        FILE* f = nullptr;
        if (fopen_s(&f, ini.c_str(), "w") == 0 && f) {
            fputs("; Maze Speedworks. Restart the game after a change.\n; [Shop]: 1 is for sale, 0 is hidden. [Prices]: in dollars.\n[Shop]\n", f);
            for (const Good& good : GOODS) fprintf(f, "%s=1\n", good.key);
            fputs("\n[Prices]\n", f);
            for (const Good& good : GOODS) fprintf(f, "%s=%d\n", good.key, good.price);
            fclose(f);
        }
    }
    // A file from an older version gets the goods it doesn't have yet.
    for (const Good& good : GOODS) {
        char text[16];
        if (!GetPrivateProfileStringA("Shop", good.key, "", text, sizeof(text), ini.c_str())) WritePrivateProfileStringA("Shop", good.key, "1", ini.c_str());
        if (!GetPrivateProfileStringA("Prices", good.key, "", text, sizeof(text), ini.c_str())) WritePrivateProfileStringA("Prices", good.key, std::to_string(good.price).c_str(), ini.c_str());
    }
    for (int good = 0; good < GOOD_COUNT; good++) {
        g_sold[good] = GetPrivateProfileIntA("Shop", GOODS[good].key, 1, ini.c_str()) != 0;
        g_price[good] = std::clamp((int)GetPrivateProfileIntA("Prices", GOODS[good].key, GOODS[good].price, ini.c_str()), 0, 10000000);
    }
    LoadSwapSettings(ini);
    char notice[16];
    // [Notice] ShowAtStart=0 hides the banner.
    if (!GetPrivateProfileStringA("Notice", "ShowAtStart", "", notice, sizeof(notice), ini.c_str())) WritePrivateProfileStringA("Notice", "ShowAtStart", "1", ini.c_str());
    g_bannerOn = GetPrivateProfileIntA("Notice", "ShowAtStart", 1, ini.c_str()) != 0;
    // [Panel] Show=0 hides what a part does in the workshop.
    if (!GetPrivateProfileStringA("Panel", "Show", "", notice, sizeof(notice), ini.c_str())) WritePrivateProfileStringA("Panel", "Show", "1", ini.c_str());
    panel::g_on = GetPrivateProfileIntA("Panel", "Show", 1, ini.c_str()) != 0;
    // [DriftSteering]: in percent. Speed is how fast the wheels turn, HighSpeedLock how much of the lock stays at speed.
    for (auto [key, value] : {std::pair{"Speed", &drift::g_speed}, {"HighSpeedLock", &drift::g_lock}}) {
        if (!GetPrivateProfileStringA("DriftSteering", key, "", notice, sizeof(notice), ini.c_str())) WritePrivateProfileStringA("DriftSteering", key, "100", ini.c_str());
        *value = std::clamp((int)GetPrivateProfileIntA("DriftSteering", key, 100, ini.c_str()), 25, 300) / 100.0f;
    }
    for (int i = 0; i < PAGE_COUNT; i++) {
        g_pagePartCount[i] = 0;
        for (int good = PAGES[i].first; good <= PAGES[i].last; good++) {
            if (g_sold[good]) g_pageParts[i][g_pagePartCount[i]++] = GOODS[good].part;
        }
    }
}

// The workshop lists go last, so nothing is sold if the engines can't work.
bool HookSwaps() {
    if (swaps::OriginalInstalled()) {
        LogLine("a", "Engine n' Drivetrain Swaps is installed too, so its engines and drive types are used instead of ours. Remove it to get ours.");
        return false;
    }
    size_t before = g_hookIds.size(), shared = maze::g_shared.size();
    if (Hook("car parts", swaps::RVA_APPLY_PARTS, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41}, swaps::ApplyPartsHook, &swaps::g_origApplyParts) &&
        Hook("car sound", swaps::RVA_PICK_CAR_SOUND, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x30}, swaps::PickCarSoundHook, &swaps::g_origPickCarSound) &&
        Hook("car sound update", swaps::RVA_CAR_SOUND_UPDATE, {0x56, 0x57, 0x53, 0xB8, 0x80, 0x10, 0x00}, swaps::CarSoundUpdateHook, &swaps::g_origCarSoundUpdate) &&
        Hook("part tags", swaps::RVA_PART_TAGS, {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56}, swaps::PartTagsHook, &swaps::g_origPartTags) &&
        Hook("parts list", swaps::RVA_PARTS_IN_SLOT, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41}, swaps::PartsInSlotHook, &swaps::g_origPartsInSlot) &&
        Hook("shop parts list", swaps::RVA_PARTS_IN_SLOT_BY_SHOP, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83}, swaps::PartsInSlotByShopHook, &swaps::g_origPartsInSlotByShop)) return true;
    maze::Unshare(shared);
    for (; g_hookIds.size() > before; g_hookIds.pop_back()) hookRemove(g_hookIds.back());
    if (!g_quietTry) LogLine("a", "Engine Swap and Drive Type are off. The rest of the mod works without them.");
    return false;
}

// False when it's worth another try. VISE has a ViceHook.dll of its own, which gives no game image and makes no hooks
// while it calls ViceHookOnLoad. Both work once the mod's script runs.
bool Start() {
    g_game = (uint8_t*)getGameImage(&g_gameSize);
    uint32_t build = getGameVersion();
    if (!g_game || !build) return false;
    if (build != GAME_BUILD) {
        LogLine("a", "This game build isn't supported: %u, the mod is made for %u. The mod is off.", build, GAME_BUILD);
        return true;
    }
    if (!maze::OnlyOne("MazeSpeedworks")) {
        LogLine("a", "Another copy of Maze Speedworks runs already, so this one is off. Keep only one, in mods or in plugins.");
        return true;
    }
    LoadSettings();
#ifdef LATE_TEST
    int test = GetPrivateProfileIntA("Test", "LateStart", 0, PathNextToPlugin(".ini").c_str());
    if (test == 2 && g_quietTry) {
        LogLine("a", "TEST: the first try is refused, as with VISE's own ViceHook.");
        return false;
    }
    g_lateStart = test == 1;
    if (g_lateStart) LogLine("a", "TEST: acting as if the game had loaded before the mod.");
#endif
    swaps::g_on = HookSwaps();
    // Refused now doesn't mean refused later.
    if (!swaps::g_on && g_quietTry && !swaps::OriginalInstalled()) return false;
    g_ready = Hook("part catalogue", RVA_ADD_PART, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53}, AddPartHook, &g_origAddPart) &&
              Hook("item unlocks", RVA_UNLOCK_ITEMS, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41}, UnlockItemsHook, &g_origUnlockItems) &&
              Hook("part groups", RVA_PARTS_IN_GROUP, {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x4C}, PartsInGroupHook, &g_origPartsInGroup);
    if (!g_ready) {
        swaps::g_on = false;
        RemoveHooks();
    }
    if (g_ready) {
        for (const OwnItem& own : OwnItems()) g_ownIds.push_back(own.item);
        std::sort(g_ownIds.begin(), g_ownIds.end());
        // Only called, for the log. It isn't hooked: ExtendedShops hooks it, and there is room for one mod.
        if (!Take(RVA_UNLOCK_TEST, {0x53, 0x48, 0x83, 0xEC, 0x20, 0x83, 0x79}, &g_testUnlock)) g_testUnlock = nullptr;
        if (!Take(RVA_FIND_UNLOCK, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20}, &g_findUnlock) || !Take(RVA_LOCK, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55}, &g_lock) ||
            !Take(RVA_UNLOCK, {0x48, 0x8B, 0x01, 0xFF, 0x49, 0x10, 0x75}, &g_unlock) || !Take(RVA_ADD_UNLOCK, {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56}, &g_addUnlock)) {
            g_addUnlock = nullptr;
            LogLine("a", "The game's list of unlocked items can't be changed. After a late start the tuning pages may be missing.");
        }
    }
    if (g_ready) LogLine("a", "Ready.");
    return g_ready;
}

bool TryStart(bool quiet = false) {
    std::lock_guard<std::mutex> lock(g_startLock);
    g_quietTry = quiet;
    static int tries = 0;
    if (g_started) return true;
    if (!tries++) {
        int hook = getHookVersion();
        LogLine("w", "Maze Speedworks " MOD_VERSION);
        LogLine("a", "ViceHook %d.%d.%d%s.", hook >> 16, hook >> 8 & 255, hook & 255, GetModuleHandleA("vise_core.dll") ? ", VISE is there too" : "");
    }
    g_started = Start();
    if (!g_started && tries == 1) LogLine("a", "Not ready yet (game image %s, build %u). Trying again.", g_game ? "found" : "missing", getGameVersion());
    return g_started;
}

// VISE only refuses hooks on the thread that is in ViceHookOnLoad. The game loads its parts and shop items soon after, long
// before the first script runs, so the next tries come from a thread of our own.
DWORD WINAPI KeepTrying(void* module) {
    for (int i = 0, refused = 0; i < 3000 && refused < 5 && !g_stopTrying && !TryStart(refused < 4); i++) {
        bool found = g_game && getGameVersion();
        refused += found;
        Sleep(found ? 100 : 10);
    }
    FreeLibraryAndExitThread((HMODULE)module, 0);
}

// ViceHook calls this while the game loads.
void FirstTry() {
    if (TryStart(true)) return;
    HMODULE self = nullptr; // keeps the plugin loaded until the thread is done
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (const char*)&KeepTrying, &self)) return;
    HANDLE thread = CreateThread(nullptr, 0, KeepTrying, self, 0, nullptr);
    if (thread) CloseHandle(thread);
    else FreeLibrary(self);
}

// ---- Names in the game's language ----

void NameEverything() {
    maze::g_names.clear();
    maze::g_namesRefused = 0;
    for (int good = 0; good < GOOD_COUNT; good++) maze::SetName(GoodLabel(good), GOODS[good].title);
    for (const Page& page : PAGES) {
#ifdef SPEEDWORKS_SELFTEST
        // Ways to colour only a sign before the name.
        static const char* const WAYS[] = {"<font color='#9FE8E2'>\xE2\x97\x8F</font> ", "<font color='#9FE8E2'>~BLIP_LOCATION_BANK~</font> ", "~b~\xE2\x97\x8F~s~ ", "~bold~\xE2\x97\x8F~bold~ "};
        maze::SetName(page.id, (WAYS[(&page - PAGES) % std::size(WAYS)] + maze::T(page.title)).c_str());
#else
        maze::SetName(page.id, page.title);
#endif
        maze::SetName(page.text, page.about);
        maze::SetName(page.stock, page.stockTitle);
    }
    for (const Menu& menu : Menus()) {
#ifdef SPEEDWORKS_SELFTEST
        // Which signs the workshop's list can draw: icons of the map, and characters of the game's font.
        static const char* const SIGNS[] = {"~BLIP_LOCATION_BANK~ ", "~blip_store_food_takeaway~ ", "~BLIP_SAFEHOUSE~ ", "\xE2\x9A\x99 ", "\xE2\x97\x8F ", "\xE2\x96\xB2 ", "\xE2\x98\x85 ", "\xE2\x80\xA2 "};
        const size_t which = &menu - &Menus()[0];
        maze::SetName(menu.id, ((which < std::size(SIGNS) ? SIGNS[which] : "") + maze::T(menu.title)).c_str());
#else
        maze::SetName(menu.id, menu.title);
#endif
        maze::SetName(menu.text, menu.about);
    }
    if (swaps::g_on) swaps::SetNames();
    const bool wrote = maze::FinishNames("maze_speedworks");
    LogLine("a", "Names: %d set in \"%s\", %d refused%s.", (int)maze::g_names.size(), maze::LANGUAGE_CODES[maze::g_language], maze::g_namesRefused, wrote ? ", and VISE's scripts folder got a file with them" : "");
    if (wrote && (maze::g_namesRefused || maze::ViseHook((const void*)&textLabelSet))) maze::Tell("Maze Speedworks added its part names", {"If parts in the workshop have no names yet, restart the game once."});
}

// [Language] Use is auto, or a language's code. Found is the one of the last game, so the names are right from the start.
bool g_autoLanguage = true;
void ReadLanguage() {
    const std::string ini = PathNextToPlugin(".ini");
    char use[16] = {}, found[16] = {};
    if (!GetPrivateProfileStringA("Language", "Use", "", use, sizeof(use), ini.c_str())) WritePrivateProfileStringA("Language", "Use", "auto", ini.c_str());
    GetPrivateProfileStringA("Language", "Found", "", found, sizeof(found), ini.c_str());
    for (int language = 0; language < maze::LANGUAGE_COUNT; language++) {
        if (!_stricmp(use, maze::LANGUAGE_CODES[language])) maze::g_language = language, g_autoLanguage = false;
    }
    for (int language = 0; g_autoLanguage && language < maze::LANGUAGE_COUNT; language++) {
        if (!_stricmp(found, maze::LANGUAGE_CODES[language])) maze::g_language = language;
    }
}

// Every few seconds, so it also works when the player changes the language while playing.
void FollowLanguage() {
    if (!g_autoLanguage || g_gameTexts.empty()) return;
    static bool told = false;
    static int before = -1;
    std::string why;
    const int language = maze::GuessLanguage(g_gameTexts, &why);
    // Twice the same, because the game loads its texts again when the language changes.
    const bool sure = language == before;
    before = language;
    if (!sure || (told && language == maze::g_language)) return;
    LogLine("a", "Language: \"%s\" by %d texts of the game (%s).", maze::LANGUAGE_CODES[language], (int)g_gameTexts.size(), why.c_str());
    told = true;
    if (language == maze::g_language) return;
    maze::g_language = language;
    WritePrivateProfileStringA("Language", "Found", maze::LANGUAGE_CODES[language], PathNextToPlugin(".ini").c_str());
    NameEverything();
}

void ScriptMain() {
    // Refused hooks get two more tries, a missing game ten seconds.
    for (int i = 0; !TryStart() && i < (g_game && getGameVersion() ? 1 : 20); i++) scriptWait(500);
    if (!g_started) LogLine("a", "The mod is off: game image %s, build %u.", g_game ? "found" : "missing", getGameVersion());
    FinishUpdate(OwnFiles());
    maze::TellNews(PathNextToPlugin(".ini").c_str(), MOD_VERSION, "What's new in Maze Speedworks " MOD_VERSION, {"A new Performance menu: eight clear groups, with the game's own parts in them.", "Height, camber, track and wheels for the front and the rear separately.", "A panel in the workshop says what each part does.", "Drift Steering, under Steering & Drift: faster wheels and more lock at speed.", "The mod now speaks the game's language: English, German, French, Spanish, Portuguese and Polish."});
    StartUpdateCheck();
    if (!g_ready) {
        // A game build the mod doesn't know is when an update matters most.
        for (int i = 0; i < 1200 && !WorldReady(GetTickCount64()); i++) scriptWait(500);
        for (int i = 0; i < 600 && g_update == UPDATE_NONE && !maze::Noting(); i++) scriptWait(100);
        while (ShowUpdate(GetTickCount64()) || maze::ShowNote(g_module, GetTickCount64())) scriptWait(0);
        return;
    }
    ReadLanguage();
    NameEverything();
    if (!g_inTime) LogLine("a", "The game loaded its shop items before the mod started, so the mod adds its own now.");
    bool checked = !swaps::g_on; // that the game has our engines and drive types
    int menus = -1;
    const ULONGLONG begun = GetTickCount64();
    bool told = false;
    Vehicle last;
    ULONGLONG nextParts = 0, nextPages = 0, nextMeasure = 0;
    while (!g_failed) {
        ULONGLONG time = GetTickCount64();
        Vehicle car = DrivenCar();
        if (time >= nextMeasure) {
            MeasureBraking(car);
            nextMeasure = time + 50;
        }
        MeasureStart(car);
        if (car.valid()) {
            if (car != last || time >= nextParts) {
                // Quicker while a workshop shows parts, so the panel keeps up. Also when the parts can't be read, but not every frame.
                static ULONGLONG nextTry = 0;
                if (time >= nextTry) {
                    nextTry = time + 200;
                    nextParts = time + (panel::Watching(car, time) ? 200 : 1000);
                    last = ReadParts(car) ? car : Vehicle{};
                    TellBlocked(last.valid(), time);
                    if (last.valid()) panel::Compare(car, time);
                }
            }
#ifdef SPEEDWORKS_SELFTEST
            static bool measured = false;
            const bool asked = selftest::Pressed();
            selftest::Hint(car, time, measured);
            if (car == last && asked) {
                measured = true;
                selftest::All(car);
                last = {};
                continue;
            }
#endif
            TuneOurselves(car);
            if (car == last) {
                HoldCar(car);
                drift::Steer(car, time);
            }
        } else {
            last = {};
        }
        // Only when the pages are in the workshops, so the banner means that the mod works.
        static bool ready = false;
        if (!ready && (menus >= 0 || time - begun > 20000)) ready = WorldReady(time); // notes also when the pages can't come
        bool banner = g_bannerOn && ready && menus > 0;
        if (banner && !DrawBanner(time)) banner = g_bannerOn = false;
        panel::Buttons(car, time);
        bool shown = !banner && panel::Draw(car, time);
        bool update = ready && !banner && (ShowUpdate(time) || maze::ShowNote(g_module, time));
        scriptWait(car.valid() || banner || update || shown ? 0 : 50);
        if (time < nextPages) continue;
        nextPages = time + 5000;
        // The pages come last, so nothing is offered before it can be fitted.
        if (Guarded(PARTS)) {
            if (!checked) {
                int added = LateParts();
                checked = added >= 0;
                if (added > 0) LogLine("a", "Engines and drive types added after loading: %d parts.", added);
                if (!checked && !told && time - begun > 60000) {
                    told = true;
                    LogLine("a", "The game's part catalogue isn't ready, so the engines and drive types are missing.");
                }
            }
            Guarded(ITEMS_IN_GAME);
            Guarded(UNLOCK_OWN);
            int found = Guarded(PAGES_ADD);
            if (swaps::g_on) Guarded(CARS);
            if (found != menus) {
                LogLine("a", "Workshop menus with the tuning pages: %d.", found);
                Guarded(UNLOCKS);
            }
            menus = found;
            FollowLanguage();
        } else if (!told && !g_failed && time - begun > 60000) {
            told = true;
            LogLine("a", "The game still hasn't loaded %s the mod needs, so nothing is added to the workshops.", g_partsMissing);
        }
    }
    for (ULONGLONG time; time = GetTickCount64(), true;) scriptWait(WorldReady(time) && (ShowUpdate(time) || maze::ShowNote(g_module, time)) ? 0 : 100);
}

} // namespace

#ifndef ARMOUR_TEST
extern "C" __declspec(dllexport) void ViceHookOnLoad() { FirstTry(); }

// The add-ons ask about their own updates at the same place on the screen, and wait while this is on it.
extern "C" __declspec(dllexport) int MazeSpeedworksUpdating() { return g_update != UPDATE_NONE || maze::Noting() ? 1 : 0; }

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID exiting) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        DisableThreadLibraryCalls(module);
        scriptRegister(module, ScriptMain);
        keyboardHandlerRegister(OnKey);
        unloadHandlerRegister(module, RestoreAll);
    } else if (reason == DLL_PROCESS_DETACH) {
        keyboardHandlerUnregister(OnKey);
        scriptUnregister(module);
        if (!exiting && g_ready) RemoveHooks();
    }
    return TRUE;
}
#endif
