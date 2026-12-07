#ifndef NEXGEN_CORE_VERSION_H
#define NEXGEN_CORE_VERSION_H

#include <cstdint>
#include <string>
#include <string_view>

namespace nexgen {
namespace core {

// ---------------------------------------------------------------------------
// Semantic Versioning (SemVer 2.0.0) representation for the engine.
//
// - Precedence follows SemVer: major.minor.patch, with pre-release identifiers
//   sorted by dot-separated components (numeric identifiers compared
//   numerically, otherwise lexically).  A pre-release version has *lower*
//   precedence than the associated release.
// - Build metadata (+x) is stored but NEVER participates in precedence or
//   equality, exactly as the spec requires.
// - Version::current() is the single compiled-in source of truth for the
//   engine release.  The JNI bridge, editor, and build scripts all derive the
//   displayed version from it, so we never drift.
// ---------------------------------------------------------------------------
struct Version {
    uint16_t major = 0;
    uint16_t minor = 0;
    uint16_t patch = 0;
    std::string pre_release;     // e.g. "alpha", "rc.1"  (no leading '-')
    std::string build_metadata;  // e.g. "git.abc1234"    (no leading '+')

    Version() = default;
    Version(uint16_t maj, uint16_t min, uint16_t pat,
            std::string pre = {}, std::string meta = {});

    // --- Comparison (full SemVer precedence) ---
    bool operator==(const Version& o) const;
    bool operator!=(const Version& o) const { return !(*this == o); }
    bool operator< (const Version& o) const;
    bool operator> (const Version& o) const { return o < *this; }
    bool operator<=(const Version& o) const { return !(o < *this); }
    bool operator>=(const Version& o) const { return !(*this < o); }

    // Full SemVer string, e.g. "0.1.0-alpha+git.abc".
    std::string toString() const;
    // major.minor.patch only, e.g. "0.1.0".
    std::string toShortString() const;

    // Parses a SemVer string. Returns false (and leaves *this untouched) on any
    // malformed input; returns true and assigns on success.
    bool fromString(std::string_view str);

    // The compiled engine version. Bump the constants below on each release.
    static Version current();
};

} // namespace core
} // namespace nexgen

#endif // NEXGEN_CORE_VERSION_H
