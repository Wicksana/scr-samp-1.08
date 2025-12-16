#pragma once
#include "gui/gui.h"

class CButtonPanel
{
	friend class CGUI;
public:
	CButtonPanel();
	~CButtonPanel() {};

	void SetPosition(float posX, float posY);
	void SetButtonSize(float sizeX, float sizeY);

protected:
	void Render();

public:
	void Show(bool bShow) { m_bIsActive = bShow; }
	
private:
	bool 		m_bIsActive;
	bool 		m_bIsExtraShow;

	float 		m_fPosX;
	float 		m_fPosY;
	float 		m_fSizeX;
	float 		m_fSizeY;
};
