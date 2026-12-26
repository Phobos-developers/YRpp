#pragma once

#include <ArrayClasses.h>
#include <Wstring.h>
#include <YRPPCore.h>

class NOVTABLE CoopCampaignTypeClass
{
public:
	struct MapEntry
	{
		char ScenarioName[0x104];
		char AlternateScenarioNames[2][0x104];
	};
	using CampaignSideList = DynamicVectorClass<DynamicVectorClass<char*>*>;

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================
public:
	int ArrayIndex;
	wchar_t* Name;
	signed char MapCount;
	MapEntry* Maps;
	CampaignSideList CampaignPlayers;
	CampaignSideList CampaignEnemies;
	char* CampaignAI;
	Wstring LoadScreen;
	Wstring LoadScreenPalette;
};

static_assert(sizeof(CoopCampaignTypeClass) == 0x4C);
