// CSkyDef::operator=(const CSkyDef&) -- memberwise copy: CParentDefClassBase part, the thirteen sun/moon/star scalars, then the lens-flare element vector; returns *this
// Leaf: ??4CSkyDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046F4F0, length 117 bytes.
// Pragma: #pragma optimize("s", on) -- the def module is size-optimised (every scalar goes through eax).
// Callees: CParentDefClassBase::operator= @ 0x00431ED0, vector<CLensFlareElementDef>::operator= @ 0x0046F565.
// Identity: the catalog label "CParentDefClassBase::operator=" is propagated. Slot 19 (Copy) of CSkyDef's
// vtable 0x0123353C is the 5-byte `jmp 0x0046F4F0` right before this body (the landed 0x0046F4EB). The PDB CSkyDef members sit 4
// bytes lower in retail (12-byte retail SubDefInfoMap): SunRadius +0x3c .. TwinkleMax +0x70,
// FlareElements +0x74 (retail size 0x84).
// Shape: compiler-style memberwise assignment written out -- base part out of line, then each member in
// declaration order; the vector goes through its out-of-line operator=.
// Names (wfr3 C08): moved off the row-local CSkyDef / CLensFlareElementDefVector models onto engine/CSkyDef.h (FABLE_RETAIL_CSKYDEF_COPY_DECLS
//   declares this operator=; FlareElements is the header's std::vector<CLensFlareElementDef>) and the STLport vector's out-of-line
//   operator= (FABLE_RETAIL_STLP_VECTOR_ASSIGN, declaration only), so the call binds
//   ??4?$vector@VCLensFlareElementDef@@V?$allocator@VCLensFlareElementDef@@@std@@@std@@QAEAAV01@ABV01@@Z (was the stand-in
//   ??4CLensFlareElementDefVector@@QAEAAU0@ABU0@@Z).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSKYDEF_COPY_DECLS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "rebuild_abi.h"
#include "engine/CSkyDef.h"
#pragma optimize("s", on)

CSkyDef& CSkyDef::operator=(const CSkyDef& other)
{
    CParentDefClassBase::operator=(other);
    SunRadius = other.SunRadius;
    SunTexture = other.SunTexture;
    MoonRadius = other.MoonRadius;
    MoonTexture = other.MoonTexture;
    SunFlareRadius = other.SunFlareRadius;
    SunFlareTexture = other.SunFlareTexture;
    StarTexture = other.StarTexture;
    StarChartTextureSize = other.StarChartTextureSize;
    StarSize = other.StarSize;
    StarChartFilter = other.StarChartFilter;
    TwinkleInterval = other.TwinkleInterval;
    TwinkleSpeed = other.TwinkleSpeed;
    TwinkleMin = other.TwinkleMin;
    TwinkleMax = other.TwinkleMax;
    FlareElements = other.FlareElements;
    return *this;
}
