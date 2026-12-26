/*
	[Colors]
*/

#pragma once

#include <ArrayClasses.h>
#include <GeneralDefinitions.h>
#include <HashTable.h>

#include <Helpers/CompileTime.h>

class ColorScheme;
class LightConvertClass;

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
	TheaterType Theater;
	DynamicVectorClass<char*>* ColorNames;
	DynamicVectorClass<HSVClass>* BaseColors;
	HashTable<HashString, SchemeNode*>* Palettes;
};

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
	DEFINE_REFERENCE(SchemeLibrary*, Library, 0xAC48F0u)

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

	void BuildLightConverters(const BytePalette& base, const BytePalette& screenPalette, int r = 1000, int g = 1000, int b = 1000)
		{ JMP_THIS(0x68C860); }

	//===========================================================================
	//===== Properties ==========================================================
	//===========================================================================

public:

	int                ArrayIndex; // 1-based index into ColorScheme::Array
	BytePalette        Colors;
	char*              ID;
	HSVClass           BaseColor;
	LightConvertClass* LightConvert;
	int                ShadeCount;
	int                Color;
	int                BrightColor;
	int                Shadow;
	int                Background;
	int                Corners;
	int                Highlight;
	int                Box;
	int                Bright;
	int                Underline;
	int                Bar;
};
