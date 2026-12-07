#include "nexgen/core/version.h"

#include <cctype>
#include <sstream>

namespace nexgen {
namespace core {

namespace {

// --- Current compiled-in engine release (SemVer) ---
// Bump per the release process.  Pre-release ("alpha") communicates that this
// is the Phase-1 foundation, not a feature-complete product.
constexpr uint16_t kCurrentMajor = 0;
constexpr uint16_t kCurrentMinor = 1;
constexpr uint16_t kCurrentPatch = 0;
constexpr char kCurrentPreRelease[]   = "alpha";
constexpr char kCurrentBuildMetadata[] = "";

inline bool is_digit(char c) { return c >= '0' && c <= '9'; }

} // namespace

Version::Version(uint16_t maj, uint16_t min, uint16_t pat,
                 std::string pre, std::string meta)
    : major(maj), minor(min), patch(pat),
      pre_release(std::move(pre)), build_metadata(std::move(meta)) {}

bool Version::operator==(const Version& o) const {
    // Build metadata is intentionally excluded from equality (SemVer §11).
    return major == o.major && minor == o.minor && patch == o.patch &&
           pre_release == o.pre_release;
}

bool Version::operator<(const Version& o) const {
    if (major != o.major) return major < o.major;
    if (minor != o.minor) return minor < o.minor;
    if (patch != o.patch) return patch < o.patch;

    // Precedence rules (SemVer §11):
    //   - no pre-release  > any pre-release
    //   - both empty       => equal
    const bool aPre = !pre_release.empty();
    const bool bPre = !o.pre_release.empty();
    if (aPre && !bPre) return true;
    if (!aPre && bPre) return false;
    if (!aPre && !bPre) return false;
    // Both have pre-release: lexicographic comparison of identifiers.
    return pre_release < o.pre_release;
}

std::string Version::toString() const {
    std::ostringstream os;
    os << major << '.' << minor << '.' << patch;
    if (!pre_release.empty())     os << '-' << pre_release;
    if (!build_metadata.empty())  os << '+' << build_metadata;
    return os.str();
}

std::string Version::toShortString() const {
    std::ostringstream os;
    os << major << '.' << minor << '.' << patch;
    return os.str();
}

bool Version::fromString(std::string_view str) {
    Version tmp;
    const size_t n = str.size();
    size_t i = 0;

    auto read_number = [&](uint16_t& out) -> bool {
        if (i >= n || !is_digit(str[i])) return false;
        // SemVer: numeric identifiers MUST NOT contain leading zeroes
        // ("0" is valid, "01" is not).
        if (str[i] == '0' && (i + 1 < n) && is_digit(str[i + 1])) return false;
        uint32_t val = 0;
        while (i < n && is_digit(str[i])) {
            val = val * 10u + static_cast<uint32_t>(str[i] - '0');
            if (val > 65535u) return false; // would overflow uint16_t
            ++i;
        }
        out = static_cast<uint16_t>(val);
        return true;
    };

    if (!read_number(tmp.major)) return false;
    if (i >= n || str[i++] != '.') return false;
    if (!read_number(tmp.minor)) return false;
    if (i >= n || str[i++] != '.') return false;
    if (!read_number(tmp.patch)) return false;

    if (i < n && str[i] == '-') {
        ++i;
        const size_t start = i;
        while (i < n && str[i] != '+') ++i;
        tmp.pre_release.assign(str.substr(start, i - start));
    }
    if (i < n && str[i] == '+') {
        ++i;
        const size_t start = i;
        while (i < n) ++i;
        tmp.build_metadata.assign(str.substr(start, i - start));
    }
    if (i != n) return false; // trailing garbage

    *this = std::move(tmp);
    return true;
}

Version Version::current() {
    return Version(kCurrentMajor, kCurrentMinor, kCurrentPatch,
                   kCurrentPreRelease, kCurrentBuildMetadata);
}

} // namespace core
} // namespace nexgen
