/*
	Ion Cannons
	If DisableIonBeam is set, no Ion Beam will be shown but just the impact effect.
	Used by the Psychic Dominator
*/

#pragma once

#include <GeneralDefinitions.h>

class BSurface;

class IonBlastClass
{
public:
	DEFINE_REFERENCE(DynamicVectorClass<IonBlastClass*>, Array, 0xAA0118u)
	DEFINE_ARRAY_REFERENCE(int, [289], SpiralIndexToSurfaceLUT, 0xA9FAE8u)
	DEFINE_ARRAY_REFERENCE(BSurface*, [80], BlastSurfaces, 0xA9FFC8u)

	static void UpdateAll()
		{ JMP_STD(0x53D310); }

	void Update()
		{ JMP_THIS(0x53CBE0); }

	static void __fastcall DrawAll()
		{ JMP_STD(0x53D850); }

	//Constructor, Destructor
	IonBlastClass(CoordStruct Crd)
		{ JMP_THIS(0x53CB10); }

	~IonBlastClass()
		{ JMP_THIS(0x53CB90); }

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:

	CoordStruct Location;
	int Lifetime;
	BOOL DisableIonBeam;	//0 = no, 1 = yes

};
