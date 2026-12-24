// CEntitySoundDef::CEntitySoundDef() -- def default constructor: CSubDefClassBase base, vtable, the sound map's two vector maps emptied, then the sound identifier string
// Leaf: ??0CEntitySoundDef@@QAE@XZ
// Retail: Fable.exe @ 0x0045647D, 52 bytes (/Os def module: unaligned entry), thiscall `ret`, returns this.
// Identity: the stored vtable 0x01233A44 is RTTI .?AVCEntitySoundDef@@; PDB name set `??0CEntitySoundDef@@QAE@XZ`; only
// caller the def factory thunk at 0x0045CDFE.
// Callees: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0; CCharString::CCharString() 0x0099E4B0.
// Layout: Ego_r.pdb CEntitySoundDef: SoundMap (CSoundMap) +0x28 = SoundMap CVectorMap<unsigned long,CSoundPair> +0x28 and
// CriteriaMap CVectorMap<unsigned long,CDefString> +0x38 (retail CVectorMap 0x10: CArray +0, Compare +0xC, Dirty +0xD),
// SoundIdentifier +0x48 (Ego_r +0x50), VoicePitchOverride +0x4C, AnimCriteriaClipDistance +0x50.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CENTITYSOUNDDEF_PASS22_SOUNDMAP
#define FABLE_RETAIL_CENTITYSOUNDDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CENTITYSOUNDDEF_COPY_DECLS
#define FABLE_RETAIL_CENTITYSOUNDDEF_RTTI_DECLS
#include "engine/CEntitySoundDef.h"
#pragma optimize("s", on)   // this module is compiled for size: the deleting destructor ends in `pop ecx`

CEntitySoundDef::CEntitySoundDef()
{
}
