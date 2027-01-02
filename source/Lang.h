// The mod's texts in the language the game is set to. English is in the code; Texts.h has the others, made from lang/*.txt.
// Numbers don't matter when a text is looked up: "Camber -3" is found as "Camber #" and gets its -3 back.
#pragma once
#include <cstdint>
#include <cstring>
#include <iterator>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace maze {

enum Language { ENGLISH, POLISH, GERMAN, FRENCH, SPANISH, PORTUGUESE, VIETNAMESE, LANGUAGE_COUNT };
struct Translation { const char* english; const char* text[LANGUAGE_COUNT - 1]; };
#include "Texts.h"
constexpr const char* LANGUAGE_CODES[LANGUAGE_COUNT] = {"en", "pl", "de", "fr", "es", "pt", "vi"};
inline int g_language = ENGLISH;
#ifdef MAZE_MISSING
inline std::set<std::string> g_missing; // only in the tests
#endif

// The text with # for each number, and the numbers. "-3", "+2.5" and "1.5.0" are one number each; the 12 of "Flat-12" has no sign.
inline std::string Pattern(std::string_view text, std::vector<std::string>* numbers) {
    auto digit = [&](size_t i) { return i < text.size() && text[i] >= '0' && text[i] <= '9'; };
    auto letter = [&](size_t i) { return (text[i] | 32) >= 'a' && (text[i] | 32) <= 'z'; };
    std::string out;
    for (size_t i = 0; i < text.size();) {
        const bool sign = (text[i] == '+' || text[i] == '-') && digit(i + 1) && (i == 0 || !(letter(i - 1) || digit(i - 1)));
        if (!sign && !digit(i)) { out += text[i++]; continue; }
        const size_t from = i++;
        while (digit(i) || ((text[i < text.size() ? i : 0] == '.' || text[i < text.size() ? i : 0] == ',') && i < text.size() && digit(i + 1))) i++;
        numbers->push_back(std::string(text.substr(from, i - from)));
        out += '#';
    }
    return out;
}

// 2.5 is 2,5 in the other languages, but a version like 1.5.0 stays, and so does 1.540 with its thousands.
inline std::string Number(std::string number) {
    const size_t dot = number.find('.');
    size_t digits = 0;
    while (dot != std::string::npos && dot + 1 + digits < number.size() && isdigit((unsigned char)number[dot + 1 + digits])) digits++;
    if (g_language != ENGLISH && dot != std::string::npos && digits != 3 && number.find('.', dot + 1) == std::string::npos) number[dot] = ',';
    return number;
}

// The text in the game's language, or as it is when there's no translation.
inline std::string T(const std::string& english) {
    if (g_language <= ENGLISH || g_language >= LANGUAGE_COUNT) return english;
    static const std::unordered_map<std::string_view, const Translation*> table = [] {
        std::unordered_map<std::string_view, const Translation*> all;
        for (const Translation& entry : TEXTS) all.emplace(entry.english, &entry);
        return all;
    }();
    std::vector<std::string> numbers;
    const auto found = table.find(Pattern(english, &numbers));
#ifdef MAZE_MISSING
    if (found == table.end()) g_missing.insert(english);
#endif
    if (found == table.end()) return english;
    std::string out;
    size_t next = 0;
    for (const char* at = found->second->text[g_language - 1]; *at; at++) {
        if (*at == '#' && next < numbers.size()) out += Number(numbers[next++]);
        else if (*at == '{' && at[1] >= '1' && at[1] <= '9' && at[2] == '}' && (size_t)(at[1] - '1') < numbers.size()) out += Number(numbers[at[1] - '1']), at += 2;
        else out += *at;
    }
    return out;
}

// The language of the game's own texts, by letters and short words of each language. The game's own number for it means
// nothing we know in this build. Italian is here only so it isn't taken for French or Portuguese.
inline int GuessLanguage(const std::vector<uint32_t>& labels, std::string* why = nullptr) {
    struct Signs { int language; const char* code; std::vector<const char*> all; };
    static const Signs SIGNS[] = {
        {POLISH, "pl", {"ł", "Ł", "ą", "ę", "ś", "Ś", "ż", "Ż", "ź", "ć", "ń"}},
        {GERMAN, "de", {"ä", "ö", "ü", "Ä", "Ö", "Ü", "ß", " und ", " für ", " der ", " die "}},
        {FRENCH, "fr", {"ê", "è", "œ", " les ", " des ", " du ", " et ", " votre ", " d'", " l'"}},
        {SPANISH, "es", {"ñ", "¿", "¡", "ción", " el ", " los ", " las ", " del ", " y "}},
        {PORTUGUESE, "pt", {"ã", "õ", "ção", " do ", " dos ", " da ", " das ", " em ", " os "}},
        {VIETNAMESE, "vi", {"đ", "ư", "ơ", "ạ", "ả", "ấ", "ầ", "ế", "ề", "ệ", "ị", "ọ", "ố", "ồ", "ộ", "ớ", "ờ", "ứ", "ừ", "ự"}},
        {ENGLISH, "it", {" di ", " il ", " della ", " gli ", "zione", " è ", " le ", " da "}},
    };
    int best = 0, language = ENGLISH;
    std::vector<int> found(std::size(SIGNS));
    for (uint32_t label : labels) {
        char raw[512] = {};
        if (textLabelGet(label, raw, sizeof(raw)) <= 0) continue;
        raw[sizeof(raw) - 1] = 0;
        const std::string text = " " + std::string(raw) + " ";
        for (size_t i = 0; i < std::size(SIGNS); i++) {
            for (const char* sign : SIGNS[i].all) {
                for (size_t at = text.find(sign); at != std::string::npos; at = text.find(sign, at + 1)) found[i]++;
            }
        }
    }
    for (size_t i = 0; i < std::size(SIGNS); i++) {
        if (why) *why += (i ? " " : "") + std::string(SIGNS[i].code) + " " + std::to_string(found[i]);
        if (found[i] > best) best = found[i], language = SIGNS[i].language;
    }
    return best >= 5 ? language : ENGLISH;
}

} // namespace maze
