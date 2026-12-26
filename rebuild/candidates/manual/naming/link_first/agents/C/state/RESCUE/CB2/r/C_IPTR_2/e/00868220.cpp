// NCreatureMode::CModeDrained::CModeDrained(CThing&, CThing&) -- CModeStandBase(thing), the "DRAINED" group filter, PDrainer = drainer, DrainerMode = the type of the drainer's current creature mode
// Leaf: ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@0@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Naming (NF147, 2026-11-20; q6408 follow-up): own parameters respelled from the stand-in (CThing*, CThing*) to the PDB (CThing&, CThing&)
//   (Ego_r.pdb 0x0083E1B0 / FableWin.pdb 0x0281FB70 ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@0@Z; the body, the same code: both arrive
//   as pointers); its one landed caller 0x008676A0 binds the PDB spelling in the same hand-back.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x00868220, 214 bytes (`ret 8`). Vtable 0x01268234 = NCreatureMode::CModeDrained.
// Callees: CModeStandBase::CModeStandBase(CThing&) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 / SetPItem 0x00A01B90;
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020; CTCCreatureModeManager::GetCurrentMode 0x0073A6E0
// (manifest label "CPixelShader::CountReferences" is propagated); CTCCreatureModeManager::CModeBase::GetModeType is vtable slot 1.
// Layout (retail, as the landed one-argument overload 0x007413C0): Filter +0x68, PDrainer +0x74, DrainerMode +0x7c.
// CThing: interface bitset +0x20 (type 0x31 = CTCCreatureModeManager, bit 17 of the second word), interface map +0x44.
// Shape: the inline out-parameter GetInterface (the not-found arm leaves the out pointer untouched, so retail
// reads the shared key/out frame slot); the mode type comes from a virtual call on GetCurrentMode().
// Name fix (agentNF6 2026-11-10): CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 is ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ (Ego_r.pdb / FableWin.pdb; engine/CTCCreatureModeManager.h): const, returns a reference to the nested CTCCreatureModeManager::CModeBase.
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAINED_CTOR
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAINED_CTORS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeDrained.h"

namespace NCreatureMode {
CModeDrained::CModeDrained(CThing& thing, CThing& drainer)
    : CModeStandBase(thing)
    , Filter("DRAINED")
    , PDrainer(&drainer)
{
    CTCCreatureModeManager* modes;
    drainer.GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    DrainerMode = modes->GetCurrentMode().GetType();
}
}
