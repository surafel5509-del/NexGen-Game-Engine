# ProGuard rules for the NextGen 2D Engine app.
# Phase 1: minification is disabled, so this file is intentionally minimal.
# Native methods must never be stripped/obfuscated (JNI relies on exact names).
-keepclasseswithmembernames class * {
    native <methods>;
}
