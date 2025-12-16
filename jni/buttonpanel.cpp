#include "main.h"
#include "buttonpanel.h"
#include "buttonpanelex.h"
#include "scoreboard.h"
#include "dialog.h"
#include "chatwindow.h"
#include "CSettings.h"
#include "game/game.h"
#include "net/netgame.h"

extern CGUI *pGUI;
extern CButtonPanelEx *pButtonPanelEx;
extern CScoreBoard *pScoreBoard;
extern CDialogWindow *pDialogWindow;
extern CChatWindow *pChatWindow;
extern CSettings *pSettings;
extern CGame *pGame;
extern CNetGame *pNetGame;
bool m_bPassengerDriveByMode;

extern char szDialogInputBuffer[512];

CButtonPanel::CButtonPanel() 
{
	Log(OBFUSCATE("[ButtonPanel]: Initializing.."));
	m_bIsActive = false;
	m_bIsExtraShow = false;

	SetPosition(10.0f, 365.0f);
    SetButtonSize(85.0f, 67.0f);
	Log(OBFUSCATE("[ButtonPanel]: Initialized."));
}

void CButtonPanel::SetPosition(float posX, float posY)
{
	m_fPosX = pGUI->ScaleX(posX);
	m_fPosY = pGUI->ScaleY(posY);
	Log(OBFUSCATE("[ButtonPanel:SetPosition]: PosX: %f PosY: %f."), m_fPosX, m_fPosY);
}

void CButtonPanel::SetButtonSize(float sizeX, float sizeY)
{
	m_fSizeX = pGUI->ScaleX(sizeX);
	m_fSizeY = pGUI->ScaleY(sizeY);
	Log(OBFUSCATE("[ButtonPanel:SetButtonSize]: SizeX: %f SizeY: %f."), m_fSizeX, m_fSizeY);
}

void CButtonPanel::Render() 
{
	if(!m_bIsActive) return;

	CPlayerPed *pPlayerPed = pGame->FindPlayerPed();
	if(pPlayerPed) 
	{
		ImGuiIO &io = ImGui::GetIO();

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.5f, 6.5f));
		ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.5f, 0.5f));
		ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 1.00f));
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.25f, 0.25f, 1.00f));
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(1.0f, 0.25f, 0.25f, 1.00f));

		ImGui::Begin(OBFUSCATE("ButtonPanel"), nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize);

		float m_fButWidth = m_fSizeX;
		float m_fButHeight = m_fSizeY;

		CTextDrawPool *pTextDrawPool = pNetGame->GetTextDrawPool();
		if(pTextDrawPool)
		{
			if(pDialogWindow->GetState() || pScoreBoard->m_bToggle || pTextDrawPool->GetSelectState())
			{
                if(ImGui::Button(OBFUSCATE("X"), ImVec2(m_fButWidth, m_fButHeight)))
				{
					// close dialog, scoreboard, textdraw
					if(pScoreBoard->m_bToggle)
					{
						pScoreBoard->Toggle();
					}
					else if(pTextDrawPool->GetSelectState())
					{
						pTextDrawPool->SetSelectState(false, 0);
					}
					else if(pDialogWindow->GetState())
					{
						pDialogWindow->Show(false);
						if(pNetGame) 
							pNetGame->SendDialogResponse(pDialogWindow->GetCurrentDialogId(), 0, -1, szDialogInputBuffer);
					}
				}

                ImGui::SetWindowSize(ImVec2(-1, -1));
                ImVec2 size = ImGui::GetWindowSize();
                ImGui::SetWindowPos(ImVec2(m_fPosX, m_fPosY));
                ImGui::End();
                    
                ImGui::PopStyleColor(3);
                ImGui::PopStyleVar(2);
				return;
			}
		}

		if(ImGui::Button(m_bIsExtraShow ? OBFUSCATE("<<") : OBFUSCATE(">>"), ImVec2(m_fButWidth, m_fButHeight)))
			m_bIsExtraShow = !m_bIsExtraShow;

		if(m_bIsExtraShow) 
		{
			ImGui::SameLine(0, 20);
			if(ImGui::Button(OBFUSCATE("TAB"), ImVec2(m_fButWidth, m_fButHeight)))
			{
				if(!pScoreBoard->m_bToggle)
					pScoreBoard->Toggle();

				if(!pPlayerPed->IsInVehicle()) 
					LocalPlayerKeys.bKeys[ePadKeys::KEY_ACTION] = true;
			}

			ImGui::SameLine(0, 20);
			if(ImGui::Button(OBFUSCATE("ALT"), ImVec2(m_fButWidth, m_fButHeight)))
			{
				if(!pPlayerPed->IsInVehicle())
					LocalPlayerKeys.bKeys[ePadKeys::KEY_WALK] = true;
				else LocalPlayerKeys.bKeys[ePadKeys::KEY_FIRE] = true;
			}

			if(!pPlayerPed->IsInVehicle())
			{
				ImGui::SameLine(0, 20);
				if(ImGui::Button(OBFUSCATE("LMB"), ImVec2(m_fButWidth, m_fButHeight)))
					LocalPlayerKeys.bKeys[ePadKeys::KEY_FIRE] = true;
			}

			ImGui::SameLine(0, 20);
			if(ImGui::Button(OBFUSCATE("F"), ImVec2(m_fButWidth, m_fButHeight)))
				LocalPlayerKeys.bKeys[ePadKeys::KEY_SECONDARY_ATTACK] = true;

			ImGui::SameLine(0, 20);
			if(ImGui::Button(OBFUSCATE("H"), ImVec2(m_fButWidth, m_fButHeight)))
			{
			if (pPlayerPed->IsAPassenger()) {
                    if(!m_bPassengerDriveByMode){
                      pGame->FindPlayerPed()->StartPassengerDriveByMode(true);
                        m_bPassengerDriveByMode = true;
                    } else {
                        m_bPassengerDriveByMode = false;
                        pGame->FindPlayerPed()->TogglePlayerControllable(false);
                        pGame->FindPlayerPed()->TogglePlayerControllable(true);
                    }
                }
                 else {
                    LocalPlayerKeys.bKeys[ePadKeys::KEY_CTRL_BACK] = true;
             }
			}
			
			ImGui::SameLine(0, 20);
			if(ImGui::Button(OBFUSCATE("Y"), ImVec2(m_fButWidth, m_fButHeight)))
				LocalPlayerKeys.bKeys[ePadKeys::KEY_YES] = true;

			ImGui::SameLine(0, 20);
			if(ImGui::Button(OBFUSCATE("N"), ImVec2(m_fButWidth, m_fButHeight)))
				LocalPlayerKeys.bKeys[ePadKeys::KEY_NO] = true;

			if(!pPlayerPed->IsInVehicle())
			{
				ImGui::SameLine(0, 20);
				if(ImGui::Button(OBFUSCATE("C"), ImVec2(m_fButWidth, m_fButHeight)))
					LocalPlayerKeys.bKeys[ePadKeys::KEY_CROUCH] = true;
			}

			if(pPlayerPed->IsInVehicle())
			{
				ImGui::SameLine(0, 20);
				if(ImGui::Button(OBFUSCATE("2"), ImVec2(m_fButWidth, m_fButHeight)))
					LocalPlayerKeys.bKeys[ePadKeys::KEY_SUBMISSION] = true;
			}	
		}

		if(!pButtonPanelEx->m_bPassengerEnable)
		{
			CVehiclePool *pVehiclePool = pNetGame->GetVehiclePool();
			if(pVehiclePool) 
			{
				uint16_t sNearestVehicleID = pVehiclePool->FindNearestToLocalPlayerPed();
				CVehicle *pVehicle = pVehiclePool->GetAt(sNearestVehicleID);
				if(pVehicle)
				{
					if(pVehicle->GetDistanceFromLocalPlayerPed() < 4.0f) 
					{
						CPlayerPool *pPlayerPool = pNetGame->GetPlayerPool();
						if(pPlayerPool) 
						{
							CLocalPlayer *pLocalPlayer = pPlayerPool->GetLocalPlayer();
							if(pLocalPlayer)
							{
								if(!pLocalPlayer->IsSpectating() && !pPlayerPed->IsInVehicle())
								{
									ImGui::SameLine(0, 20);
									if(ImGui::Button(OBFUSCATE("G"), ImVec2(m_fButWidth, m_fButHeight)))
									{
										pPlayerPed->EnterVehicle(pVehicle->m_dwGTAId, true);
										pLocalPlayer->SendEnterVehicleNotification(sNearestVehicleID, true);
									}
								}
							}
						}
					}
				}
			}
		}

		ImGui::SetWindowSize(ImVec2(-1, -1));
		ImVec2 size = ImGui::GetWindowSize();
		ImGui::SetWindowPos(ImVec2(m_fPosX, m_fPosY));
		ImGui::End();
			
		ImGui::PopStyleColor(3);
		ImGui::PopStyleVar(2);
	}
}