// A car's brakes, grip, steering, gears and mass, for players whose ViceHook doesn't know them (the one inside VISE).
// Only for the game build Speedworks is made for. Every value here belongs to one car, never to its model.
#pragma once
#include <windows.h>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace tune {

constexpr uintptr_t RVA_RESOLVE = 0x00D35050, RVA_PER_CAR = 0x0ABBDFE4, RVA_INDEX = 0x0ABBDFF0, RVA_POOLS = 0x0ABBE000, RVA_SET_MASS = 0x053808B0;
constexpr uint32_t GEARBOX = 0x10, WHEELS = 0x32; // kinds of parts
constexpr uint8_t SET_MASS[] = {0xC5, 0xFA, 0x11, 0x49, 0x4C, 0xE9, 0x06, 0, 0, 0, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xC5, 0xFA, 0x10, 0x41, 0x4C};

typedef uint8_t*(__fastcall* ResolveFn)(void* handle);
typedef void(__fastcall* SetMassFn)(uint8_t* body, float mass);

inline uint8_t* g_image = nullptr; // set once the build is known to be right
inline ResolveFn g_resolve = nullptr;
inline SetMassFn g_setMass = nullptr;

// The game sets a driven car's mass again every frame. It gets ours while the mod keeps asking for it.
struct Held {
    std::atomic<uint8_t*> body{nullptr};
    std::atomic<float> mass{0};
    std::atomic<uint64_t> asked{0};
};
inline Held g_held[4];
inline float MassFor(uint8_t* body, float mass) {
    for (Held& h : g_held)
        if (h.body.load(std::memory_order_relaxed) == body) return GetTickCount64() - h.asked.load(std::memory_order_relaxed) < 500 ? h.mass.load(std::memory_order_relaxed) : mass;
    return mass;
}
inline void Hold(uint8_t* body, float mass) {
    const uint64_t now = GetTickCount64();
    Held* place = &g_held[0];
    for (Held& h : g_held) {
        if (h.body == body) { place = &h; break; }
        if (h.asked < place->asked) place = &h;
    }
    if (place->body != body) place->body = nullptr;
    place->mass = mass, place->asked = now, place->body = body;
}
// Once a frame for the driven car, so a car that is gone keeps nothing.
inline void Still(uint8_t* body) {
    for (Held& h : g_held)
        if (h.body == body) h.asked = GetTickCount64();
}

inline bool Begin(uint8_t* image, size_t size) {
    __try {
        if (!image || size < RVA_POOLS + 8) return false;
        const uint8_t* there = image + RVA_SET_MASS;
        // The start may already be a jump of someone's hook.
        if (memcmp(there + 16, SET_MASS + 16, 5) || (there[0] != 0xE9 && there[0] != 0xFF && memcmp(there, SET_MASS, 10))) return false;
        g_resolve = (ResolveFn)(image + RVA_RESOLVE), g_setMass = (SetMassFn)there, g_image = image;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

struct Place {
    float* at[20] = {}; // the same value goes to all of these
    int count = 0;
    float* over = nullptr; // 1 / value
    uint8_t* body = nullptr; // for the mass
    float whole = 0; // for a number that can't be set
};

inline uint8_t* Part(uint32_t id, uint32_t kind) {
    if ((id & 0x3E0000) != 0x40000) return nullptr;
    const uint32_t per = *(uint32_t*)(g_image + RVA_PER_CAR);
    auto index = *(const uint16_t**)(g_image + RVA_INDEX);
    auto pools = *(const uint64_t**)(g_image + RVA_POOLS);
    if (per <= kind || per > 256 || !index || !pools) return nullptr;
    const uint16_t which = index[(id & 0x1FFFF) * per + kind];
    return which == 0xFFFF ? nullptr : (uint8_t*)(pools[kind * 2] + which * pools[kind * 2 + 1]);
}

// FIELD is one of ViceHook's VH_HANDLING_... numbers.
inline bool Find(const void* handle, uint32_t field, Place* out) {
    uint8_t copy[16];
    memcpy(copy, handle, 16);
    uint8_t* car = g_resolve(copy);
    if (!car) return false;
    const uint32_t id = *(uint32_t*)(car + 0x9C);
    if (field == 0x4BC594CB) { // mass
        auto physics = *(uint8_t**)(car + 0x38);
        out->body = physics ? *(uint8_t**)(physics + 8) : nullptr;
        if (!out->body) return false;
        out->at[out->count++] = (float*)(out->body + 0x4C);
        return true;
    }
    if (field == 0xF74439D3 || field - 0x1A356EF1u < 20) { // how many gears, a gear's ratio
        uint8_t* box = Part(id, GEARBOX);
        if (!box) return false;
        const int gears = *(int*)(box + 0xE4);
        if (gears < 1 || gears > 20) return false;
        if (field == 0xF74439D3) { out->whole = (float)gears; return true; }
        auto ratios = *(float**)(box + 0x38);
        const int gear = (int)(field - 0x1A356EF1u);
        if (!ratios || gear >= gears || gear >= *(int*)(box + 0x40)) return false;
        out->at[out->count++] = ratios + gear;
        return true;
    }
    uint8_t* list = Part(id, WHEELS);
    if (!list) return false;
    const uint32_t wheels = *(uint32_t*)(list + 0x94);
    auto wheel = *(uint8_t***)(list + 0x98);
    if (!wheels || wheels > 20 || !wheel || !wheel[0]) return false;
    if (field == 0x6FAD1258) { // grip
        for (uint32_t i = 0; i < wheels; i++)
            if (wheel[i]) out->at[out->count++] = (float*)(wheel[i] + 0xB08);
        return true;
    }
    auto chassis = *(uint8_t**)(wheel[0] + 0x1170);
    if (!chassis) return false;
    uint32_t at = 0;
    switch (field) {
        case 0x16AA4AD2: at = 0xB4; break;  // brake force
        case 0xDE308644: at = 0xB8; break;  // its share at the front
        case 0x69876089: at = 0xCC; break;  // handbrake
        case 0x5AE5DD39: at = 0x100; break; // grip at the front
        case 0x320358FF: at = 0x108; break; // wheelspin
        case 0x4E509B0D: at = 0x08; out->over = (float*)(chassis + 0x0C); break; // steering lock
        default: return false;
    }
    out->at[out->count++] = (float*)(chassis + at);
    return true;
}

// What a value of this kind can be at all. Anything else there means it isn't what we think it is.
inline bool Fits(uint32_t field, float v) {
    if (!std::isfinite(v)) return false;
    switch (field) {
        case 0x4BC594CB: return v > 1 && v < 1e6f;
        case 0xDE308644: case 0x5AE5DD39: return v >= 0 && v <= 1;
        case 0x4E509B0D: return v > 0 && v < 1.571f;
        case 0x16AA4AD2: case 0x69876089: case 0x320358FF: case 0x6FAD1258: return v > 0 && v < 10;
        default: return v != 0 && std::abs(v) < 100;
    }
}

inline bool Get(const void* handle, uint32_t field, float* value) {
    *value = 0;
    if (!g_image) return false;
    __try {
        Place p;
        if (!Find(handle, field, &p)) return false;
        if (p.whole > 0) { *value = p.whole; return true; }
        if (p.body) Still(p.body);
        const float v = *p.at[0];
        if (!Fits(field, v)) return false;
        *value = v;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline bool Set(const void* handle, uint32_t field, float value) {
    if (!g_image || !Fits(field, value)) return false;
    __try {
        Place p;
        if (!Find(handle, field, &p) || !p.count || !Fits(field, *p.at[0])) return false;
        if (p.body) {
            Hold(p.body, value);
            g_setMass(p.body, value);
            return true;
        }
        if (p.over && std::abs(*p.over * *p.at[0] - 1) > 0.01f) return false;
        for (int i = 0; i < p.count; i++) *p.at[i] = value;
        if (p.over) *p.over = 1 / value;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

} // namespace tune
