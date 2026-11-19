/*
	[Colors]
*/

#pragma once

#include <ArrayClasses.h>
#include <GeneralDefinitions.h>
#include <HashTable.h>

#include <Helpers/CompileTime.h>

class LightConvertClass;
struct HSVClass;

class ColorScheme
{
public:

	enum [[deprecated("Only valid for vanilla color scheme configuration and should not be used.")]]
	{
		//ColorScheme indices, since they are hardcoded all over the exe, why shan't we do it as well?
		Yellow = 3,
		White = 5,
		Grey = 7,
		Red = 11,
		Orange = 13,
		Pink = 15,
		Purple = 17,
		Blue = 21,
		Green = 29,
	};

	//global array
	DEFINE_REFERENCE(DynamicVectorClass<ColorScheme*>, Array, 0xB054D0u)

	// Player color scheme slot index to color scheme index lookup table.
	DEFINE_ARRAY_REFERENCE(byte, [9u], PlayerColorToColorSchemeLUT, 0x83ED14u)
/*
 * trap! most schemes are duplicated - ShadeCount 1 and ShadeCount 53
*/
	static ColorScheme* Find(const char* pID, int ShadeCount = 1) {
		int index = FindIndex(pID, ShadeCount);
		return Array.GetItemOrDefault(index);
	}

	static int FindIndex(const char* pID, int ShadeCount = 1) {
		for(int i = 0; i < Array.Count; ++i) {
			ColorScheme* pItem = Array.GetItem(i);
			if(!_strcmpi(pItem->ID, pID)) {
				if(pItem->ShadeCount == ShadeCount) {
					return i;
				}
			}
		}
		return -1;
	}

	static int __fastcall FindByName(const char* pID, const HSVClass &BaseColor, const BytePalette &Pal1, const BytePalette &Pal2, int ShadeCount)
		{ JMP_STD(0x68C9C0); }

	static int __fastcall GetNumberOfSchemes()
		{ JMP_STD(0x626C60); }

	static DynamicVectorClass<ColorScheme*>* __fastcall GeneratePalette(const char* name)
		{ JMP_STD(0x6263D0); }

	// Game uses a hash table to store color scheme vectors for extra palettes, this table can be iterated by calling this function.
	static DynamicVectorClass<ColorScheme*>* __fastcall GetPaletteSchemesFromIterator(HashIterator* it)
		{ JMP_STD(0x626690); }

	//Constructor, Destructor
	ColorScheme(const char* pID, const HSVClass &BaseColor, const BytePalette &Pal1, const BytePalette &Pal2, int ShadeCount, bool AddToArray)
		{ JMP_THIS(0x68C710); }

	~ColorScheme()
		{ JMP_THIS(0x68C8D0); }

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:

	int                ArrayIndex; // this is off by one (always one higher than the actual index). that's because consistency and reason suck.

	BytePalette Colors;

	char*              ID;
	ColorStruct BaseColor;
	LightConvertClass* LightConvert;	//??? remap - indices #16-#31 are changed to mathefuckikally derived shades of BaseColor, think unittem.pal
	int   ShadeCount;
	PROTECTED_PROPERTY(BYTE,     unknown_314[0x1C]);
	int   MainShadeIndex;
	PROTECTED_PROPERTY(BYTE,     unknown_334[0x8]);
};

struct HashString
{
	char Name[256];

	bool operator==(const HashString& other) const { return strcmp(Name, other.Name) == 0; }
};

struct SchemeNode
{
	char Name[256];
	DynamicVectorClass<ColorScheme*>* Schemes;
};

struct SchemeLibrary
{
	DEFINE_REFERENCE(SchemeLibrary*, Instance, 0xAC48F0u)

	TheaterType Theater;
	DynamicVectorClass<char*>* ColorNames;
	DynamicVectorClass<HSVClass>* BaseColors;
	HashTable<HashString, SchemeNode*>* Palettes;
};
