// Drift steering: turns the front wheels faster and keeps more of their lock at speed. The game cuts the lock a lot when the
// car is fast. SET_VEHICLE_STEER_BIAS sets the wheels directly and at once, so the feel of a real wheel is made here.
// Thanks to phenom965be17-bit, who found that this call gets past the game's limit.
#pragma once

namespace drift {

struct Stage {
    float turn; // seconds from the middle to full lock
    float lock; // how much of the lock is left at high speed
};
constexpr Stage STAGES[] = {{0.42f, 0.40f}, {0.32f, 0.65f}, {0.24f, 0.90f}};
constexpr float SLOW = 50 / 3.6f, FAST = 170 / 3.6f; // the lock shrinks between these
float g_speed = 1, g_lock = 1;                       // from the .ini

float Smooth(float x) {
    x = std::clamp(x, 0.0f, 1.0f);
    return x * x * (3 - 2 * x);
}

// How much of the lock a stage leaves. A sliding car gets all of it, to catch the slide.
float LockAt(const Stage& stage, float speed, float slide) {
    float least = std::clamp(stage.lock * g_lock, 0.2f, 1.0f);
    float left = 1 - (1 - least) * Smooth((speed - SLOW) / (FAST - SLOW));
    return left + (1 - left) * Smooth((slide - 0.12f) / 0.25f);
}

// The wheels one frame later. They come back to the middle a little faster than they turn, and both get heavier with speed.
float Move(const Stage& stage, float wheels, float wanted, float speed, float seconds) {
    bool back = wanted * wheels <= 0 || std::abs(wanted) < std::abs(wheels);
    float rate = g_speed / stage.turn * (back ? 1.5f : 1.0f) * (1 - 0.35f * Smooth((speed - SLOW) / (FAST - SLOW)));
    // Slower over the last bit, so the wheels settle and don't snap.
    float step = std::min(rate, std::abs(wanted - wheels) * 14 + 0.1f) * seconds;
    return wheels + std::clamp(wanted - wheels, -step, step);
}

// Where the player steers, 1 is right. FALSE when it can't be told, as with a steering wheel: the game steers by itself then.
bool Input(float* steer) {
    *steer = 0;
    VhPad pad{};
    if (getPadState(&pad)) {
        constexpr float DEAD = 0.16f;
        float x = std::clamp(pad.thumbLX / 32767.0f, -1.0f, 1.0f), size = (std::abs(x) - DEAD) / (1 - DEAD);
        // Finer around the middle, as the game has it.
        if (size > 0) *steer = std::copysign(size * (0.55f + 0.45f * size), x);
    }
    if (*steer) return true;
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    if (process != GetCurrentProcessId()) return false;
    // By their place on the keyboard, so it is Q and D on a French one.
    static const int left = MapVirtualKeyA(0x1E, MAPVK_VSC_TO_VK), right = MapVirtualKeyA(0x20, MAPVK_VSC_TO_VK);
    *steer = (float)((GetAsyncKeyState(right) < 0) - (GetAsyncKeyState(left) < 0));
    return *steer != 0;
}

// Every frame. The game takes the wheels back as soon as we stop.
void Steer(Vehicle car, ULONGLONG time) {
    static Vehicle last;
    static ULONGLONG before = 0;
    static float wheels = 0;
    static bool ours = false;
    float seconds = std::min(time - before, 100ull) / 1000.0f;
    bool fresh = car != last || time - before > 500;
    before = time;
    last = car;
    if (fresh) ours = false, wheels = 0;
    float speed = g_drift ? ENTITY::GET_ENTITY_SPEED(car) : 0;
    // Standing cars are left alone: in a workshop the stick moves the menu.
    if (!g_drift || speed < 1.5f) {
        ours = false;
        wheels = 0;
        return;
    }
    const Stage& stage = STAGES[g_drift - 1];
    float steer = 0;
    bool steering = Input(&steer);
    if (!steering && !ours) return;
    Vector3 way = vh::invoke<Vector3>(0x95BE623A0D24F67Eull, car, TRUE); // x is to the right, y ahead
    float slide = speed > 4 && way.y > 0 ? std::abs(way.x) / speed : 0;
    wheels = Move(stage, wheels, steer * LockAt(stage, speed, slide), speed, seconds);
    ours = steering || std::abs(wheels) > 0.01f;
    if (!ours) {
        wheels = 0;
        return;
    }
    VEHICLE::SET_VEHICLE_STEER_BIAS(car, -wheels); // 1 is full left
    static bool said = false;
    if (!said) said = true, LogLine("a", "Drift steering, stage %d, is steering.", g_drift);
}

} // namespace drift
