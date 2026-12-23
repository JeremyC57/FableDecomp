// NScript::CV_BookCollectingScript::~CV_BookCollectingScript() -- implicit quest-script destructor: free BookOwned and BookDonated, destroy and free BookDef, destroy seh_Girl and seh_Boy, destroy and free BookReactions, then ~CScriptBase
// Leaf: ??1CV_BookCollectingScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E57AA0, 265 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510.
// Identity (proven): the sole caller 0x00E57A83 is the scalar deleting destructor 0x00E57A80, slot 0 of the RTTI-less vtable
//   0x012E5EFC; that vtable is stored only by the ctor 0x00E54310 (landed), whose only caller is the Alloc 0x00E57A50
//   (`push 0B8h ; call new ; ... call 0x00E54310`), stored at 0x00CD849C by the script-registration routine right after the
//   level name "V_BookCollecting" (0x012C58CC) and the save tag "S_VBC" (0x012F774C); refs/script_recovery/conversion_queue.tsv
//   maps S_VBC -> V_BookCollecting -> Alloc 0x00E57A50. Ego_r.pdb ??0CV_BookCollectingScript@NScript@@QAE@PAVCScriptDataBase@@
//   AAVCGameScriptInterfaceBase@@@Z and the class's member list. The body stores no vtable of its own: the destructor is
//   compiler-generated. The catalog label "CParticleEmitter::~CParticleEmitter_MeshFree" is a propagated placeholder and wrong.
// Layout: Ego_r.pdb CV_BookCollectingScript (0xE4) members, 0x14 lower in retail, 4 lower after each Dinkumware vector and 8
//   lower after each Dinkumware vector<bool> (20 bytes there, STLport's 12-byte generic vector here: one byte per element, no
//   element loop): ReadingBook +0x48, BookReactions +0x4C (vector<CConversation>, 0x5C-byte elements with a virtual dtor),
//   seh_Boy +0x58, seh_Girl +0x68, DoneIntro..KeyRewarded +0x78..+0x7A, GossipState +0x7C, HasInformation +0x80,
//   BooksDonated +0x84, GoodBooksDonated +0x88, LastBookRequested +0x8C, BooksInGame +0x90, BookDef +0x94
//   (vector<CCharString>), BookDonated +0xA0, BookOwned +0xAC; retail size 0xB8 (Alloc `push 0B8h`).
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate), ~CCharString 0x0099EAE0, CConversation's virtual destructor
//   (vtable slot 0, flags 0), CScriptGameResourceObjectScriptedThingBase implicit dtor inline (PImp release, operator delete
//   0x00BFE9BC, then ~CScriptGameResourceObjectBase: vtable 0x0126008C + ~CBaseObject 0x0099A430), ~CScriptBase 0x00CBD510.
// Layout: engine/CLevelScriptBase.h declares `virtual ~CLevelScriptBase();` out of line; retail's is implicit (chunks 664/665),
//   so CLevelScriptBase<T> is a local copy of the header without the dtor declaration (NOTES.md "Header debt"). No
//   engine/CCharString.h or engine/CConversation.h exists: CCharString is the one-pointer local model of the landed quest rows,
//   CConversation the 92-byte virtual-dtor model of the landed vector<CConversation> rows (0x00F337A0).
// TU: the PDB ctor is defined with an empty body (retail's TU defines it), which emits the vtable, the scalar deleting dtor and
//   this implicit dtor; only the dtor is graded.
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptBase.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_OVERRIDES
#include "fable_string.h"
#include "engine/CConversation.h"
#include "engine/CV_BookCollectingScript.h"
namespace NScript {
CV_BookCollectingScript::CV_BookCollectingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)   // 0x00E54310
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
}
