// NScript::CV_AmbushScamScript::CAS_Trickster::Init() -- set up the ambush-scam trickster: make the hero and the trickster mutual allies, wander around its current position (min 0, max the script def's AmbushScamTricksterWanderMax), scripting state group 4, both random-speech indices 5, and flag it as having information
// Leaf: ?Init@CAS_Trickster@CV_AmbushScamScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountInfo (= CCPPointerInfo) members unchanged are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E2BD80, length 313 bytes.
// Callees (all virtual, through Game at +0x4 = CGameScriptInterface, slots from ghidra_out/cgsi_slots_aligned.tsv):
//          GetHero (70, +0x118) x2, EntitySetThingAsAllyOfThing (599, +0x95c) x2, SetWanderCentrePoint (763, +0xbec),
//          SetWanderMinDistance (766, +0xbf8), SetWanderMaxDistance (769, +0xc04), SetScriptingStateGroup (784, +0xc40),
//          SetThingHasInformation (360, +0x5a0); CScriptThing::GetPos (slot 6, +0x18) on Me. Data: pGlobalScriptDef @ 0x0143E90C
//          (retail AmbushScamTricksterWanderMax at +0x29c = PDB +0x2a0, the block sits 4 bytes below the PDB offsets).
// Layout: Ego_r.pdb CEntityScriptBase (vptr, Game +4, Me +8) + CAS_Trickster (ParentClass +0x14, PMasterData +0x18,
//          lastRandomSpeechIdx1 +0x1c, lastRandomSpeechIdx2 +0x20).
// Shape: the landed CAS_Ambusher::Init (0x00E2BC10) ally round trip (outer slot fetched first, `this` re-read); each by-value
//          CScriptThing is built in its argument slot by the IMPLICIT copy ctor (CBaseClass vtable 0x01231710, then CScriptThing
//          0x01238C8C) over a CCountedPointer member with a user copy ctor (Data, Info, AddRef) -- a user CScriptThing copy ctor
//          reads the source through the cached &Me register instead of `this`-relative; the C3DVector argument is evaluated
//          first (right to left) and copied from GetPos()'s reference by a memberwise USER copy ctor (the implicit one
//          reorders the Y store); the float distances travel as dwords.
// Naming wave 35: identity reg 00e2b14c "AS_Trickster" in 00e2b090; Alloc 00e2bc90; vtable 012e2850 slot 2; PDB ?Init@CAS_Trickster@CV_AmbushScamScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CAS_Trickster::Init (wave3/labels_alloc.tsv); PDB ?Init@CAS_Trickster@CV_AmbushScamScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CAS_Trickster@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "engine/C3DVector.h"
enum EScriptingStateGroups { SCRIPTING_STATE_GROUP_4 = 4 };
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
namespace NScript {
class CV_AmbushScamScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CAS_Trickster;
};
}
using NScript::CV_AmbushScamScript;
namespace NScript {
class CV_AmbushScamScript::CAS_Trickster {
public:
    virtual void v00();
    CGameScriptInterface* Game;                    // +0x04
    CScriptThing          Me;                      // +0x08
    void*                 ParentClass;             // +0x14 CV_AmbushScamScript*
    void*                 PMasterData;             // +0x18 CQ_SunnyvaleMasterData*
    long                  lastRandomSpeechIdx1;    // +0x1c
    long                  lastRandomSpeechIdx2;    // +0x20
private:
    virtual void Init();                          // PDB ?Init@CAS_Trickster@CV_AmbushScamScript@NScript@@EAEXXZ
};
}

void NScript::CV_AmbushScamScript::CAS_Trickster::Init()
{
    Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
    Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
    Game->SetWanderCentrePoint(Me, Me.GetPos());
    Game->SetWanderMinDistance(Me, 0.0f);
    Game->SetWanderMaxDistance(Me, pGlobalScriptDef->AmbushScamTricksterWanderMax);
    Game->SetScriptingStateGroup(Me, SCRIPTING_STATE_GROUP_4);
    lastRandomSpeechIdx1 = 5;
    lastRandomSpeechIdx2 = 5;
    Game->SetThingHasInformation(Me, true, false, false);
}