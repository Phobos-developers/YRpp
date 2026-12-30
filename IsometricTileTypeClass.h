#pragma once

#include <ObjectTypeClass.h>

#pragma pack(push, 4)
struct IsoTileRecord
{
	int X;
	int Y;
	int ExtraOffset;
	int ZDataOffset;
	int ExtraZOffset;
	int ExtraX;
	int ExtraY;
	int ExtraWidth;
	int ExtraHeight;
	unsigned int IsHasExtraData : 1;
	unsigned int IsHasZData : 1;
	unsigned int IsRandomized : 1;
	unsigned char Height;
	signed char TileType;
	signed char RampType;
	ColorStruct LowColor;
	ColorStruct HighColor;
};
static_assert(sizeof(IsoTileRecord) == 0x34);

struct IsoTileSet
{
	int MapWidth;
	int MapHeight;
	int Width;
	int Height;
	const IsoTileRecord* Tiles[1];

	int TileCount() const { return MapWidth * MapHeight; }
	const IsoTileRecord* FetchRecord(int index) const { return Tiles[index % TileCount()]; }
};
#pragma pack(pop)

struct IsoDrawDataStruct
{
	unsigned char* Source;
	unsigned char* DepthSource;
	unsigned short* Palette;
	unsigned short* Depth;
	unsigned short* Intensity;
	unsigned short* Dest;
	unsigned short* Shades;
	unsigned char* RowOffsets;
	unsigned char* RowStarts;
	unsigned char* RowLengths;
	unsigned char* SourceBase;
	unsigned char* DepthSourceBase;
	uintptr_t DestRow;
	uintptr_t DepthRow;
	uintptr_t IntensityRow;
	int TileWidth;
	int RowCount;
	int StartX;
	int StartY;
	unsigned int DepthBase;
	int DepthPitch;
	int IntensityPitch;
	int DestPitch;
};
static_assert(sizeof(IsoDrawDataStruct) == 0x5C);

class NOVTABLE IsometricTileTypeClass : public ObjectTypeClass
{
public:
	static const AbstractType AbsID = AbstractType::IsotileType;

	//Array
	DEFINE_REFERENCE(DynamicVectorClass<IsometricTileTypeClass*>, Array, 0xA8ED28u)
	DEFINE_REFERENCE(IsoDrawDataStruct, IsoDrawData, 0xAA10B8u)

	//IPersist
	virtual HRESULT __stdcall GetClassID(CLSID* pClassID) R0;

	virtual HRESULT __stdcall Load(IStream* pStm) R0;
	virtual HRESULT __stdcall Save(IStream* pStm, BOOL fClearDirty) R0;

	//AbstractClass
	virtual void PointerExpired(AbstractClass* pAbstract, bool removed) RX;
	virtual AbstractType WhatAmI() const RT(AbstractType);
	virtual int Size() const R0;
	virtual void ComputeCRC(CRCEngine& crc) const RX;

	virtual int GetArrayIndex() const R0;

	//ObjectTypeClass
	virtual CoordStruct* vt_entry_6C(CoordStruct* pDest, CoordStruct* pSrc) const R0;

	virtual bool SpawnAtMapCoords(CellStruct* pMapCoords, HouseClass* pOwner) R0;

	virtual ObjectClass* CreateObject(HouseClass* pOwner) R0;
	virtual CellStruct* GetFoundationData(bool IncludeBib) const override R0;

	virtual SHPStruct* GetImage() const R0;

	//Destructor
	virtual ~IsometricTileTypeClass() RX;

	//Constructor
	IsometricTileTypeClass(int ArrayIndex, int Minus65, int Zero1,
		const char* pName, int Zero2) noexcept
		: IsometricTileTypeClass(noinit_t())
	{ JMP_THIS(0x5447C0); }

protected:
	explicit __forceinline IsometricTileTypeClass(noinit_t) noexcept
		: ObjectTypeClass(noinit_t())
	{ }

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:
	int ArrayIndex;
	int MarbleMadnessTile;
	int NonMarbleMadnessTile;
	int SetStartIndex;
	DynamicVectorClass<Color16Struct*> RadarColors;
	IsometricTileTypeClass* NextTileInSet;
	int ToSnowTheater;
	int ToTemperateTheater;
	int TileAnimIndex; //Tile%02dAnim, actually an AnimTypeClass array index...
	int TileXOffset; //Tile%02dXOffset
	int TileYOffset; //Tile%02dYOffset
	int TileAttachesTo; //Tile%02dAttachesTo, iso tile index?
	int TileZAdjust; //Tile%02dZAdjust
	DWORD unk_2DC; //0xBF
	bool Morphable;
	bool ShadowCaster;
	bool AllowToPlace; //default true
	bool RequiredByRMG;
	int Width;
	int Height;
	DWORD unk_2EC;
	int NumTilesInSet; // default 1
	bool HasImageFile;
	char FileName[0xE]; // WARNING! Westwood strncpy's 0xE bytes into this buffer without NULL terminating it.
	bool AllowBurrowing;
	bool AllowTiberium;
	int UsageCount;
};
