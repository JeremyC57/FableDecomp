// CSurface::CopyToMemory(const C2DBoxI* dest_area, void* pdest, const C2DBoxI* src_area, long dest_pitch) -- lock the surface and copy it into linear memory: a non-linear (block-compressed) format as one GetByteLength block, a linear one row by row (the source box's height in rows of the surface width times the byte depth, the given or locked pitch); then unlock
// Leaf: ?CopyToMemory@CSurface@@QAEXPBVC2DBoxI@@PAX0J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F39A0, 346 bytes, __fastcall, `ret 10h`; no direct callers.
// Name: Ego_r.pdb 0x00B476B0 + FableWin.pdb 0x030C7BC0 ?CopyToMemory@CSurface@@QAEXPBVC2DBoxI@@PAX0J@Z (the manifest label
//   "CSurface_CopySurfaceData" is descriptive and wrong; Ego_r order CopyFromSurface 0x009F37E0, CopyToMemory, CopyFromMemory 0x009F3B00).
// Shape: FableWin.pdb /Od 0x030C7BC0 statement for statement (lib_surface.obj locals this, dest_area, pdest, src_area, dest_pitch, pf,
//   src_rect, dest_rect, lock, ubdest, line_length, y). Its four ASSERTs ("Areas must be same size", "Area outside surface", "Surface
//   copy to memory failed!", "Surface must have same pitch" / "Can only copy whole surface if non linear") are compiled out in
//   release, so dest_rect is dead and only src_rect's TLY / BRY stay live; the row copy reads from row 0 of the lock (original).
// Callees: CSurface::Lock 0x009F33E0 (same-TU body via the landed FABLE_RETAIL_CSURFACE_LOCK_BODY, as the 0x009F3B00 sibling),
//   CPixelFormat::Initialise(_D3DFORMAT) 0x009E3830 (inline GetPixelFormat), CSurface::GetByteLength 0x009F2FC0,
//   CPixelFormat::GetByteColourDepth 0x009E3800; IDirect3DSurface9::GetDesc (+0x30) / UnlockRect (+0x38); GD3DFormats[].Linear 0x0129BA60.
// Header opt-ins: new add-only FABLE_RETAIL_CSURFACE_COPYTOMEMORY (the member declaration); the rest existing.
// Pick-any: ?GetWidth@CSurface@@QBEKXZ (bound 0x00415BD0) and ?GetHeight@CSurface@@QBEKXZ (bound 0x00415BF0) are NEQ and not
//   referenced by the leaf (it expands both): under FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE (needed by the leaf and the Lock body) the
//   copies expand GetDesc, the retail copies call GetDimensions 0x009F2F90. Bound at HEAD: debt, queued (EXTRA_RULES 2026-11-21).
//   The Lock copy 0x009F33E0 (leaf-called) and the GetPixelFormat / Unlock / GetDimensions copies are EQ.
// Grade: RELOCATION_MATCH (b1208 run 20)
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_ISLINEAR
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYTOMEMORY
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY_BODY
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_CSURFACE_LOCK
#define FABLE_RETAIL_CSURFACE_LOCK_BODY
#include <stddef.h>
#include <string.h>
#include "engine/Direct3DSurface9.h"
#include "engine/C2DExtentsI.h"
#include "engine/C2DBoxI.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"

void CSurface::CopyToMemory(const C2DBoxI* dest_area, void* pdest, const C2DBoxI* src_area, long dest_pitch)
{
    C2DBoxI src_rect;
    C2DBoxI dest_rect;
    if (src_area)
        src_rect = *src_area;
    else if (dest_area)
        src_rect.Initialise(0, 0, dest_area->GetWidth(), dest_area->GetHeight());
    else
        src_rect.Initialise(0, 0, GetWidth(), GetHeight());
    if (dest_area)
        dest_rect = *dest_area;
    else
        dest_rect.Initialise(0, 0, src_rect.GetWidth(), src_rect.GetHeight());
    CSurfaceLockedRect lock = Lock(0);
    if (!lock.PMem)
        return;
    if (dest_pitch == 0)
        dest_pitch = lock.Pitch;
    const CPixelFormat& pf = GetPixelFormat();
    if (!pf.IsLinear()) {
        memcpy(pdest, lock.PMem, GetByteLength());
    } else {
        unsigned char* ubdest = (unsigned char*)pdest;
        long line_length = GetWidth() * pf.GetByteColourDepth();
        for (long y = 0; y < src_rect.GetHeight(); ++y)
            memcpy(ubdest + y * dest_pitch, lock.PMem + y * lock.Pitch, line_length);
    }
    Unlock();
}