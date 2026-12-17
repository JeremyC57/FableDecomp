// CDefPointer::Reset(T*) -- adopt a raw pointer: release the current def (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CDefPointer@$$CBVCSpecialAbilitiesLightningSpellDef@@@@QAEXPBVCSpecialAbilitiesLightningSpellDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A31D0, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const CSpecialAbilitiesLightningSpellDef>::Reset(const CSpecialAbilitiesLightningSpellDef*) that the tc_will_lightning TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\tc_will_lightning.obj module stream lists ?Reset@?$CDefPointer@$$CBVCSpecialAbilitiesLightningSpellDef@@@@QAEXPBVCSpecialAbilitiesLightningSpellDef@@@Z.
// Placement: the module lists one Reset(const T*) name of this shape and the retail TU holds exactly one such copy (count-equal).
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the adopting body
// is the per-row opt-in FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT of engine/CDefPointer.h (coordinator ruling 4, 2026-12-17).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "engine/CDefPointer.h"
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"

template void CDefPointer<const CSpecialAbilitiesLightningSpellDef>::Reset(const CSpecialAbilitiesLightningSpellDef*);
