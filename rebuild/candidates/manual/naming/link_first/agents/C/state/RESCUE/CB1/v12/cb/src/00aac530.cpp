// CSoundEmitterLH::CSoundEmitterLH(CSoundManagerLH* manager) -- CBaseClass, the owning manager at +4, this class's vtable, an empty retail list at +0x14 (its sentinel node malloc'd inline), three cleared flag bytes, the manager's next emitter id at +0x1c; the position (+8..+0x10) is left unset
// Leaf: ??0CSoundEmitterLH@@QAE@PAVCSoundManagerLH@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAC530, length 72 bytes (+8 int3), `ret 4`.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, malloc @ 0x00BFEA0E (the 16-byte list sentinel),
//   CSoundManagerLH::GetNextEmitterID @ 0x00A3E420 (post-increments the manager's emitter counter; result at +0x1c; chunk 687 -- the landed
//   CSoundManagerLH ctor 0x00A3EF00 passes `this`; was the propagated CGameScriptThing::DecrementScriptCounter -- naming wave 20).
// Identity: vtable 0x0129E6EC = CSoundEmitterLH (rtti-vtables.tsv); the one-argument sibling of the landed
//   CSoundEmitterLH(thing, position) @ 0x00AAC580 (same model). The catalog label
//   "NHeroInformationScreens_CBase_Constructor" comes from the propagated CBase name of the 0x0099A2D0 call.
// Shape: the three flag bytes are all false here, so VC shares one zero register (ebx) between the list head's
//   pre-allocation zero store and the three byte stores; the position members get no initialiser (no stores).
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the class comes from engine/CSoundEmitterLH.h, the callee 0x00A3E420 has its own name AllocateSampleID.
// One file with the destructor 0x00AAC4F0 and the second constructor 0x00AAC580, in the order of Fable.exe. The compiler writes the class table here and with it
//   the deleting destructor 0x00AACEA0, which has the destructor expanded; it also writes CASoundEmitter's constructor 0x00AAB980 and deleting destructor 0x00AAB9A0.
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
#define FABLE_RETAIL_CASOUNDEMITTER_INLINE_CTOR
#include "engine/CSoundManagerLH.h"
#include "engine/CSoundEmitterLH.h"

CSoundEmitterLH::~CSoundEmitterLH()                                  // 0x00AAC4F0
{
    StopAllSamples();
}

CSoundEmitterLH::CSoundEmitterLH(CSoundManagerLH* manager)
    : PManager(manager)
    , Positional(false), Playing(false), Active(false)
    , EmitterID(PManager->AllocateSampleID())
{
}

CSoundEmitterLH::CSoundEmitterLH(CSoundManagerLH* manager, const C3DVector& position)       // 0x00AAC580
    : PManager(manager)
    , Position(position)
    , Positional(true), Playing(false), Active(false)
    , EmitterID(PManager->AllocateSampleID())
{
}
