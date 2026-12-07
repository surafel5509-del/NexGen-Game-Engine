#ifndef NEXGEN_SERIALIZATION_JSON_H
#define NEXGEN_SERIALIZATION_JSON_H

#include <string>
#include <vector>
#include <utility>

namespace nexgen {
namespace core {
namespace serialization {

// A minimal, self-contained JSON value supporting the subset needed by the
// engine (objects, arrays, strings, numbers, bool, null). Objects preserve
// insertion order. Sufficient for scene/project serialization; not a general
// JSON5/streaming library (per "avoid premature complexity").
struct JsonValue {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;

    bool     boolean = false;
    double   number  = 0.0;
    std::string str;
    std::vector<JsonValue> array;
    std::vector<std::pair<std::string, JsonValue>> object;

    bool isNull()   const { return type == Type::Null; }
    bool isBool()   const { return type == Type::Bool; }
    bool isNumber() const { return type == Type::Number; }
    bool isString() const { return type == Type::String; }
    bool isArray()  const { return type == Type::Array; }
    bool isObject() const { return type == Type::Object; }

    bool                 asBool()   const { return boolean; }
    double               asNumber() const { return number; }
    int                  asInt()    const { return static_cast<int>(number); }
    const std::string&   asString() const { return str; }
    const std::vector<JsonValue>& asArray() const { return array; }

    const JsonValue* find(const std::string& key) const;
    JsonValue& operator[](const std::string& key); // ensures Object, returns ref
    void push(const JsonValue& v);                  // append to Array
    size_t size() const;                            // array/object length

    static JsonValue nullValue();
    static JsonValue booleanValue(bool b);
    static JsonValue numberValue(double n);
    static JsonValue stringValue(const std::string& s);
    static JsonValue arrayValue();
    static JsonValue objectValue();
};

// Compact (no insignificant whitespace) serialization.
std::string writeJson(const JsonValue& v);

// Parse `text`. On failure returns false and (if err != null) sets *err.
bool parseJson(const std::string& text, JsonValue& out, std::string* err = nullptr);

} // namespace serialization
} // namespace core
} // namespace nexgen

#endif // NEXGEN_SERIALIZATION_JSON_H
