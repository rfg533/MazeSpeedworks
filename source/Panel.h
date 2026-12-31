// What the part on the screen does, in plain words: one sentence, a plus, a minus and the car's numbers before and after.
// A workshop puts the part it shows on the car at once, so the car says which one it is.
#pragma once


namespace panel {

struct Words {
    int first, last; // goods
    const char* what;
    const char* plus;
    const char* minus; // may be null
};
constexpr Words WORDS[] = {
    {ARMOUR_1, ARMOUR_4, "Plates that protect the body, chassis and engine.", "Survives more crashes and bullets", "Costs more with each stage"},
    {TYRES, TYRES, "Tyres that bullets can't burst.", "No flat tyres in a shootout", "Doesn't add any grip"},
    {GLASS, GLASS, "Windows that stop bullets.", "Protects everyone inside", "Doesn't protect the body or the tyres"},
    {CALIPERS_1, CALIPERS_6, "Bigger calipers press harder on the discs.", "Stops in a shorter distance", "Locks the wheels sooner without grippy tyres"},
    {BIAS_1, BIAS_3, "Sends more of the braking to the rear wheels.", "The rear slides easily, good for drifting", "Easier to spin when you brake in a corner"},
    {BIAS_4, BIAS_5, "Shares the braking almost evenly.", "Turns in well while braking", "A little less steady than a front-heavy setup"},
    {BIAS_6, BIAS_8, "Sends more of the braking to the front wheels.", "Steady and straight under hard braking", "Pushes wide when you brake in a corner"},
    {WEIGHT_1, WEIGHT_5, "Takes weight out of the car.", "Pulls away, turns and stops better", "Other cars push it around more easily"},
    {GRIP_1, GRIP_3, "A softer tyre compound.", "Faster corners and shorter braking", "Harder to start a drift"},
    {HEIGHT_1, HEIGHT_6, "Lowers the whole car and stiffens the springs.", "Less body roll in corners", "Scrapes on kerbs and bumps"},
    {HEIGHT_7, HEIGHT_10, "Lifts the whole car. The springs stay stock.", "Clears kerbs and rough ground", "Leans more in fast corners"},
    {STIFFNESS_1, STIFFNESS_3, "Stiffer springs and dampers.", "Less body roll, quicker reactions", "A rougher ride on bumps"},
    {TANK_1, TANK_3, "Holds more nitrous per fill.", "Longer boosts", "Only works with nitrous fitted"},
    {SIZE_1, SIZE_2, "Smaller wheels all round.", "A low, tucked-in look", "Less room under the car"},
    {SIZE_3, SIZE_7, "Bigger wheels all round.", "Fills the arches", "The biggest may clip the arches"},
    {WIDTH_1, WIDTH_1, "Narrower wheels all round.", "A slim, classic look", "Hardly changes the handling"},
    {WIDTH_2, WIDTH_5, "Wider wheels all round.", "A wide, planted look", "The widest may stick out"},
    {CAMBER_1, CAMBER_4, "Leans the tops of the wheels in.", "The stance look", "Hardly changes the handling"},
    {CAMBER_5, CAMBER_7, "Leans the tops of the wheels out.", "An off-road, old-school look", "Hardly changes the handling"},
    {TRACK_1, TRACK_1, "Tucks the wheels into the arches.", "A narrow, clean look", "Hardly changes the handling"},
    {TRACK_2, TRACK_6, "Pushes the wheels outwards.", "A wider stance", "Wheels may stick out of the arches"},
    {STEERING_1, STEERING_3, "Lets the front wheels turn further.", "Tighter turns and bigger drift angles", "Too much angle can push the car wide"},
    {HANDBRAKE_1, HANDBRAKE_3, "Pulls harder on the rear wheels.", "Starts a slide sooner", "Easier to spin by accident"},
    {GEARING_1, GEARING_1, "Longer gears for fast roads.", "More speed in every gear", "Pulls away slower"},
    {GEARING_2, GEARING_3, "Shorter gears pull harder.", "Quicker from low speed", "Runs out of revs sooner"},
    {LAUNCH_1, LAUNCH_3, "Holds back wheelspin when you pull away.", "Cleaner, quicker starts", "Fewer burnouts"},
    {BALANCE_1, BALANCE_1, "Moves some grip to the front wheels.", "The rear slides more easily", "Less steady at high speed"},
    {BALANCE_2, BALANCE_3, "Moves some grip to the rear wheels.", "Steadier at high speed", "Turns in less sharply"},
    {POWER_1, POWER_3, "More power from the same engine.", "Pulls harder in every gear", "More wheelspin without grippy tyres"},
    {FRONT_HEIGHT_1, FRONT_HEIGHT_4, "Lowers only the front. Adds to Ride Height.", "A nose-down, racing stance", "The nose scrapes on kerbs sooner"},
    {FRONT_HEIGHT_5, FRONT_HEIGHT_7, "Lifts only the front. Adds to Ride Height.", "The nose clears kerbs", "A nose-up stance"},
    {FRONT_CAMBER_1, FRONT_CAMBER_3, "Leans the tops of the front wheels in.", "The look of a drift car", "Hardly changes the handling"},
    {FRONT_CAMBER_4, FRONT_CAMBER_5, "Leans the tops of the front wheels out.", "An old-school look", "Hardly changes the handling"},
    {FRONT_TRACK_1, FRONT_TRACK_1, "Tucks only the front wheels in.", "A narrow, clean front", "Hardly changes the handling"},
    {FRONT_TRACK_2, FRONT_TRACK_5, "Pushes only the front wheels outwards.", "A wider front", "Wheels may stick out of the arches"},
    {FRONT_SIZE_1, FRONT_SIZE_2, "Smaller wheels at the front only.", "A drag-car look", "The nose sits lower"},
    {FRONT_SIZE_3, FRONT_SIZE_5, "Bigger wheels at the front only.", "Fills the front arches", "May clip the arches when you turn"},
    {FRONT_WIDTH_1, FRONT_WIDTH_1, "Narrower front wheels.", "A drag-car look", "Hardly changes the handling"},
    {FRONT_WIDTH_2, FRONT_WIDTH_5, "Wider front wheels.", "A meaty front end", "May clip the arches when you turn"},
    {REAR_HEIGHT_1, REAR_HEIGHT_4, "Lowers only the rear. Adds to Ride Height.", "A tail-down cruiser stance", "The tail scrapes on kerbs sooner"},
    {REAR_HEIGHT_5, REAR_HEIGHT_7, "Lifts only the rear. Adds to Ride Height.", "A raked, muscle-car stance", "The rear leans more in corners"},
    {REAR_CAMBER_1, REAR_CAMBER_3, "Leans the tops of the rear wheels in.", "The stance look at the back", "Hardly changes the handling"},
    {REAR_CAMBER_4, REAR_CAMBER_5, "Leans the tops of the rear wheels out.", "An old-school look", "Hardly changes the handling"},
    {REAR_TRACK_1, REAR_TRACK_1, "Tucks only the rear wheels in.", "A narrow, clean rear", "Hardly changes the handling"},
    {REAR_TRACK_2, REAR_TRACK_5, "Pushes only the rear wheels outwards.", "A wide, muscular rear", "Wheels may stick out of the arches"},
    {REAR_SIZE_1, REAR_SIZE_2, "Smaller wheels at the rear only.", "Drops the tail", "The tail sits lower"},
    {REAR_SIZE_3, REAR_SIZE_5, "Bigger wheels at the rear only.", "A hot-rod look", "The biggest may clip the arches"},
    {REAR_WIDTH_1, REAR_WIDTH_1, "Narrower rear wheels.", "A slim, classic look", "Hardly changes the handling"},
    {REAR_WIDTH_2, REAR_WIDTH_5, "Wider rear wheels.", "The drag and muscle-car look", "The widest may stick out"},
    {DRIFT_1, DRIFT_1, "The front wheels react faster.", "Quicker changes of direction", "A little more nervous"},
    {DRIFT_2, DRIFT_2, "Faster wheels that keep more lock at speed.", "Hold and catch slides at speed", "Needs a gentle thumb on fast roads"},
    {DRIFT_3, DRIFT_3, "Very fast wheels, almost full lock at any speed.", "Big angles, even when fast", "Easy to spin outside a drift"},
};

const Words* WordsOf(int good) {
    for (const Words& words : WORDS) {
        if (good >= words.first && good <= words.last) return &words;
    }
    return nullptr;
}

const Page* PageOf(int good) {
    for (const Page& page : PAGES) {
        if (good >= page.first && good <= page.last) return &page;
    }
    return nullptr;
}

bool g_on = true;
std::atomic<ULONGLONG> g_pageAt{0}; // when a workshop last asked for one of our pages; the game's own thread writes it

struct Shown {
    std::string title, what, plus, minus;
    int good = -1;             // -1 for an engine, -2 for a drive type
    const Page* page = nullptr; // set when it is the stock part
};
Shown g_shown;

// Which page a part is on.
uint32_t GroupOf(const Shown& shown) {
    const Page* page = shown.page ? shown.page : shown.good >= 0 ? PageOf(shown.good) : nullptr;
    return page ? page->group : shown.good == -2 ? swaps::DRIVES_GROUP : swaps::SWAPS_GROUP;
}
ULONGLONG g_until = 0, g_since = 0;
constexpr ULONGLONG STAY = 30000;

void PageOpened(uint32_t group) {
    bool ours = swaps::g_on && (group == swaps::SWAPS_GROUP || group == swaps::DRIVES_GROUP);
    for (const Page& page : PAGES) ours |= page.group == group;
    if (ours) g_pageAt = GetTickCount64();
}

bool Standing(Vehicle car) { return car.valid() && ENTITY::GET_ENTITY_SPEED(car) < 0.5f; }

// A workshop is open, as far as we can tell.
bool Watching(Vehicle car, ULONGLONG time) {
    ULONGLONG page = g_pageAt;
    return g_on && page && time - std::min(page, time) < 120000 && Standing(car);
}

// The part's name without the text for it: engines and drive types.
bool Describe(uint32_t part, Shown* shown) {
    int good = GoodOfPart(part);
    if (const Words* words = good >= 0 ? WordsOf(good) : nullptr) {
        *shown = {GOODS[good].title, words->what, words->plus, words->minus ? words->minus : "", good};
        return true;
    }
    if (!swaps::g_on) return false;
    int engine = swaps::OwnEngine(part), drive = swaps::DriveOfPart(part);
    if (engine >= 0) {
        *shown = {swaps::ENGINES[engine].title, "Another car's engine, with its power, gears and sound.", "A new character for the car", "Its upgrades are sold separately, under Full Engine"};
        return true;
    }
    if (drive < 0) return false;
    static const char* TEXTS[][3] = {
        {"The front wheels get all the power.", "Steady and easy to drive", "Pushes wide on full throttle"},
        {"The rear wheels get all the power.", "The one for drifting", "Slides on wet roads and hard starts"},
        {"Front and rear get half of the power each.", "Best off the road and in the wet", "Hard to drift"},
        {"All four wheels, a little more at the rear.", "Strong starts, still likes to turn", "Harder to drift than rear-wheel drive"},
    };
    static_assert(std::size(TEXTS) == swaps::DRIVE_TYPE_COUNT);
    *shown = {swaps::DRIVE_TYPES[drive].title, TEXTS[drive][0], TEXTS[drive][1], TEXTS[drive][2], -2};
    return true;
}

// Leaving a page puts the car's own part back, which looks like one more part to show, and the menu's list is where the panel
// was. So Back closes the panel, and it stays closed until the next page is picked.
bool g_closed = false;
ULONGLONG g_closedAt = 0;

void Pressed(bool back, bool pick, ULONGLONG time) {
    static bool backBefore = false, pickBefore = false;
    if (back && !backBefore) g_until = 0, g_closed = true, g_closedAt = time;
    // The car's own part takes a moment to come back.
    else if (g_closed && time - g_closedAt > 600 && ((pick && !pickBefore) || time - g_closedAt > 8000)) g_closed = false;
    backBefore = back;
    pickBefore = pick;
}

// Every frame while the player is in a car.
void Buttons(Vehicle car, ULONGLONG time) {
    if (!g_on || !car.valid() || (!g_closed && time >= g_until && time - g_pageAt > 120000)) return;
    VhPad pad{};
    getPadState(&pad);
    auto down = [](int key) { return GetAsyncKeyState(key) < 0; };
    // The shoulders switch between the menu's tabs.
    bool back = (pad.buttons & (XINPUT_GAMEPAD_B | XINPUT_GAMEPAD_LEFT_SHOULDER | XINPUT_GAMEPAD_RIGHT_SHOULDER)) || down(VK_ESCAPE) || down(VK_BACK) || down(VK_RBUTTON);
    Pressed(back, (pad.buttons & XINPUT_GAMEPAD_A) || down(VK_RETURN) || down(VK_SPACE) || down(VK_LBUTTON), time);
}

// After the car's parts were read. A part of ours that wasn't there a moment ago is the one on the screen.
void Compare(Vehicle car, ULONGLONG time) {
    static Vehicle last;
    static std::vector<uint32_t> before;
    std::vector<uint32_t> parts = g_carParts;
    std::sort(parts.begin(), parts.end());
    if (car != last || !Watching(car, time)) {
        if (car != last) g_until = 0;
        last = car;
        before = std::move(parts);
        return;
    }
    std::vector<uint32_t> added, gone;
    std::set_difference(parts.begin(), parts.end(), before.begin(), before.end(), std::back_inserter(added));
    std::set_difference(before.begin(), before.end(), parts.begin(), parts.end(), std::back_inserter(gone));
    before = std::move(parts);
    if (g_closed) return;
    Shown next;
    bool found = false;
    // One part is a look at it, more is another car's parts or a page that was left.
    if (added.size() == 1) found = Describe(added[0], &next);
    else if (added.empty() && gone.size() == 1) {
        int good = GoodOfPart(gone[0]);
        if (const Page* page = good >= 0 ? PageOf(good) : nullptr) {
            next = {page->stockTitle, page->about};
            next.page = page;
            found = true;
        }
    }
    // The next page can open before the last one has put the car's own part back.
    if (found && g_closedAt && time - g_closedAt < 4000 && GroupOf(next) == GroupOf(g_shown)) return;
    if (found) {
        if (time > g_until) g_since = time;
        g_shown = std::move(next);
        g_until = time + STAY;
        g_pageAt = time;
    } else if (!added.empty() || !gone.empty()) {
        g_until = 0; // a part we know nothing about
    }
}

std::string Thousands(float value) {
    std::string text = std::to_string((int)std::lround(value));
    for (int i = (int)text.size() - 3; i > 0; i -= 3) text.insert(i, maze::g_language == maze::ENGLISH ? "," : maze::g_language == maze::POLISH || maze::g_language == maze::FRENCH ? " " : ".");
    return text;
}

struct Row { std::string name, before, after; };

// The numbers of the car itself, else what the part's name says.
std::vector<Row> Rows(Vehicle car) {
    std::vector<Row> rows;
    if (g_shown.good < 0) return rows;
    const Good& good = GOODS[g_shown.good];
    Action action = NATIVE;
    float value = 0;
    for (const Effect& effect : EFFECTS) {
        if (effect.good == g_shown.good) action = effect.action, value = effect.value;
    }
    auto text = [](const char* format, float number) {
        char out[32];
        snprintf(out, sizeof(out), format, number);
        return std::string(out);
    };
    auto tuned = g_tuned.find({car.a, car.b});
    for (int i = 0; tuned != g_tuned.end() && i < SETTING_COUNT; i++) {
        const Setting& setting = SETTINGS[i];
        float own = tuned->second.own[i], ours = tuned->second.ours[i];
        if (setting.action != action || !ours) continue;
        switch (setting.action) {
        case MASS: rows.push_back({"Weight", Thousands(own), Thousands(ours) + " kg"}); break;
        case BRAKE_FORCE: rows.push_back({"Brake force", text("%.2f", own), text("%.2f", ours)}); break;
        case BRAKE_BIAS: rows.push_back({"Front brakes", text("%.0f%%", own * 100), text("%.0f%%", ours * 100)}); break;
        case GRIP: rows.push_back({"Tyre grip", text("%.2f", own), text("%.2f", ours)}); break;
        case STEERING: rows.push_back({"Steering angle", text("%.0f\xC2\xB0", own * 57.29578f), text("%.0f\xC2\xB0", ours * 57.29578f)}); break;
        case HANDBRAKE: rows.push_back({"Handbrake force", text("%.2f", own), text("%.2f", ours)}); break;
        case LAUNCH: rows.push_back({"Wheelspin", "100%", text("%.0f%%", own ? ours / own * 100 : 100)}); break;
        case GRIP_BALANCE: rows.push_back({"Grip at the front", text("%.0f%%", own * 100), text("%.0f%%", ours * 100)}); break;
        case GEARING:
            if (rows.size() < 2) rows.push_back({setting.field == VH_HANDLING_GEAR_RATIO(1) ? "1st gear" : "2nd gear", text("%.2f", own), text("%.2f", ours)});
            break;
        default: break;
        }
    }
    if (action == POWER) rows.push_back({"Engine power", "Stock", text("+%.0f", value)});
    else if (action == STIFFNESS) rows.push_back({"Springs", "Stock", text("+%.0f%%", value * 100)});
    else if (action == TANK) rows.push_back({"Nitrous", "x1", text("x%.0f", value + 1)});
    else if (action == DRIFT) {
        const drift::Stage& stage = drift::STAGES[(int)value - 1];
        rows.push_back({"Full lock in", "", text("%.1f s", stage.turn / drift::g_speed + 0.1f)});
        rows.push_back({"Lock left at 170 km/h", "", text("%.0f%%", drift::LockAt(stage, drift::FAST, 0) * 100)});
    } else if (const Page* page = action == NATIVE ? PageOf(g_shown.good) : nullptr) {
        std::string name = good.title;
        size_t number = name.find_last_of("+-");
        if (number != std::string::npos && number + 1 < name.size() && isdigit((unsigned char)name[number + 1])) rows.push_back({page->title, "Stock", name.substr(number)});
    }
    for (Row& row : rows) row = {maze::T(row.name), row.before == "Stock" ? maze::T(row.before) : maze::Number(row.before), maze::Number(row.after)};
    return rows;
}

std::vector<std::string> Wrap(const std::string& text, float size, float room, int font) {
    std::vector<std::string> lines;
    std::string line;
    for (size_t at = 0; at < text.size();) {
        size_t end = std::min(text.find(' ', at), text.size());
        std::string word = text.substr(at, end - at), longer = line.empty() ? word : line + " " + word;
        if (!line.empty() && getTextWidthFont(longer.c_str(), size, font) > room) lines.push_back(line), line = word;
        else line = longer;
        at = end + 1;
    }
    if (!line.empty()) lines.push_back(line);
    return lines;
}

uint32_t Faded(uint32_t colour, float share) { return (colour & 0xFFFFFF00) | (uint32_t)((colour & 0xFF) * share); }

// Every frame. On the left between the workshop's title and its price: the car's stats are on the right.
bool Draw(Vehicle car, ULONGLONG time) {
    if (!g_on || !g_until || time >= g_until) return false;
    if (!Standing(car)) {
        g_until = 0;
        return false;
    }
    float screen = WindowShape(), in = std::min(1.0f, std::min(time - g_since, g_until - time) / 200.0f);
    // Sizes in parts of the window's height, as the banner.
    const float x = 0.03f / screen, y = 0.17f, w = std::min(0.5f / screen, 0.34f), pad = 0.018f, left = x + pad / screen, room = w - 2 * pad / screen;
    constexpr float TITLE = 0.027f, BODY = 0.0205f, LINE = 0.028f, BADGE = 0.022f;
    struct Text { std::string text; float x, y, size; uint32_t colour; int align, font; };
    std::vector<Text> texts;
    struct Badge { float y; bool good; };
    std::vector<Badge> badges;
    float at = y + pad;
    auto write = [&](const std::string& text, float from, float size, float width, uint32_t colour, int font) {
        for (const std::string& line : Wrap(text, size, width, font)) texts.push_back({line, from, at, size, colour, 0, font}), at += size * 1.36f;
    };
    write(maze::T(g_shown.title), left, TITLE, room, 0xFFFFFFFF, 2);
    at += 0.005f;
    write(maze::T(g_shown.what), left, BODY, room, 0xE9DDF7FF, 0);
    const float indent = 0.032f / screen;
    for (bool good : {true, false}) {
        const std::string& text = good ? g_shown.plus : g_shown.minus;
        if (text.empty()) continue;
        at += 0.009f;
        badges.push_back({at, good});
        write(maze::T(text), left + indent, BODY, room - indent, 0xFFFFFFFF, 0);
    }
    std::vector<Row> rows = Rows(car);
    float line = 0;
    if (!rows.empty()) {
        at += 0.012f;
        line = at;
        at += 0.012f;
        for (const Row& row : rows) {
            texts.push_back({row.name, left, at, BODY, 0xCFC4E6FF, 0, 0});
            float right = left + room;
            texts.push_back({row.after, right, at, BODY, 0x62FFF2FF, 2, 0});
            if (!row.before.empty()) texts.push_back({row.before + "  >", right - getTextWidthFont(row.after.c_str(), BODY, 0) - 0.01f / screen, at, BODY, 0xCFC4E6FF, 2, 0});
            at += LINE;
        }
    }
    drawRect(x, y, w, at + pad * 0.7f - y, Faded(0x150F24D8, in));
    drawRect(x, y, w, 0.004f, Faded(0xFF4FB4FF, in));
    if (line) drawRect(left, line, room, 0.0015f, Faded(0xFFFFFF40, in));
    for (const Badge& badge : badges) {
        float side = BADGE / screen, bar = BADGE * 0.16f, middle = badge.y + BADGE * 0.56f;
        drawRect(left, middle - BADGE / 2, side, BADGE, Faded(badge.good ? 0x2FBF71FF : 0xE5484DFF, in));
        drawRect(left + side * 0.22f, middle - bar / 2, side * 0.56f, bar, Faded(0xFFFFFFFF, in));
        if (badge.good) drawRect(left + side / 2 - bar / screen / 2, middle - BADGE * 0.28f, bar / screen, BADGE * 0.56f, Faded(0xFFFFFFFF, in));
    }
    for (const Text& text : texts) {
        // The right side is lined up here, so it doesn't matter how the text functions do it.
        float from = text.align == 2 ? text.x - getTextWidthFont(text.text.c_str(), text.size, text.font) : text.x;
        drawTextFont(text.text.c_str(), from, text.y, text.size, Faded(text.colour, in), 0, text.font);
    }
    return true;
}

} // namespace panel
