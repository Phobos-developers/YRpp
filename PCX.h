//This can be used to load PCX files into BSurfaces!

#pragma once

#include <Drawing.h>
#include <Surface.h>
#include <GeneralDefinitions.h>

#include <Helpers/CompileTime.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>

class PCX
{
protected:
		// Load a PCX file
		bool ForceLoadFile(const char* pFileName, int flag1, int flag2)
			{ JMP_THIS(0x6B9D00); }

public:
	DEFINE_REFERENCE(PCX, Instance, 0xAC4848u)

	static WORD const DefaultTransparentColor = COLOR_PURPLE;

	// Load a PCX file
	bool LoadFile(const char* pFileName, int flag1 = 2, int flag2 = 0)
	{
		if(Instance.GetSurface(pFileName, nullptr)) {
			return true;
		}
		return Instance.ForceLoadFile(pFileName, flag1, flag2);
	}

	// Get a BSurface for a PCX file. File needs to be loaded some time first!
	BSurface* GetSurface(const char* pFileName, BytePalette * pPalette = nullptr)
		{ JMP_THIS(0x6BA140); }

	// Get the cached surface or load the PCX file first.
	BSurface* LoadSurface(const char* pFileName, int flag1 = 2, int flag2 = 0)
	{
		if (auto pSurface = GetSurface(pFileName, nullptr))
			return pSurface;

		if (!ForceLoadFile(pFileName, flag1, flag2))
			return nullptr;

		return GetSurface(pFileName, nullptr);
	}

	// Draws a PCX file
	bool BlitToSurface(RectangleStruct *BoundingRect, DSurface *TargetSurface, BSurface *PCXSurface, WORD TransparentColor = DefaultTransparentColor)
		{ JMP_THIS(0x6BA580); }

	// Draw the visible part of a 16-bit PCX using its transparent color key.
	bool BlitToSurfaceClipped(const Point2D& position, const RectangleStruct& bounds, DSurface* pTarget, BSurface* pPCX, WORD transparentColor = DefaultTransparentColor)
	{
		if (!pTarget || !pPCX || pTarget->GetBytesPerPixel() != sizeof(WORD) || pPCX->GetBytesPerPixel() != sizeof(WORD))
			return false;

		using Coordinate = std::int64_t;
		const auto left = (std::max<Coordinate>)({ 0, position.X, bounds.X });
		const auto top = (std::max<Coordinate>)({ 0, position.Y, bounds.Y });
		const auto right = (std::min<Coordinate>)({ pTarget->Width, static_cast<Coordinate>(position.X) + pPCX->Width, static_cast<Coordinate>(bounds.X) + bounds.Width });
		const auto bottom = (std::min<Coordinate>)({ pTarget->Height, static_cast<Coordinate>(position.Y) + pPCX->Height, static_cast<Coordinate>(bounds.Y) + bounds.Height });
		if (left >= right || top >= bottom)
			return false;

		auto pTargetPixels = static_cast<WORD*>(pTarget->Lock(0, 0));
		if (!pTargetPixels)
			return false;

		auto pSourcePixels = static_cast<const WORD*>(pPCX->Lock(0, 0));
		if (!pSourcePixels)
		{
			pTarget->Unlock();
			return false;
		}

		const auto targetStride = static_cast<std::ptrdiff_t>(pTarget->GetPitch()) / static_cast<int>(sizeof(WORD));
		const auto sourceStride = static_cast<std::ptrdiff_t>(pPCX->GetPitch()) / static_cast<int>(sizeof(WORD));
		const auto sourceX = static_cast<std::ptrdiff_t>(left - position.X);
		const auto sourceY = static_cast<std::ptrdiff_t>(top - position.Y);
		const auto width = static_cast<int>(right - left);
		const auto height = static_cast<int>(bottom - top);

		for (int y = 0; y < height; ++y)
		{
			auto pTargetRow = pTargetPixels + (static_cast<std::ptrdiff_t>(top) + y) * targetStride + left;
			const auto pSourceRow = pSourcePixels + (sourceY + y) * sourceStride + sourceX;
			for (int x = 0; x < width; ++x)
			{
				if (pSourceRow[x] != transparentColor)
					pTargetRow[x] = pSourceRow[x];
			}
		}

		pPCX->Unlock();
		pTarget->Unlock();
		return true;
	}

	void *Buffer;
};
