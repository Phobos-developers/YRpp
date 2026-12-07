#pragma once
#include <EventClass.h>

class PlanningBranchClass
{
    EventClass Event;
    int Count;
    int Color;
};
static_assert(sizeof(PlanningBranchClass) == 0x78);

class PlanningMemberClass
{
public:
	TechnoClass* Owner;
	EventClass* Order;
	int Branch;
	bool Active;
};
static_assert(sizeof(PlanningMemberClass) == 0x10);

class PlanningNodeClass
{
public:
	DEFINE_REFERENCE(DynamicVectorClass<PlanningNodeClass*>, All, 0xAC4B30u)
	DEFINE_REFERENCE(DynamicVectorClass<PlanningNodeClass*>, HitTest, 0xAC4C18u)
	DEFINE_REFERENCE(DynamicVectorClass<PlanningNodeClass*>, PendingRebuild, 0xAC4C98u)

	DEFINE_REFERENCE(bool, PlanningModeActive, 0xAC4CF4u)

	static void __cdecl DrawAllBackground()
		JMP_STD(0x63B0A0);

	static void __cdecl DrawAllForeground()
		JMP_STD(0x63B150);

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:
	DynamicVectorClass<PlanningMemberClass*> PlanningMembers;
	int ID;
	bool Queued;
	DynamicVectorClass<PlanningBranchClass*> PlanningBranches;
	PlanningBranchClass LoopBranch;
	int LoopBranchIndex;
	int Color;
};

class PlanningTokenClass
{
public:
	DEFINE_REFERENCE(DynamicVectorClass<PlanningTokenClass*>, Array, 0xAC4C78u)

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:
	TechnoClass* OwnerUnit;
	DynamicVectorClass<PlanningNodeClass*> PlanningNodes;
	bool CommandInFlight;
	EventClass LastPoppedEvent;
	int CurrentNodeIndex;
	int ClosedLoopNodeCount;
	int StepsToClosedLoop;
	bool LoopJustSet;
	bool HasWrappedLoop;
};
static_assert(sizeof(PlanningTokenClass) == 0x9C);
