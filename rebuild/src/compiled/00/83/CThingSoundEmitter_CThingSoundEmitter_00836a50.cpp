// CThingSoundEmitter::~CThingSoundEmitter() -- hand the thing's sound emitter back to the sound manager (CASoundManager::DestroyPEmitter), clear the attached-thing intelligent pointer, then the member and CThing base destructors
// Leaf: ??1CThingSoundEmitter@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00836A50, length 128 bytes (plain `ret`). Vtables: CThingSoundEmitter
// 0x01272C24 (stored at entry), CIntelligentPointer<CThing> 0x01237F1C (the temporary's).
// Callees: CASoundManager::DestroyPEmitter (PSoundManager 0x013B8394 slot 5, +0x14),
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, ::SetPItem 0x00A01B90, ::GetPItem 0x00A01B50,
// ::~CBaseIntelligentPointer 0x00A01C10, CThing::~CThing 0x004C8310.
// Owner note (audio layer): this is the CThingSoundEmitter thing class (true class, vtable 0x01272C24 verified by
// rtti-vtables.tsv); retail layout (Ego_r.pdb is packed here and lacks the +0x98 sound object, as recorded by the
// landed ctor 0x008367B0): sound object +0x98, AttachedToThing +0x9c, PAttachedThing (CIntelligentPointer<CThing>,
// 8 bytes) +0x9d (unaligned: `#pragma pack(1)`), ContinuePlayingAfterAttachedThingDeath +0xa5, Pos +0xa6.
// Shape: the clearing assignment `PAttachedThing = CIntelligentPointer<CThing>(0)` written out: a named cleared
// pointer (inline ctor stores the derived vtable after the base ctor; implicit dtor calls the base dtor), its
// GetPItem result in a named local, then the member's SetPItem -- only the named item local forms the member
// address (`lea edi,[esi+9Dh]`) after the GetPItem call as retail does; edi is reused for the member's dtor.
// Model (agentSND2, 2026-11-10): the shared engine/CThingSoundEmitter.h with the opt-ins FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
//   (+0x98 PSoundEmitter, the virtual destructor) and _MEMBERS (PAttachedThing / Pos typed, packed), engine/CASoundManager.h's
//   PSoundManager and slot 5 DestroyPEmitter; was a local CSoundSystem::ReleaseSoundObject stand-in and a local class model.
// Agent BEH23 (2026-12-06, the 0x004C9030 unit; T3 nf310 lines 1016 / 1030, 0x00836A50 binder): CThing.h FABLE_RETAIL_CTHING_DTOR declares
//   the protected virtual ~CThing (Ego_r + FableWin ??1CThing@@MAE@XZ), so the base-destructor call binds it at 0x004C8310 in place of the
//   implicit ??1CThing@@UAE@XZ this TU used to emit itself as a COMDAT (with its member destructors: those COMDATs, no retail home here, go).
// Agent BEH24 (2026-12-06, the 0x004C9030 unit; T3 nf310 line 1030, landing beh23_rsN ruling 1): the TU sees the ctor row 0x008367B0's
//   class (the same opt-in set: CThing FABLE_RETAIL_CTHING_ORIGINAL_VTABLE / _ORIGINAL_SAVE / _CLASSTYPE_CTOR / _OPERATORDELETE / _MOREACCESS,
//   CThingSoundEmitter _CTOR / _OVERRIDES, CMainGameComponent _EDITOR), so the vftable it emits is retail's 46-slot ??_7CThingSoundEmitter
//   0x01272C24 (was a 4-slot table: GATE2 BAD) and its ??_GCThingSoundEmitter is the 28-byte call form of retail 0x00836C10: VC7.1 does not
//   inline this destructor there (retail's own TU holds both, 0x00836A50 and 0x00836C10). The destructor bytes are unchanged (EQ 115).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_CTOR
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CMainGameComponent.h"
#include "engine/CASoundManager.h"
#include "engine/CThingSoundEmitter.h"

CThingSoundEmitter::~CThingSoundEmitter()
{
    if (PSoundEmitter)
        PSoundManager->DestroyPEmitter(PSoundEmitter);
    CIntelligentPointer<const CThing> cleared(0);
    const CThing* item = cleared.Get();
    PAttachedThing.Set(item);
}
