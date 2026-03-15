import com.android.build.api.dsl.Packaging

plugins {
    alias(libs.plugins.android.application)
    alias(libs.plugins.kotlin.android)
}

// 包名
var DL_APPLICATION_ID = "com.dl.dl_chess"
// 目标项目名字
var DL_PROJECT_NAME = "dl_chess"
// 实际显示的应用名字
var DL_APP_NAME = "dl中国象棋"

android {
    signingConfigs {
        create("release") {
            storeFile = file("D:\\dl\\build\\android\\key")
            storePassword = "123456"
            keyPassword = "123456"
            keyAlias = "dl"
        }
    }
    namespace = DL_APPLICATION_ID
    compileSdk = 36

    android {
        ndkVersion = "29.0.14033849" // e.g.,  ndkVersion "21.3.6528147"
    }
    defaultConfig {
        applicationId = DL_APPLICATION_ID
        minSdk = 29
        targetSdk = 35
        versionCode = 1
        versionName = "1.0"

        testInstrumentationRunner = "androidx.test.runner.AndroidJUnitRunner"
        externalNativeBuild {
            cmake {
                cppFlags += "-std=c++23"
            }
        }
    }

    buildTypes {
        debug{
            buildConfigField("String", "DL_PROJECT_NAME", "\"${DL_PROJECT_NAME}\"")
            resValue("string", "DL_PROJECT_NAME", DL_PROJECT_NAME)
            resValue("string", "DL_APP_NAME", DL_APP_NAME)
        }
        release {
            buildConfigField("String", "DL_PROJECT_NAME", "\"${DL_PROJECT_NAME}\"")
            resValue("string", "DL_PROJECT_NAME", DL_PROJECT_NAME)
            resValue("string", "DL_APP_NAME", DL_APP_NAME)

            isMinifyEnabled = false
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
            signingConfig = signingConfigs.getByName("release")
        }
    }
    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
    }
    kotlinOptions {
        jvmTarget = "11"
    }
    buildFeatures {
        prefab = true
        buildConfig = true
    }
    externalNativeBuild {
        cmake {
            path = file("../../../CMakeLists.txt")
            version = "3.31.6"
        }
    }
    sourceSets {
        getByName("main"){
            assets.srcDirs("../../../project/$DL_PROJECT_NAME/res")
        }
    }

    // Native 库专属规则
    packaging {
        jniLibs {
            excludes += "lib/x86/**"
            excludes += "lib/x86_64/**"
            excludes += "lib/armeabi-v7a/**"

            excludes += "lib/arm64-v8a/libdl_chess_server.so"
            excludes += "lib/arm64-v8a/libdl_editor.so"
            excludes += "lib/arm64-v8a/libdl_midi.so"
            excludes += "lib/arm64-v8a/libdl_snake.so"
            excludes += "lib/arm64-v8a/libdl_test.so"
            excludes += "lib/arm64-v8a/libHistorySim.so"
            //keepDebugSymbols += "lib/arm64-v8a/lib$DL_PROJECT_NAME.so"
        }
    }
}

dependencies {

    implementation(libs.androidx.core.ktx)
    implementation(libs.androidx.appcompat)
    implementation(libs.material)
    implementation(libs.androidx.games.activity)
    testImplementation(libs.junit)
    androidTestImplementation(libs.androidx.junit)
    androidTestImplementation(libs.androidx.espresso.core)
}