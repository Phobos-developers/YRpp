#pragma once

#include <YRPPCore.h>

class NOVTABLE CoopCampaignProgress
{
public:
	CoopCampaignProgress() noexcept
		{ JMP_THIS(0x49B610); }

	~CoopCampaignProgress()
		{ JMP_THIS(0x49B720); }

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================
public:
	unsigned char Unidentified_00[0x14];
	int House1;
	int Color1;
	unsigned char Unidentified_1C[0x0C];
	int Scheme;
	int WhoWon;
	int House2;
	int Color2;
	int CurrentMap;
	char** MapNames;
	int NumberOfCampaignMaps;
	int CampaignType;
	int Kills1;
	int Kills2;
	int Built1;
	int Built2;
	int Lost1;
	int Lost2;
	int Score1;
	int Score2;
	int Time;
	bool Initialized;
};

static_assert(sizeof(CoopCampaignProgress) == 0x70);
