// CMinimapData::CMinimapData() -- default constructor: empty theme list and colour table, an empty surface and texture, no colours
// Leaf: ??0CMinimapData@@QAE@XZ
// Retail: Fable.exe @ 0x00642A30, 45 bytes, thiscall plain `ret` (`mov eax,ecx` first).
// Identity (proven): stores CSurface's vtable 0x0122F84C at +0x14 and zeroes exactly the CMinimapData members at their retail
// offsets; Ego_r.pdb ??0CMinimapData@@QAE@XZ (one constructor). Caller 0x0082BB04 builds the frame object.
// Callees: none (STLport vector, CSurface and CTexture constructors inline).
// Shape: members in declaration order; CSurface() leaves PAllocatedMemory (+0x20) unset.
// Layout: the shared engine/CMinimapData.h.
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMINIMAPDATA_CTOR_DECL
#define FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "engine/CMinimapData.h"

CMinimapData::CMinimapData()
    : MaxMinimapThemeColours(0)
{
}
