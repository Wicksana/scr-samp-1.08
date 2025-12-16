#include <iostream>
#include "CTextureDatabaseRuntime.h"

// ฟังชั่น Add Texture หรือไฟล์นามสกุล .txt
void CTextureDatabaseRuntime::Load(const char* textureName) {
    Log("CTextureDatabaseRuntime::Load : %s", textureName);
    ((void (*)(const char*, int, int))(SA_ADDR(0x1BF244 + 1)))(textureName, 0, 5);
}
