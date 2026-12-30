#pragma once
#include "core/SpriteId.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <limits>
#include <set>
#include <stdexcept>

namespace config {
using Json = nlohmann::json;

// The default JSON parser silently keeps the last occurrence of a key.
// Reject duplicates so a second sprite or enemy cannot replace the first.
inline Json read(std::istream& source, const std::string& path) try {
    std::vector<std::set<std::string>> keys;
    auto unique = [&](int, Json::parse_event_t event, Json& value) {
        using Event = Json::parse_event_t;
        if (event == Event::object_start)
            keys.emplace_back();
        if (event == Event::key && !keys.back().insert(value.get<std::string>()).second)
            throw std::runtime_error("Duplicate key " + value.dump());
        if (event == Event::object_end)
            keys.pop_back();
        return true;
    };
    auto data = Json::parse(source, unique);
    if (!data.is_object())
        throw std::runtime_error("Expected a JSON object");
    return data;
} catch (const std::exception& e) {
    throw std::runtime_error(path + ": " + e.what());
}

inline void fields(const Json& obj, std::initializer_list<const char*> names) {
    if (!obj.is_object())
        throw std::runtime_error("Expected an object");
    for (auto name : names)
        if (!obj.contains(name))
            throw std::runtime_error(std::string("Missing field ") + name);
    if (obj.size() != names.size())
        throw std::runtime_error("Unexpected field");
}

inline int integer(const Json& value, const char* name, int minimum = 0) {
    if (!value.is_number_unsigned() || value.get<uint64_t>() > std::numeric_limits<int>::max() ||
        value.get<int>() < minimum)
        throw std::runtime_error(std::string("Invalid integer for ") + name);
    return value.get<int>();
}

inline SpriteId sprite(const std::string& name) {
    auto it = std::ranges::find(spriteNames, name);
    if (it == spriteNames.end())
        throw std::runtime_error("Unknown sprite " + name);
    return static_cast<SpriteId>(it - spriteNames.begin());
}
} // namespace config
