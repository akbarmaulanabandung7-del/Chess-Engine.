#include <jni.h>
#include <string>

extern "C"
JNIEXPORT jstring JNICALL
Java_com_akbar_chessengine_MainActivity_nativeGetEngineName(
    JNIEnv* env,
    jobject
) {
    std::string name = "Akbar Chess Engine";
    return env->NewStringUTF(name.c_str());
}
