// ===========================================================================
// Root Gradle settings for the NextGen 2D Engine Android application.
// The C++ engine is built by CMake (host + NDK); Gradle only orchestrates the
// Android app and the native build via externalNativeBuild.
// ===========================================================================
pluginManagement {
    repositories {
        google()
        mavenCentral()
        gradlePluginPortal()
    }
}

dependencyResolutionManagement {
    repositoriesMode.set(RepositoriesMode.FAIL_ON_PROJECT_REPOS)
    repositories {
        google()
        mavenCentral()
    }
}

rootProject.name = "NextGen2DEngine"
include(":app")
project(":app").projectDir = file("platform/android/app")
