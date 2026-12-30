#pragma once

#include "Blitter.h"

DEFINE_BLITTER(BlitTransZRemapXlatAlphaZReadWrite)
{
public:
	inline explicit BlitTransZRemapXlatAlphaZReadWrite(byte** remap, T* data, int shadecount) noexcept
	{
		Remap = remap;
		PaletteData = data;
		AlphaRemapper = AlphaLightingRemapClass::FindOrAllocate(shadecount);
	}

	virtual ~BlitTransZRemapXlatAlphaZReadWrite() override final
	{
		AlphaLightingRemapClass::Release(AlphaRemapper);
	}

	virtual void Blit_Copy(void* dst, byte* src, int len, int zval, WORD* zbuf, WORD* abuf, int alvl, int warp) override final
	{
		if (len < 0)
			return;

		auto dest = reinterpret_cast<T*>(dst);
		auto adata = Lookup_Alpha_Remapper(alvl, AlphaRemapper);

		while (len--)
		{
			byte idx = *src++;
			WORD& zbufv = *zbuf++;
			if (idx && zval < zbufv)
			{
				{
					*dest = PaletteData[(*Remap)[idx] | adata[*abuf]];
					zbufv = zval;
				}
			}

			++dest;
			++abuf;

			ZBuffer::Instance->AdjustPointer(zbuf);
			ABuffer::Instance->AdjustPointer(abuf);
		}
	}

	virtual void Blit_Copy_Tinted(void* dst, byte* src, int len, int zval, WORD* zbuf, WORD* abuf, int alvl, int warp, WORD tint)
	{
		Blit_Copy(dst, src, len, zval, zbuf, abuf, alvl, 0);
	}

	virtual void Blit_Move(void* dst, byte* src, int len, int zval, WORD* zbuf, WORD* abuf, int alvl) override final
	{
		Blit_Copy(dst, src, len, zval, zbuf, abuf, alvl, 0);
	}

	virtual void Blit_Move_Tinted(void* dst, byte* src, int len, int zval, WORD* zbuf, WORD* abuf, int alvl, WORD tint) override final
	{
		Blit_Copy(dst, src, len, zval, zbuf, abuf, alvl, 0);
	}

public:
	byte** Remap;
	T* PaletteData;
	AlphaLightingRemapClass* AlphaRemapper;
};
