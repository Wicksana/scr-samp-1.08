 

#include "CServerManager.h"
#include "dialog.h"

#include "main.h"

extern CDialogWindow *pDialogWindow;

	const CServerInstance::CServerInstanceEncrypted g_sEncryptedAddresses[MAX_SERVERS] = {
		CServerInstance::create(OBFUSCATE("85.203.4.51"), 1, 20, 7777, false),
        CServerInstance::create(OBFUSCATE("85.203.4.51"), 1, 20, 7777, false),
	};
