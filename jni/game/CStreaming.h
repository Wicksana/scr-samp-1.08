#pragma once

#include <cassert>
#include "../main.h"
#include "./RW/common.h"
#include "../util/armhook.h"
#include "../util/CJavaWrapper.h"

class CStreaming
{
public:
    static void InjectHooks();
    static int AddImageToList(const char *name, bool b);

    static int InitImageList(const char *a1, bool a2);
};
