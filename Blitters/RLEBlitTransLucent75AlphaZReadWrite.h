#pragma once

#include "Blitter.h"

DEFINE_RLE_BLITTER(RLEBlitTransLucent75AlphaZReadWrite)
{
public:
	inline explicit RLEBlitTransLucent75AlphaZReadWrite(T* data, WORD mask, int shadecount) noexcept
	{
		PaletteData = data;
		Mask = mask;
		AlphaRemapper = AlphaLightingRemapClass::FindOrAllocate(shadecount);
	}

	virtual ~RLEBlitTransLucent75AlphaZReadWrite() override final
	{
		AlphaLightingRemapClass::Release(AlphaRemapper);
	}

	virtual void Blit_Copy(void* dst, byte* src, int len, int line, int zbase, WORD* zbuf, WORD* abuf, int alvl, int warp, byte* zadjust)
	{
		auto dest = reinterpret_cast<T*>(dst);
		auto adata = Lookup_Alpha_Remapper(alvl, AlphaRemapper);

		Process_Pre_Lines<true, true>(dest, src, len, line, zbuf, abuf);

		auto handler = [this, adata](T& dest, byte srcv, int zbase, WORD& zbufv, signed char zadjustv, WORD abufv)
		{
			int zval = zbase - zadjustv;
			if (zval < zbufv)
			{
				dest = 3 * (Mask & (dest >> 2)) + (Mask & (PaletteData[srcv | adata[abufv]] >> 2));
				zbufv = zval;
			}
		};

		Process_Pixel_Datas<true, true>(dest, src, len, zbase, zbuf, abuf, zadjust, handler);
	}

	virtual void Blit_Copy_Tinted(void* dst, byte* src, int len, int line, int zbase, WORD* zbuf, WORD* abuf, int alvl, int warp, byte* zadjust, WORD tint)
	{
		Blit_Copy(dst, src, len, line, zbase, zbuf, abuf, alvl, warp, zadjust);
	}

public:
	T* PaletteData;
	AlphaLightingRemapClass* AlphaRemapper;
	WORD Mask;
};
