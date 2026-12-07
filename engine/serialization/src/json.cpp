#include "nexgen/serialization/json.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

namespace nexgen {
namespace core {
namespace serialization {

const JsonValue* JsonValue::find(const std::string& key) const {
    if (type != Type::Object) return nullptr;
    for (const auto& kv : object)
        if (kv.first == key) return &kv.second;
    return nullptr;
}

JsonValue& JsonValue::operator[](const std::string& key) {
    if (type == Type::Null) type = Type::Object;
    for (auto& kv : object)
        if (kv.first == key) return kv.second;
    object.emplace_back(key, JsonValue{});
    return object.back().second;
}

void JsonValue::push(const JsonValue& v) {
    if (type == Type::Null) type = Type::Array;
    array.push_back(v);
}

size_t JsonValue::size() const {
    if (type == Type::Array)  return array.size();
    if (type == Type::Object) return object.size();
    return 0;
}

JsonValue JsonValue::nullValue()    { return JsonValue{}; }
JsonValue JsonValue::booleanValue(bool b) { JsonValue v; v.type = Type::Bool;  v.boolean = b; return v; }
JsonValue JsonValue::numberValue(double n) { JsonValue v; v.type = Type::Number; v.number = n; return v; }
JsonValue JsonValue::stringValue(const std::string& s) { JsonValue v; v.type = Type::String; v.str = s; return v; }
JsonValue JsonValue::arrayValue()  { JsonValue v; v.type = Type::Array;  return v; }
JsonValue JsonValue::objectValue() { JsonValue v; v.type = Type::Object; return v; }

// ----------------------------- Writer --------------------------------------
namespace {
void writeStringEscaped(std::string& out, const std::string& s) {
    out.push_back('"');
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b";  break;
            case '\f': out += "\\f";  break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x",
                                  static_cast<unsigned>(static_cast<unsigned char>(c)));
                    out += buf;
                } else {
                    out.push_back(c);
                }
        }
    }
    out.push_back('"');
}

void writeValue(std::string& out, const JsonValue& v) {
    switch (v.type) {
        case JsonValue::Type::Null:   out += "null"; break;
        case JsonValue::Type::Bool:   out += v.boolean ? "true" : "false"; break;
        case JsonValue::Type::Number: {
            char buf[32];
            std::snprintf(buf, sizeof(buf), "%.17g", v.number);
            out += buf;
            break;
        }
        case JsonValue::Type::String: writeStringEscaped(out, v.str); break;
        case JsonValue::Type::Array: {
            out.push_back('[');
            for (size_t i = 0; i < v.array.size(); ++i) {
                if (i) out.push_back(',');
                writeValue(out, v.array[i]);
            }
            out.push_back(']');
            break;
        }
        case JsonValue::Type::Object: {
            out.push_back('{');
            for (size_t i = 0; i < v.object.size(); ++i) {
                if (i) out.push_back(',');
                writeStringEscaped(out, v.object[i].first);
                out.push_back(':');
                writeValue(out, v.object[i].second);
            }
            out.push_back('}');
            break;
        }
    }
}
} // namespace

std::string writeJson(const JsonValue& v) {
    std::string out;
    writeValue(out, v);
    return out;
}

// ----------------------------- Parser --------------------------------------
namespace {
struct Parser {
    const std::string& text;
    size_t i = 0;
    std::string* err;

    explicit Parser(const std::string& t, std::string* e) : text(t), err(e) {}

    [[noreturn]] void fail(const std::string& msg) {
        if (err) *err = msg;
        throw std::runtime_error(msg);
    }

    void skipWs() {
        while (i < text.size()) {
            char c = text[i];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') ++i;
            else break;
        }
    }

    char peek() {
        if (i >= text.size()) fail("unexpected end of input");
        return text[i];
    }

    char next() {
        if (i >= text.size()) fail("unexpected end of input");
        return text[i++];
    }

    JsonValue parseValue() {
        skipWs();
        char c = peek();
        switch (c) {
            case '{': return parseObject();
            case '[': return parseArray();
            case '"': return parseString();
            case 't': case 'f': return parseBool();
            case 'n': return parseNull();
            default:
                if (c == '-' || (c >= '0' && c <= '9')) return parseNumber();
                fail("unexpected character in value");
        }
        return JsonValue{}; // unreachable
    }

    JsonValue parseObject() {
        JsonValue v = JsonValue::objectValue();
        next(); // '{'
        skipWs();
        if (peek() == '}') { next(); return v; }
        while (true) {
            skipWs();
            if (peek() != '"') fail("expected string key in object");
            JsonValue key = parseString();
            skipWs();
            if (next() != ':') fail("expected ':' after object key");
            JsonValue val = parseValue();
            v.object.emplace_back(key.str, std::move(val));
            skipWs();
            char c = next();
            if (c == '}') break;
            if (c != ',') fail("expected ',' or '}' in object");
        }
        return v;
    }

    JsonValue parseArray() {
        JsonValue v = JsonValue::arrayValue();
        next(); // '['
        skipWs();
        if (peek() == ']') { next(); return v; }
        while (true) {
            v.array.push_back(parseValue());
            skipWs();
            char c = next();
            if (c == ']') break;
            if (c != ',') fail("expected ',' or ']' in array");
        }
        return v;
    }

    JsonValue parseString() {
        JsonValue v;
        v.type = JsonValue::Type::String;
        next(); // opening quote
        std::string& s = v.str;
        while (true) {
            if (i >= text.size()) fail("unterminated string");
            char c = text[i++];
            if (c == '"') break;
            if (c == '\\') {
                if (i >= text.size()) fail("unterminated escape");
                char e = text[i++];
                switch (e) {
                    case '"':  s.push_back('"');  break;
                    case '\\': s.push_back('\\'); break;
                    case '/':  s.push_back('/');  break;
                    case 'b':  s.push_back('\b'); break;
                    case 'f':  s.push_back('\f'); break;
                    case 'n':  s.push_back('\n'); break;
                    case 'r':  s.push_back('\r'); break;
                    case 't':  s.push_back('\t'); break;
                    case 'u': {
                        if (i + 4 > text.size()) fail("bad \\u escape");
                        // Minimal handling: decode as Latin-1 byte (engine names are ASCII in practice).
                        int cp = std::strtol(text.substr(i, 4).c_str(), nullptr, 16);
                        i += 4;
                        s.push_back(static_cast<char>(cp & 0xFF));
                        break;
                    }
                    default: fail("invalid escape");
                }
            } else if (static_cast<unsigned char>(c) < 0x20) {
                fail("control character in string");
            } else {
                s.push_back(c);
            }
        }
        return v;
    }

    JsonValue parseBool() {
        if (text.compare(i, 4, "true") == 0) { i += 4; return JsonValue::booleanValue(true); }
        if (text.compare(i, 5, "false") == 0) { i += 5; return JsonValue::booleanValue(false); }
        fail("invalid literal");
        return JsonValue{};
    }

    JsonValue parseNull() {
        if (text.compare(i, 4, "null") == 0) { i += 4; return JsonValue::nullValue(); }
        fail("invalid literal");
        return JsonValue{};
    }

    JsonValue parseNumber() {
        size_t start = i;
        if (peek() == '-') next();
        while (i < text.size() && (std::isdigit(static_cast<unsigned char>(text[i])) || text[i] == '.' ||
                                   text[i] == 'e' || text[i] == 'E' || text[i] == '+' || text[i] == '-'))
            ++i;
        JsonValue v;
        v.type = JsonValue::Type::Number;
        v.number = std::strtod(text.substr(start, i - start).c_str(), nullptr);
        return v;
    }
};
} // namespace

bool parseJson(const std::string& text, JsonValue& out, std::string* err) {
    try {
        Parser p(text, err);
        p.skipWs();
        out = p.parseValue();
        p.skipWs();
        if (p.i != text.size()) {
            if (err) *err = "trailing characters after JSON value";
            return false;
        }
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

} // namespace serialization
} // namespace core
} // namespace nexgen
