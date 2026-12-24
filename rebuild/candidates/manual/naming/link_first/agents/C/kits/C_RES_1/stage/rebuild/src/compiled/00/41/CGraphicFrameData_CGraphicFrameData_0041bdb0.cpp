// CGraphicFrameData::~CGraphicFrameData() -- uninitialise if still initialised, then release the texture counted pointer
// Leaf: ??1CGraphicFrameData@@QAE@XZ
// Retail: Fable.exe @ 0x0041BDB0, 60 bytes, `ret`, no direct reference (reached from the ??_G / array helpers).
// Catalog label CGraphicFrameData::`scalar_deleting_destructor' names the wrong special member: nothing is freed and
// there is no flags argument; this is the plain destructor (the Ego_r.pdb ??_GCGraphicFrameData@@QAEPAXI@Z wraps it).
// Body: if (IsInitialised) (bit 4 of the bitfield byte +0x1a) Uninitialise() (0x009FCBA0, which itself clears that bit);
// then PTexture's ~CCountedPointer: if Info, --RefCount and at zero DeleteFunc(Data) (__fastcall) + operator delete(Info)
// (0x00BFE9BC); Data = Info = 0.
// Layout: Ego_r.pdb CGraphicFrameData (27 bytes): ReferenceCount +0, Data +4, PTexture +8 (CCountedPointer<CTexture>),
// TLX/TLY/Width/Height/Pitch +0x10..+0x18, bitfield byte +0x1a (Alpha, BooleanAlpha, UsesSurface, SectionOfTPage,
// IsInitialised, ScreenGraphic).
// Inline: Ego_d and FableWin have it in ui_sprite.obj, no function calls this address, and retail has it expanded in 0x009FE6C0 (lib_graphic_data_bank.obj);
//   so it is an inline function of its class, from engine/CGraphicFrame.h, and a pick-any COMDAT here.
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#include "engine/CGraphicFrame.h"

// Emitter: VC7.1 puts the pick-any copy of an inline destructor into an object only where code uses it; this file-local helper is that use, nothing more (not retail's).
namespace {
void Destroy(CGraphicFrameData* data)
{
    data->CGraphicFrameData::~CGraphicFrameData();
}
}
