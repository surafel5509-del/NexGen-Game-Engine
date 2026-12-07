// ===========================================================================
// NexGen 2D Engine — JNI bridge (Android)
// ---------------------------------------------------------------------------
// This translation unit is compiled ONLY as part of the Android build
// (platform/android/jni/CMakeLists.txt), using the NDK toolchain, which makes
// <jni.h> available on the include path.  It is intentionally kept tiny and
// free of Android-Java types beyond the JNI types, so the engine core never
// depends on JNI.
//
// Each exported function follows the JNI naming convention
//   Java_<fully_qualified_class>_<method>
// and is wrapped in extern "C" with JNIEXPORT/JNICALL for the correct ABI.
// ===========================================================================

#include <jni.h>
#include <string>

#include "nexgen/core/version.h"
#include "nexgen/core/engine.h"
#include "nexgen/core/logging.h"

using namespace nexgen::core;

// The engine is a singleton on the native side; the JVM side talks to it
// through com.nexgen.engine.EngineBridge.
static Engine& engine() { return Engine::instance(); }

extern "C" {

JNIEXPORT jstring JNICALL
Java_com_nexgen_engine_EngineBridge_getEngineVersion(JNIEnv* env, jclass /*clazz*/) {
    return env->NewStringUTF(Version::current().toString().c_str());
}

JNIEXPORT jstring JNICALL
Java_com_nexgen_engine_EngineBridge_getEngineName(JNIEnv* env, jclass /*clazz*/) {
    return env->NewStringUTF("NextGen 2D Engine");
}

JNIEXPORT jboolean JNICALL
Java_com_nexgen_engine_EngineBridge_isInitialized(JNIEnv* /*env*/, jclass /*clazz*/) {
    return engine().isRunning() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_com_nexgen_engine_EngineBridge_initialize(JNIEnv* /*env*/, jclass /*clazz*/) {
    return engine().initialize() ? JNI_TRUE : JNI_FALSE;
}

} // extern "C"
