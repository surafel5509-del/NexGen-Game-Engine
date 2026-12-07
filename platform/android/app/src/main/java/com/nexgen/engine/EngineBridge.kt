package com.nexgen.engine

/**
 * Native bridge to the C++ NexGen engine.
 *
 * Loads `libnexgen_engine.so` (built from platform/android/jni) and exposes the
 * JNI methods declared in engine_jni.cpp.  All native methods are `external`
 * and live on the companion object so they are called as
 * `EngineBridge.getEngineVersion()` from Kotlin.
 */
object EngineBridge {

    init {
        // Loaded once, when the class is first touched.  The SO is produced by
        // the CMake/NDK build and packaged into the APK by Gradle.
        System.loadLibrary("nexgen_engine")
    }

    external fun getEngineVersion(): String
    external fun getEngineName(): String
    external fun isInitialized(): Boolean
    external fun initialize(): Boolean
}
