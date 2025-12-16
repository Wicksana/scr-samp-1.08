#pragma once

#include <cassert>
#include "../main.h"
#include "../util/armhook.h"

class CTextureDatabaseRuntime {

public:
    // ฟังก์ชันสำหรับเพิ่มเท็กซ์เจอร์หรือไฟล์นามสกุล .txt
    static void Load(const char* textureName);
};

