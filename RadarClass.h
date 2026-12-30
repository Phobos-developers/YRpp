#pragma once

#include <Audio.h>
#include <DisplayClass.h>
struct RadarTrackingStruct;
class RGBClass;
class DSurface;
class BSurface;

enum class RadarStateType : int
{
	Inactive = 0,
	Active = 1,
	Deactivating = 2,
	Activating = 3,
	NextMovie = 4,
	MovieDone = 5
};

enum class RadarModeType : int
{
	Unavailable = 0,
	Tactical = 1,
	PlayerNames = 2,
	Movie = 3,
	Mode_4 = 4,
	Mode_5 = 5
};

class NOVTABLE RadarClass : public DisplayClass
{
public:
	//WIP: RadarClass::RTacticalClass goes HERE

	//Static
	DEFINE_REFERENCE(RadarClass, Instance, 0x87F7E8u)

	//Destructor
	virtual ~RadarClass() RX;

	//MapClass
	virtual void CreateEmptyMap(const RectangleStruct& pMapRect, bool reuse, char nLevel, bool bUnk2) override
		{ JMP_THIS(0x653F50); }

	virtual void SetVisibleRect(const RectangleStruct& mapRect) override
		{ JMP_THIS(0x654490); }

	//DisplayClass

	//RadarClass
	virtual void DisposeOfArt() RX;
	virtual CellStruct* ClickCellCalc(CellStruct* pOutCell, const Point2D& point) const R0;
	virtual void SetTacticalPosition(const CoordStruct& coord) RX;
	virtual void Init_For_House() RX;

	//Non-virtual
	Point2D* GetCrdOnRadar(Point2D *pOutBuffer, CoordStruct *pCrd, bool bRestrictToBound)
	{
		JMP_THIS(0x6557F0);
	}

	Point2D GetCrdOnRadar(CoordStruct crd, bool bRestrictToBound = true)
	{
		auto pOutBuffer = new Point2D();
		return *GetCrdOnRadar(pOutBuffer, &crd, bRestrictToBound);
	}

	void RefreshCrd(Point2D* pCrd)
	{
		JMP_THIS(0x6562D0);
	}

protected:
	//Constructor
	RadarClass() {}	//don't need this

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:
	int RadarY;
	int RadarFrameY;
	int RadarInnerX;
	int RadarInnerY;
	int RadarInnerWidth;
	int RadarInnerHeight;
	int RadarPixelWidth;
	int RadarPixelHeight;
	int ViewRectColor;
	RectangleStruct LastDrawRect;
	DSurface* RadarSurface;
	BSurface* BackgroundSurface;
	DynamicVectorClass<CellStruct> BackgroundStack;
	RGBClass* BackgroundColors;
	int RadarCellWidth;
	int RadarCellHeight;
	RectangleStruct CellRedrawRect;
	HashTable<RadarTrackingStruct, TechnoClass*>* RadarTrackingTable;
	DynamicVectorClass<Point2D> PixelStack;
	unsigned char* PixelFlags;
	DynamicVectorClass<Point2D> FoundationTypePixels[22];
	float RadarSizeFactor;
	int RadarScale;
	int RadarXOffset;
	DWORD unknown_1494;
	int RadarYOffset;
	RectangleStruct RadarRect;
	RadarStateType RadarState;
	RadarModeType RadarMode;
	RadarModeType SuspendedRadarMode;
	int TransmissionState;
	bool IsScenarioHeld;
	bool IsMoviePlaying;
	AudioController MovieSound;
	int TransmissionVox;
	bool IsAvailableNow;
	bool IsToRedraw;
	bool FullRedraw;
	RectangleStruct RadarViewRect;
	RectangleStruct OldRadarViewRect;
	int RadarAnimFrame; // 0x14FC
	SysTimerClass RadarAnimTimer; // 0x1500
};
