#pragma once

#include <jni.h>

#include <string>

#define EXCEPTION_CHECK(env) \
	if ((env)->ExceptionCheck()) \ 
	{ \
		(env)->ExceptionDescribe(); \
		(env)->ExceptionClear(); \
		return; \
	}

class CJavaWrapper
{
	jobject activity;

	jmethodID s_GetClipboardText;

	jmethodID s_ShowInputLayout;
	jmethodID s_HideInputLayout;

	jmethodID s_ShowClientSettings;
	jmethodID s_SetUseFullScreen;

	jmethodID s_MakeDialog;
	
	jmethodID s_showHud;
    jmethodID s_hideHud;
	jmethodID s_updateHudInfo;
	
	jmethodID s_showTabWindow;
	jmethodID s_setTabStat;
	
	
	jmethodID s_setPauseState;

	jmethodID s_showSpeed;
    jmethodID s_hideSpeed;
	jmethodID s_updateSpeedInfo;
	jmethodID s_showphone;
	jmethodID s_hidephone;
	jmethodID s_posttwitter;
	jmethodID s_notification;
	jmethodID s_showWelcome;
	
public:
	JNIEnv* GetEnv();

	std::string GetClipboardString();

	void ShowInputLayout();
	void HideInputLayout();

	void ShowClientSettings();
	void SetUseFullScreen(int b);
	
	void MakeDialog(int dialogId, int dialogTypeId, char* caption, char* content, char* leftBtnText, char* rightBtnText); // Диалоги
	
	void UpdateHudInfo(int health, int armour, int weaponid, int ammo, int ammoinclip, int money, int wanted);
	void ShowHud();
    void HideHud();

	void UpdateSpeedInfo(int speed, int fuel, int hp, int mileage, int engine, int light, int belt, int lock);
	void ShowSpeed();
    void HideSpeed();
	
	void ShowTabWindow();
	void SetTabStat(int id, char* name, int score, int ping);
	
	void SetPauseState(bool a1);
	void ShowWelcome(bool a);
	void ShowPhone();
	void HidePhone();
	void PostTwitter(const char* msg, int duration, const char* url, const char* playername);
	void ShowNotification(int delay, const char* name, const char* msg, const char* url);
	CJavaWrapper(JNIEnv* env, jobject activity);
	~CJavaWrapper();
};

extern CJavaWrapper* g_pJavaWrapper;