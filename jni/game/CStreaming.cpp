#include "CStreaming.h"
#include <algorithm>
#include <functional>
#include <vector>
#include <iostream>

char pNewStreamingFiles[48 * (MAX_IMG_ARCHIVES + 2)]{0}; // A new char CStreaming::ms_files[48 * 8]; // 0 and 1 are used for player and something

void CStreaming::InjectHooks()
{
    Log("CStreaming::InjectHooks()");
    unProtect(g_libGTASA + 0x5CE80C);
    *(uintptr_t *)(g_libGTASA + 0x5CE80C) = (uintptr_t)pNewStreamingFiles;

    installJMPHook(g_libGTASA + 0x28E7B0, (uintptr_t)&CStreaming::InitImageList);
}

int CStreaming::AddImageToList(char const *pFileName, bool bNotPlayerImg)
{
    Log("CStreaming::AddImageToList : %s", pFileName);
    return CallFunction<int>(g_libGTASA + 0x28E7B0 + 1, pFileName, bNotPlayerImg);
}

int CStreaming::InitImageList(const char *a1, bool a2)
{
    for (unsigned char i = 0; i < (MAX_IMG_ARCHIVES + 2); ++i)
    {
        if (pNewStreamingFiles[48 * i + 0] == '\0')
        {
            strcpy(&pNewStreamingFiles[48 * i + 0], a1);
            pNewStreamingFiles[48 * i + 40] = a2;
            *(int *)(&pNewStreamingFiles[48 * i + 44]) = ((int (*)(const char *, bool))(g_libGTASA + 0x289BA0 + 1))(a1, a2);
            return i;
        }
    }

    return 0;
}