#pragma once
#include <ArrayClasses.h>
#include <GeneralDefinitions.h>
#include <PriorityQueueClass.h>

class CellClass;
class FootClass;

class PathFinderData
{
public:
	CellStruct StartCell;
	int TotalDistance;
	int PathLength;
	FacingType* Directions;
	int Overlap;
	int* Levels;
	CellStruct LastOverlap;
	int Unused_1C;
};
static_assert(sizeof(PathFinderData) == 0x20);

class AStarClass
{
public:
	enum class ObstacleAvoidanceType : int
	{
		None = 0,
		Soft = 1,
		Hard = 2
	};

	struct RegularNode
	{
		CellClass** CellSlot;
		int CellHeight;
		RegularNode* Parent;
	};

	struct RegularOpenNode
	{
		RegularNode* Node;
		float MovementCost;
		float Score;
		int PathLength;

		bool operator<(const RegularOpenNode& other) const
		{
			return Score < other.Score;
		}
	};

	struct PathNodeBufferData
	{
		RegularNode Nodes[0x20000];
		int ActiveCount;
	};

	struct PathQueueBufferData
	{
		RegularOpenNode Nodes[0x10000];
		int ActiveCount;
	};

	struct HierarchicalNode
	{
		int ParentIndex;
		unsigned int SubzoneID;
		float Score;
		int Depth;

		bool operator<(const HierarchicalNode& other) const
		{
			return Score < other.Score;
		}
	};

	struct HierarchicalBufferData
	{
		HierarchicalNode Nodes[10000];
	};

	struct PassabilityData
	{
		unsigned short Indices[500];
	};

	static constexpr int MaxPathLength = 2000;
	static constexpr int MaxSubzonePathLength = 500;
	static constexpr int DefaultRetryLimit = 5;

	// Static globals & lookup tables
	DEFINE_REFERENCE(AStarClass, Instance, 0x87E8B8u)
	DEFINE_REFERENCE(PathFinderData, CurrentPathFinderData, 0x89A2D8u)
	DEFINE_ARRAY_REFERENCE(int, [MaxPathLength], CellHeights, 0x89A324u)
	DEFINE_REFERENCE(RectangleStruct, RectNone, 0x89C268u)
	DEFINE_REFERENCE(CellClass*, NullCell, 0x89C278u)

	DEFINE_ARRAY_REFERENCE(float, [8], MoveTypeCosts, 0x81870Cu)
	DEFINE_ARRAY_REFERENCE(float, [8], FacingCosts, 0x81872Cu)
	DEFINE_ARRAY_REFERENCE(float, [10], SubzonePassabilityCosts, 0x7E3794u)
	DEFINE_ARRAY_REFERENCE(int, [8], FacingToOffset, 0x89A304u)
	DEFINE_REFERENCE(int, MapCellStride, 0x89C2DCu)

	float GetMovementCost(CellClass** pFrom, CellClass** pTo, bool onBridge, Move move, FootClass* pFoot)
	{ JMP_THIS(0x429830); }

	PathFinderData* FindPathRegular(const CellStruct& from, const CellStruct& to, FootClass* pFoot, FacingType* pDirs, int maxSteps, bool useHierarchy)
	{ JMP_THIS(0x429A90); }

	RegularOpenNode* CreateNode(RegularOpenNode* pParent, CellClass** pCellSlot, const CellStruct& dest, float stepCost)
	{ JMP_THIS(0x42A460); }

	void Clear()
	{ JMP_THIS(0x42A5B0); }

	PathFinderData* BuildFinalPath(RegularOpenNode* pFinalNode, FacingType* pDirs)
	{ JMP_THIS(0x42AA90); }

	void UpdateMapDimensions(const RectangleStruct& mapRect)
	{ JMP_THIS(0x42AC00); }

	void ApplyPathCollisionAvoidance(FootClass* pFoot)
	{ JMP_THIS(0x42ACF0); }

	void CutCorners(PathFinderData* pPath, FootClass* pFoot)
	{ JMP_THIS(0x42B210); }

	void OptimizeMoves(PathFinderData* pPath, FootClass* pFoot)
	{ JMP_THIS(0x42B7F0); }

	void Reset()
	{ JMP_THIS(0x42C1C0); }

	bool FindPathHierarchical(const CellStruct& from, const CellStruct& to, MovementZone movementZone, const FootClass* pFoot)
	{ JMP_THIS(0x42C290); }

	PathFinderData* FindPath(CellStruct* pStart, CellStruct* pEnd, FootClass* pFoot, FacingType* pDirs, int maxSteps, MovementZone movementZone, ObstacleAvoidanceType mode)
	{ JMP_THIS(0x42C900); }

	void BanBlockedSubzoneEdges(FootClass* pFoot)
	{ JMP_THIS(0x42CCD0); }

	int AttemptPath(CellStruct* pFromMapCrd,CellStruct* pToMapCrd,FootClass* pFoot,bool bFromAlt,bool bToAlt,MovementZone nMovementZone = MovementZone::None)
	{ JMP_THIS(0x42D170); }

	// Properties
	bool Deprecated_00;
	bool AvoidBridges;
	bool Deprecated_02;
	bool AvoidPathCollisions;
	float PathCostFactor;
	bool UseLocomotorEnterCheck;
	PathNodeBufferData* PathNodeBuffer;
	PathQueueBufferData* PathQueueBuffer;
	PriorityQueueClass<RegularOpenNode>* PathQueue;
	int* VisitCounts;
	int* AltVisitCounts;
	float* AltDistances;
	float* Distances;
	int SearchID;
	SpeedType FinderSpeedType;
	int CurrentLevel;
	int EndLevel;
	bool HierarchicalSearchEnabled;
	ObstacleAvoidanceType FindMode;
	int* LevelVisitedMarkers[3];
	int* OpenSetMarkers[3];
	float* GCostArray[3];
	HierarchicalBufferData* HierarchyBuffer;
	PriorityQueueClass<HierarchicalNode>* HierarchyQueue;
	int HierarchyNodeIndex;
	CellStruct HierarchyLastNodeCell;
	DynamicVectorClass<unsigned int> BannedSubzoneEdges[3];
	PassabilityData SubzonePaths[3];
	int SubzonePathCounts[3];
};
static_assert(sizeof(AStarClass) == 0xC80);
