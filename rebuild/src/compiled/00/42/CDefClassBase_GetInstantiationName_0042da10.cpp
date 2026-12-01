// CDefClassBase::GetInstantiationName() const -- the base default: returns a default-constructed CDefString (TablePos -1)
// Leaf: ?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042DA10, thiscall with the hidden return slot on the stack (`ret 4`): stores -1 into
//   the returned CDefString and returns its address.
// Identity: CDefClassBase vftable 0x01230BCC slot 10 (every def vftable inherits it: ??_7CHitLocationsDef@@6B@ slot 10, landed
//   witness 0x0045264E); Ego_r.pdb + FableWin.pdb ?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ.
// Respell (wfn4 F-WN3A-3): was the free stand-in ?CDefClassBase_GetInstantiationName@@YGPAHPAH@Z (__stdcall int*(int*)); now the
//   member of engine/CDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE) returning engine/CDefString.h's default (inline TablePos(-1)).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CDefString.h"   // the by-value CDefString return needs the complete type
#include "engine/CDefClassBase.h"
CDefString CDefClassBase::GetInstantiationName() const
{
    return CDefString();
}
