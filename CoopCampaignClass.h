#pragma once

#include <YRPP.h>
#include <Helpers/CompileTime.h>

#include <CCINIClass.h>
#include <CoopCampaignTypeClass.h>

#include <cstring>

class NOVTABLE CoopCampaignClass
{
public:
	DEFINE_REFERENCE(CoopCampaignClass, Instance, 0x89F518u)

	CoopCampaignClass() = delete;

	// Game startup routine. Initializes Instance and registers its exit callback.
	static void __cdecl InitializeInstance()
		{ JMP_STD(0x49B390); }

	// The exit callback destroys Instance.
	static void __cdecl DestroyInstance()
		{ JMP_STD(0x49B420); }

	// Runs the native destructor, including destruction of CampaignINI.
	void Destroy()
		{ JMP_THIS(0x49E510); }

	// Loads the definitions on demand and writes the number of registered campaigns.
	bool GetCampaignCount(int* pCount)
		{ JMP_THIS(0x49E4F0); }

	// Copies the localized names. The caller frees each string with the game allocator.
	bool GetCampaignNames(DynamicVectorClass<wchar_t*>* pNames)
		{ JMP_THIS(0x49E740); }

	// Writes the campaign entry at the given index, or null if the index is invalid.
	bool GetCampaign(int index, CoopCampaignTypeClass** ppCampaign)
		{ JMP_THIS(0x49E3B0); }

	// Writes the campaign entry that contains the named scenario if found.
	bool FindScenario(const char* pScenarioName, CoopCampaignTypeClass** ppCampaign)
		{ JMP_THIS(0x49E400); }

	// Matches the full scenario name case-insensitively.
	// The game's FindScenario compares only the prefix up to the length of the registered name.
	bool FindScenarioExact(const char* pScenarioName, CoopCampaignTypeClass** ppCampaign)
	{
		int campaignCount = 0;
		if (!this->GetCampaignCount(&campaignCount) || !this->Campaigns)
			return false;

		for (int campaignIndex = 0; campaignIndex < campaignCount; ++campaignIndex)
		{
			auto pCampaign = &this->Campaigns[campaignIndex];
			if (!pCampaign->Maps)
				continue;

			for (int mapIndex = 0; mapIndex < pCampaign->MapCount; ++mapIndex)
			{
				if (_stricmp(pScenarioName, pCampaign->Maps[mapIndex].ScenarioName) == 0)
				{
					*ppCampaign = pCampaign;
					return true;
				}
			}
		}

		return false;
	}

	// Reads the campaign definitions from CoopCampMD.ini.
	void LoadCampaignDefinitions()
		{ JMP_THIS(0x49DB00); }

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================
public:
	CCINIClass CampaignINI;
	CoopCampaignTypeClass* Campaigns;
	int CampaignCount;
	bool CampaignsLoaded;
};

static_assert(sizeof(CoopCampaignClass) == 0x64);
