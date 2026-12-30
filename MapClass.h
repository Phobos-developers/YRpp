#pragma once

#include <GScreenClass.h>
#include <ArrayClasses.h>
#include <CellClass.h>
#include <AnimTypeClass.h>

class BulletTypeClass;
class ObjectClass;
class WarheadTypeClass;
class WeaponTypeClass;

// Terrain ground type
class GroundType
{
public:
	DEFINE_ARRAY_REFERENCE(GroundType, [12u], Array, 0x89EA40u)

	static LandType __fastcall GetLandTypeFromName(const char* name)
		{ JMP_STD(0x48DF80); }

	//Properties
	float Cost[8];  // Terrain speed multipliers.
	bool Buildable; // Can build on this terrain?
};

//Powerup crates
class Crate
{
public:
	//Properties
	CDTimerClass CrateTimer;
	CellStruct Location;
};

struct CellLevelPassabilityStruct
{
	char CellPassability;
	char CellLevel;
	unsigned short ZoneArrayIndex;
};
static_assert(sizeof(CellLevelPassabilityStruct) == 0x04);

struct CellSubzoneState
{
	short SubzoneIndices[3];
	unsigned short ZoneIndex;
	unsigned char Level;
};
static_assert(sizeof(CellSubzoneState) == 0x0A);

enum class ZoneConnectionType : int
{
	None = -1,
	Bridge = 0,
	Tunnel = 1,
};

//ZoneConnectionClass - Holding zone connection info from tubes or bridges (used for pathfinding)
struct ZoneConnectionClass
{
	CellStruct FromMapCoords;
	CellStruct ToMapCoords;
	bool IsPassable;
	ZoneConnectionType Type;

	// Retail Equals/FindItemIndex compares FromMapCoords and ToMapCoords only.
	bool operator==(const ZoneConnectionClass& other) const
	{
		return (FromMapCoords == other.FromMapCoords
			&& ToMapCoords == other.ToMapCoords);
	}
};

struct SubzoneConnectionStruct
{
	DWORD SubzoneID;
	BYTE IsCrossBlock;

	// Retail Equals/FindItemIndex compares SubzoneID only.
	bool operator==(const SubzoneConnectionStruct& other) const
	{
		return SubzoneID == other.SubzoneID;
	}
};
static_assert(sizeof(SubzoneConnectionStruct) == 0x08);

struct SubzoneTrackingStruct
{
public:
	DynamicVectorClass<SubzoneConnectionStruct> SubzoneConnections;
	WORD ParentSubzoneID;
	PROTECTED_PROPERTY(BYTE, padding_1A_1B[2]);
	PassabilityType Passability;
	DWORD ThreatRegion;

	//need to define a == operator so it can be used in array classes
	bool operator==(const SubzoneTrackingStruct& other) const
	{
		return (ParentSubzoneID == other.ParentSubzoneID
			&& Passability == other.Passability
			&& ThreatRegion == other.ThreatRegion);
	}
};
static_assert(sizeof(SubzoneTrackingStruct) == 0x24);

// helper class with static methods to detect projectile collisions
class TrajectoryHelper
{
public:
	// whether the bullet hit a cliff when moving from pBefore to pAfter
	static bool __fastcall IsCliffHit(
		CellClass const* pSource, CellClass const* pBefore,
		CellClass const* pAfter)
	{ JMP_STD(0x4CC680); }

	// whether the bullet hit a wall when traversing through pCheck
	static bool __fastcall IsWallHit(
		CellClass const* pSource, CellClass const* pCheck,
		CellClass const* pTarget, HouseClass const* pOwner)
	{ JMP_STD(0x4CC6D0); }

	// returns the cell at crdCur if it contains an obstacle, nullptr otherwise
	static CellClass* __fastcall GetObstacle(
		CellClass const* pCellSource, CellClass const* pCellTarget,
		CellClass const* pCellBullet, CoordStruct crdCur,
		BulletTypeClass const* pType, HouseClass const* pOwner)
	{ JMP_STD(0x4CC360); }

	// assumes linear movement, returns the first cell that has a cliff or wall
	// in it, a nullptr otherwise.
	static CellClass* __fastcall FindFirstObstacle(
		CoordStruct const& crdSrc, CoordStruct const& crdTarget,
		BulletTypeClass const* pType, HouseClass const* pOwner)
	{ JMP_STD(0x4CC100); }

	// if the warhead can destroy walls, walls don't count as obstacle
	static CellClass* __fastcall FindFirstImpenetrableObstacle(
		CoordStruct const& crdSrc, CoordStruct const& crdTarget,
		WeaponTypeClass const* pWeapon, HouseClass const* pOwner)
	{ JMP_STD(0x4CC310); }
};

class LayerClass : public DynamicVectorClass<ObjectClass*>
{
public:
	virtual bool AddObject(ObjectClass* pObject, bool sorted)
		{ JMP_THIS(0x5519B0); }

	virtual void RemoveAll()
		{ this->Clear(); }

	virtual void vt_entry_24()
		{ }

	void Load(IStream* pStm)
		{ JMP_THIS(0x551B90); }

	void Save(IStream* pStm)
		{ JMP_THIS(0x551B20); }

	void Sort()
		{ JMP_THIS(0x551A30); }
};

class LogicClass : public LayerClass
{
public:
	DEFINE_REFERENCE(LogicClass, Instance, 0x87F778u)

	virtual bool AddObject(ObjectClass* pObject, bool sorted) override
		{ JMP_THIS(0x55BAA0); }

	virtual void PointerGotInvalid(AbstractClass* pInvalid, bool removed)
		{ JMP_THIS(0x55B880); }

	void RemoveObject(ObjectClass* pObject)
		{ JMP_THIS(0x55BAE0); }

	void Update()
		{ JMP_THIS(0x55AFB0); }
};

class NOVTABLE MapClass : public GScreenClass
{
public:
	//Static
	DEFINE_REFERENCE(MapClass, Instance, 0x87F7E8u)

	DEFINE_REFERENCE(CellClass, InvalidCell, 0xABDC50u)
	DEFINE_ARRAY_REFERENCE(CellStruct, [309], OcclusionOffset, 0xABCF60u)

	static const int MaxCells = 0x40000;

	// this actually points to 5 vectors, one for each layer
	DEFINE_ARRAY_REFERENCE(LayerClass, [5u], ObjectsInLayers, 0x8A0360u)

	/// <summary>
	/// Hardcoded lookup matrix with rows (0..12) representing MovementZone and columns (0..7) representing CellClass PassabilityType.
	/// Values: 1 = Passable, 2 = Impassable, 3 = OutsideMap.
	/// </summary>
	DEFINE_ARRAY_REFERENCE(int, [13][8], MovementAdjustArray, 0x82A594u)

	// Isometric surface cell index helpers (compiled alongside AStarClass)
	static int __fastcall MapCellIndex(const CellStruct& mapCoord)
		{ JMP_STD(0x42B1C0); }

	static int __fastcall MapCellCount()
		{ JMP_STD(0x42B1F0); }

	int GetCellZoneIndex(const CellStruct& cell) const
		{ JMP_THIS(0x56D3F0); }

	void UnregisterSubzoneConnection(ZoneConnectionClass* pConnection)
		{ JMP_THIS(0x584E50); }

	void RegisterSubzoneConnection(ZoneConnectionClass* pConnection)
		{ JMP_THIS(0x5851B0); }

	int RegionThreat(HouseClass* pHouse, int level, int fromSubzone, int toSubzone)
		{ JMP_THIS(0x585F40); }

	static LayerClass* GetLayer(Layer lyr)
	{
		return (lyr >= Layer::Underground && lyr <= Layer::Top)
			? &ObjectsInLayers[static_cast<int>(lyr)]
			: nullptr;
	}

	//IGameMap
	virtual long __stdcall Is_Visible(CellStruct cell) override R0;

	//Destructor
	virtual ~MapClass() RX;

	//MapClass
	virtual void AllocateCells() RX;
	virtual void DestructCells() RX;
	virtual void ConstructCells() RX;
	virtual void PointerGotInvalid(AbstractClass* ptr, bool bUnk) RX;
	virtual bool DraggingInProgress() R0;
	virtual void UpdateCrates() RX;
	virtual void CreateEmptyMap(const RectangleStruct& mapRect, bool reuse, char nLevel, bool bUnk2) RX;
	virtual void SetVisibleRect(const RectangleStruct& mapRect) RX;

	//Non-virtual
	CellClass* TryGetCellAt(const CellStruct& MapCoords) const {
		int idx = GetCellIndex(MapCoords);
		return (idx >= 0 && idx < MaxCells) ? Cells[idx] : nullptr;
	}

	CellClass* TryGetCellAt(const CoordStruct& Crd) const {
		CellStruct cell = CellClass::Coord2Cell(Crd);
		return TryGetCellAt(cell);
	}

	CellClass* GetCellAt(const CellStruct &MapCoords) const {
		auto pCell = TryGetCellAt(MapCoords);

		if(!pCell) {
			pCell = &InvalidCell;
			pCell->MapCoords = MapCoords;
		}

		return pCell;
	}

	CellClass* GetCellAt(const CoordStruct &Crd) const {
		CellStruct cell = CellClass::Coord2Cell(Crd);
		return GetCellAt(cell);
	}

	CellClass* GetTargetCell(Point2D& location)
		{ JMP_THIS(0x565730); }

	bool CellExists(const CellStruct &MapCoords) const {
		return TryGetCellAt(MapCoords) != nullptr;
	}

	int GetThreatPosed(const CellStruct& cell, HouseClass* pHouse) const
		{ JMP_THIS(0x56BCD0); }

	bool IsLocationShrouded(const CoordStruct &crd) const
		{ JMP_THIS(0x586360); }

	static int GetCellIndex(const CellStruct &MapCoords) {
		return (MapCoords.Y << 9) + MapCoords.X;
	}

	// gets a coordinate in a random direction a fixed distance in leptons away from coords
	static CoordStruct* __fastcall GetRandomCoordsNear(CoordStruct &outBuffer, const CoordStruct &coords, int distance, bool center) {
		JMP_STD(0x49F420);
	}

	// gets a coordinate in a random direction a fixed distance in leptons away from coords
	static CoordStruct GetRandomCoordsNear(const CoordStruct &coords, int distance, bool center) {
		CoordStruct outBuffer;
		GetRandomCoordsNear(outBuffer, coords, distance, center);
		return outBuffer;
	}

	static CoordStruct* __stdcall PickInfantrySublocation(CoordStruct &outBuffer, const CoordStruct &coords, bool ignoreContents = false)
		{ JMP_STD(0x4ACA10); }

	static CoordStruct PickInfantrySublocation(const CoordStruct &coords, bool ignoreContents = false) {
		CoordStruct outBuffer;
		PickInfantrySublocation(outBuffer, coords, ignoreContents);
		return outBuffer;
	}

	static void __fastcall UnselectAll()
		{ JMP_STD(0x48DC90); }

	void CenterMap()
		{ JMP_THIS(0x4AE290); }

	void CellIteratorReset()
		{ CALL(0x578350); }

	CellClass* CellIteratorNext()
		{ CALL(0x578290); }

	int GetMovementZoneType(const CellStruct& MapCoords, MovementZone movementZone, bool isBridge)
		{ JMP_THIS(0x56D230); }

// the key damage delivery
/*! The key damage delivery function.
	\param Coords Location of the impact/center of damage.
	\param Damage Amount of damage to deal.
	\param SourceObject The object which caused the damage to be delivered (iow, the shooter).
	\param WH The warhead to use to apply the damage.
	\param AffectsTiberium If this is false, Tiberium=yes is ignored.
	\param SourceHouse The house to which SourceObject belongs, the owner/bringer of damage.
*/
	static DamageAreaResult __fastcall DamageArea(
		const CoordStruct& Coords,
		int Damage,
		TechnoClass* SourceObject,
		WarheadTypeClass *WH,
		bool AffectsTiberium,
		HouseClass* SourceHouse)
			{ JMP_STD(0x489280); }

	/*
	 * Picks the appropriate anim from WH's AnimList= based on damage dealt and land type (Conventional= )
	 * so after DamageArea:
	 * if(AnimTypeClass *damageAnimType = SelectDamageAnimation(...)) {
	 * 	GameCreate<AnimClass>(damageAnimType, location);
	 * }
	 */
	static AnimTypeClass * __fastcall SelectDamageAnimation
		(int Damage, WarheadTypeClass *WH, LandType LandType, const CoordStruct& coords)
			{ JMP_STD(0x48A4F0); }

	static void __fastcall FlashbangWarheadAt
		(int Damage, WarheadTypeClass *WH, CoordStruct coords, bool Force = 0, SpotlightFlags CLDisableFlags = SpotlightFlags::None)
			{JMP_STD(0x48A620); }

	// get the damage a warhead causes to specific armor
	static int __fastcall GetTotalDamage(int damage, const WarheadTypeClass* pWarhead, Armor armor, int distance)
		{ JMP_STD(0x489180); }

	int GetCellFloorHeight(const CoordStruct& crd) const
		{ JMP_THIS(0x578080); }

	CellStruct * PickCellOnEdge(CellStruct &buffer, Edge Edge, const CellStruct &CurrentLocation, const CellStruct &Fallback,
		SpeedType SpeedType, bool ValidateReachability, MovementZone MovZone) const
			{ JMP_THIS(0x4AA440); }

	CellStruct PickCellOnEdge(Edge Edge, const CellStruct &CurrentLocation, const CellStruct &Fallback,
		SpeedType SpeedType, bool ValidateReachability, MovementZone MovZone) const
	{
		CellStruct buffer;
		this->PickCellOnEdge(buffer, Edge, CurrentLocation, Fallback, SpeedType, ValidateReachability, MovZone);
		return buffer;
	}

// Pathfinding voodoo
// do not touch them, mmkay, they trigger ZoneConnection recalc which is a MUST for firestorm to work

	void Update_Pathfinding_1()
		{ JMP_THIS(0x56C510); }

	void Update_Pathfinding_2(const DynamicVectorClass<CellStruct> &where)
		{ JMP_THIS(0x586990); }

	// Find nearest spot
	CellStruct* NearByLocation(CellStruct &outBuffer, const CellStruct &position, SpeedType SpeedType, int a5, MovementZone MovementZone, bool alt, int SpaceSizeX, int SpaceSizeY, bool disallowOverlay, bool a11, bool requireBurrowable, bool allowBridge, const CellStruct &closeTo, bool a15, bool buildable)
		{ JMP_THIS(0x56DC20); }

	CellStruct NearByLocation(const CellStruct &position, SpeedType SpeedType, int a5, MovementZone MovementZone, bool alt, int SpaceSizeX, int SpaceSizeY, bool disallowOverlay, bool a11, bool requireBurrowable, bool allowBridge, const CellStruct &closeTo, bool a15, bool buildable) {
		CellStruct outBuffer;
		NearByLocation(outBuffer, position, SpeedType, a5, MovementZone, alt, SpaceSizeX, SpaceSizeY, disallowOverlay, a11, requireBurrowable, allowBridge, closeTo, a15, buildable);
		return outBuffer;
	}

	void  AddContentAt(CellStruct *coords, TechnoClass *Content)
		{ JMP_THIS(0x5683C0); }

	void  RemoveContentAt(CellStruct *coords, TechnoClass *Content)
		{ JMP_THIS(0x5687F0); }


	bool IsWithinUsableArea(const CellStruct& cell, bool checkLevel) const
		{ JMP_THIS(0x578460); }

	bool IsWithinUsableArea(CellClass* pCell, bool checkLevel) const
		{ JMP_THIS(0x578540); }

	bool IsWithinUsableArea(const CoordStruct& coords) const
		{ JMP_THIS(0x5785F0); }

	bool CoordinatesLegal(const CellStruct& cell) const
		{ JMP_THIS(0x568300); }

	// In_Map_Coord: the same bounds test, in leptons
	bool CoordinatesLegal(const CoordStruct& coords) const
		{ JMP_THIS(0x568350); }

	bool IsLinkedBridgeDestroyed(const CellStruct& cell) const
		{ JMP_THIS(0x587410); }

	bool PlacePowerupCrate(CellStruct cell, Powerup type)
		{ JMP_THIS(0x56BEC0); }

	// Called from Nearby_Location and AI build location evaluation.
	// Checks bunch of stuff like do cells in rectangle have terrain/buildings, overlays, ramp etc.
	bool IsAreaFree(RectangleStruct* pRect, int houseID)
		{ JMP_THIS(0x586780); }

	// Checks if the area is in the visible portion of map.
	bool InLocalRadar(RectangleStruct* pRect, bool checkLevel)
		{ JMP_THIS(0x578390); }

// ====================================
//         FIRESTORM RELATED
// ====================================

	CoordStruct* FindFirstFirestorm(
		CoordStruct* pOutBuffer, const CoordStruct& start,
		const CoordStruct& end, HouseClass const* pHouse = nullptr) const
	{ JMP_THIS(0x5880A0); }

	CoordStruct FindFirstFirestorm(
		const CoordStruct& start, const CoordStruct& end,
		HouseClass const* pHouse = nullptr) const
	{
		CoordStruct outBuffer;
		FindFirstFirestorm(&outBuffer, start, end, pHouse);
		return outBuffer;
	}

// ====================================
//        MAP REVEAL BRAINDAMAGE
// ====================================

/*
 * TechnoClass::Fire uses this for RevealOnFire on player's own units (radius = 3)
 * TechnoClass::See uses this on all (singleCampaign || !MultiplayPassive) units
 * TalkBubble uses this to display the unit to the player
 */
	void RevealArea1(
		CoordStruct* Coords,
		int Radius,
		HouseClass* OwnerHouse,
		CellStruct arg4,
		BYTE RevealByHeight,
		BYTE arg6,
		BYTE arg7,
		BYTE arg8)
			{ JMP_THIS(0x5673A0); }

/*
 * these come in pairs - first the last argument is 0 and then 1

 * AircraftClass::Fire - reveal the target area to the owner (0,0,0,1,x)
 * AircraftClass::See - reveal shroud when on the ground (arg,arg,0,1,x), and fog always (0,0,1,(height < flightlevel/2),x)
 * AnimClass::AnimClass - reveal area to player if anim->Type = [General]DropZoneAnim= (radius = Rules->DropZoneRadius /256) (0,0,0,1,x)
 * BuildingClass::Place - reveal (r = 1) to player if this is ToTile and owned by player (0,0,0,1,x)
 * BuildingClass::Unlimbo - reveal (radius = this->Type->Sight ) to owner (0,0,0,1,x)
 * PsychicReveal launch - reveal to user (0,0,0,0,x)
 * ActionClass::RevealWaypoint - reveal RevealTriggerRadius= to player (0,0,0,1,x)
 * ActionClass::RevealZoneOfWaypoint - reveal (r = 2) to player (0,0,0,1,x)
 */
	void RevealArea2(
		CoordStruct* Coords,
		int Radius,
		HouseClass* OwnerHouse,
		DWORD /*CellStruct*/ arg4,
		BYTE RevealByHeight,
		BYTE arg6,
		BYTE arg7,
		BYTE arg8)
			{ JMP_THIS(0x5678E0); }

/*
 * AircraftClass::SpyPlaneApproach
 * AircraftClass::SpyPlaneOverfly
 * AircraftClass::Carryall_Unload
 * BuildingClass::Place - RevealToAll
 * Foot/Infantry Class::Update/UpdatePosition
 * MapClass::RevealArea0 calls this to do the work
 * ParasiteClass::Infect/PointerGotInvalid
 * TechnoClass::Unlimbo
 * TechnoClass::Fire uses this (r = 4) right after using RevealArea0, wtfcock
 */
	void RevealArea3(CoordStruct *Coords, int Height, int Radius, bool SkipReveal)
		{ JMP_THIS(0x567DA0); }

	void Reveal(HouseClass* pHouse)
		{ JMP_THIS(0x577D90); }

	void Reshroud(HouseClass* pHouse)
		{ JMP_THIS(0x577AB0); }

	int GetZPos(CoordStruct *Coords)
		{ JMP_THIS(0x578080); }

	// these two VERY slowly reprocess the map after gapgen state changes
	void sub_657CE0()
		{ JMP_THIS(0x657CE0); }

	void RedrawSidebar(int mode)
		{ JMP_THIS(0x4F42F0); }

	ObjectClass* NextObject(ObjectClass* pCurrentObject)
		{ JMP_THIS(0x4AA2B0); }

	void SetTogglePowerMode(int mode)
		{ JMP_THIS(0x4AC820); }

	void SetPlaceBeaconMode(int mode)
		{ JMP_THIS(0x4AC960); }

	void SetSellMode(int mode)
		{ JMP_THIS(0x4AC660); }

	void SetWaypointMode(int mode, bool somebool)
		{ JMP_THIS(0x4AC700); }

	void SetRepairMode(int mode)
		{ JMP_THIS(0x4AC8C0); }

	void DestroyCliff(CellClass *Cell)
		{ JMP_THIS(0x581140); }

	bool IsLocationFogged(const CoordStruct& coord)
		{ JMP_THIS(0x5865E0); }
	bool IsLocationFogged(CoordStruct&& coord)
		{ return IsLocationFogged(coord); }

	void RevealCheck(CellClass* pCell, HouseClass* pHouse, bool bUnk)
		{ JMP_THIS(0x5865F0); }

	// returns false if visitor should wait for a gate to open, true otherwise
	bool MakeTraversable(ObjectClass const* pVisitor, CellStruct const& cell) const
		{ JMP_THIS(0x578AD0); }

	void BuildingToFirestormWall(CellStruct const& cell,HouseClass* pHouse,BuildingTypeClass* pBldType)
		{ JMP_THIS(0x588570); }

	void BuildingToWall(CellStruct const& cell, HouseClass* pHouse, BuildingTypeClass* pBldType)
		{ JMP_THIS(0x588750); }

	// Called on wall state updates etc. when the wall hasn't been removed.
	void RecalculateZones(CellStruct const& cell)
		{ JMP_THIS(0x56D5A0);}

	// Called on wall state updates etc. when the wall HAS been removed.
	void ResetZones(CellStruct const& cell)
	{ JMP_THIS(0x56D460); }

	// Called on wall state updates etc
	void RecalculateSubZones(CellStruct const& cell)
	{ JMP_THIS(0x584550); }

	void RepairWoodBridgeAt(CellStruct const& cell)
	{ JMP_THIS(0x570050); }

	void RepairConcreteBridgeAt(CellStruct const& cell)
	{ JMP_THIS(0x573540); }

	void DestroyWoodBridgeAt(CellStruct const& cell)
	{ JMP_THIS(0x574C20); }

	void DestroyConcreteBridgeAt(CellStruct const& cell)
	{ JMP_THIS(0x574000); }


protected:
	//Constructor
	MapClass() {}	//don't need this

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:
	bool unknown_bool_10;
	HashTable<unsigned int, unsigned int>* ZoneHash;
	unsigned short* MovementZoneIds[13];
	int ZoneCount;
	DynamicVectorClass<ZoneConnectionClass> ZoneConnections;
	CellLevelPassabilityStruct* LevelAndPassability;
	int ZoneCellCount;
	CellSubzoneState* CellSubzones;
	int SubzoneTrackingEntryCount[3];
	HashTable<DWORD, SubzoneConnectionStruct>* SubzoneHashes[3];
	DynamicVectorClass<SubzoneTrackingStruct> SubzoneTracking[3];
	DynamicVectorClass<CellStruct> CellStructs1;
	RectangleStruct MapRect;
	RectangleStruct VisibleRect;
	int CellIterator_NextX;
	int CellIterator_NextY;
	int CellIterator_CurrentY;
	CellClass* CellIterator_NextCell;
	int ZoneIterator_X;
	int ZoneIterator_Y;
	LTRBStruct MapCoordBounds; // the minimum and maximum cell struct values
	int TotalValue;
	VectorClass<CellClass*> Cells;
	int MaxLevel;
	int MaxWidth;
	int MaxHeight;
	int MaxNumCells;
	Crate Crates [0x100];
	BOOL Redraws;
	DynamicVectorClass<CellStruct> TaggedCells;
};
