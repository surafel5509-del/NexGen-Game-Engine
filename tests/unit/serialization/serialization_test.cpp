#include "nexgen/serialization/json.h"
#include "test_framework.h"

#include <string>

using namespace nexgen::core::serialization;

static bool jsonEq(const JsonValue& a, const JsonValue& b) {
    if (a.type != b.type) return false;
    switch (a.type) {
        case JsonValue::Type::Null:   return true;
        case JsonValue::Type::Bool:   return a.boolean == b.boolean;
        case JsonValue::Type::Number: return a.number == b.number;
        case JsonValue::Type::String: return a.str == b.str;
        case JsonValue::Type::Array:
            if (a.array.size() != b.array.size()) return false;
            for (size_t i = 0; i < a.array.size(); ++i)
                if (!jsonEq(a.array[i], b.array[i])) return false;
            return true;
        case JsonValue::Type::Object: {
            if (a.object.size() != b.object.size()) return false;
            for (const auto& kv : a.object) {
                const JsonValue* f = b.find(kv.first);
                if (!f) return false;
                if (!jsonEq(kv.second, *f)) return false;
            }
            return true;
        }
    }
    return false;
}

NEXGEN_TEST(json_roundtrip) {
    JsonValue v = JsonValue::objectValue();
    v["name"]  = JsonValue::stringValue("player");
    v["hp"]    = JsonValue::numberValue(100.0);
    v["alive"] = JsonValue::booleanValue(true);
    JsonValue arr = JsonValue::arrayValue();
    arr.push(JsonValue::numberValue(1.0));
    arr.push(JsonValue::numberValue(2.5));
    arr.push(JsonValue::stringValue("x"));
    v["tags"] = std::move(arr);
    v["nested"]      = JsonValue::objectValue();
    v["nested"]["x"] = JsonValue::numberValue(-3.0);

    std::string s = writeJson(v);
    JsonValue out;
    std::string err;
    NEXGEN_CHECK(parseJson(s, out, &err));
    NEXGEN_CHECK(jsonEq(v, out));
    NEXGEN_CHECK_EQ(out["name"].asString(), std::string("player"));
    NEXGEN_CHECK_EQ(out["hp"].asInt(), 100);
}

NEXGEN_TEST(json_parse_errors) {
    JsonValue out;
    NEXGEN_CHECK(!parseJson("{bad", out));
    NEXGEN_CHECK(!parseJson("[1,2,", out));
    NEXGEN_CHECK(!parseJson("\"unterminated", out));
}
