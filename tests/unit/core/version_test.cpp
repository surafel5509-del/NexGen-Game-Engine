#include "nexgen/core/version.h"
#include "test_framework.h"

#include <string>

NEXGEN_TEST(version_current_is_semver) {
    auto v = nexgen::core::Version::current();
    NEXGEN_CHECK_EQ(v.major, 0);
    NEXGEN_CHECK_EQ(v.minor, 1);
    NEXGEN_CHECK_EQ(v.patch, 0);
    NEXGEN_CHECK_EQ(v.pre_release, std::string("alpha"));
    NEXGEN_CHECK(v.toString().rfind("0.1.0", 0) == 0);
    NEXGEN_CHECK_EQ(v.toShortString(), std::string("0.1.0"));
}

NEXGEN_TEST(version_ordering) {
    using V = nexgen::core::Version;
    NEXGEN_CHECK(V(1, 0, 0) >  V(0, 9, 9));
    NEXGEN_CHECK(V(0, 1, 0) <  V(0, 1, 1));
    NEXGEN_CHECK(V(1, 2, 3) == V(1, 2, 3));
    NEXGEN_CHECK(V(1, 0, 0, "alpha") < V(1, 0, 0));        // pre-release < release
    NEXGEN_CHECK(V(1, 0, 0, "alpha") < V(1, 0, 0, "beta"));
    NEXGEN_CHECK(V(1, 0, 0) > V(1, 0, 0, "rc.1"));
    // Build metadata must NOT affect equality.
    NEXGEN_CHECK(V(1, 0, 0, "", "git.aaa") == V(1, 0, 0, "", "git.bbb"));
}

NEXGEN_TEST(version_parse_valid) {
    using V = nexgen::core::Version;
    V v;
    NEXGEN_CHECK(v.fromString("1.2.3"));
    NEXGEN_CHECK_EQ(v.major, 1);
    NEXGEN_CHECK_EQ(v.minor, 2);
    NEXGEN_CHECK_EQ(v.patch, 3);

    V w;
    NEXGEN_CHECK(w.fromString("2.0.0-rc.1+build.5"));
    NEXGEN_CHECK_EQ(w.major, 2);
    NEXGEN_CHECK_EQ(w.minor, 0);
    NEXGEN_CHECK_EQ(w.patch, 0);
    NEXGEN_CHECK_EQ(w.pre_release, std::string("rc.1"));
    NEXGEN_CHECK_EQ(w.build_metadata, std::string("build.5"));
    NEXGEN_CHECK_EQ(w.toString(), std::string("2.0.0-rc.1+build.5"));

    V z;
    NEXGEN_CHECK(z.fromString("10.20.30"));
    NEXGEN_CHECK_EQ(z.major, 10);
    NEXGEN_CHECK_EQ(z.minor, 20);
    NEXGEN_CHECK_EQ(z.patch, 30);
}

NEXGEN_TEST(version_parse_invalid) {
    using V = nexgen::core::Version;
    V v;
    NEXGEN_CHECK(!v.fromString(""));
    NEXGEN_CHECK(!v.fromString("1.2"));
    NEXGEN_CHECK(!v.fromString("a.b.c"));
    NEXGEN_CHECK(!v.fromString("1.2.3.4"));
    NEXGEN_CHECK(!v.fromString("1.2.x"));
    NEXGEN_CHECK(!v.fromString("001.2.3"));   // leading zeros not allowed by SemVer
    // On failure the object must be left untouched (default 0.0.0).
    NEXGEN_CHECK_EQ(v.major, 0);
    NEXGEN_CHECK_EQ(v.minor, 0);
    NEXGEN_CHECK_EQ(v.patch, 0);
}
