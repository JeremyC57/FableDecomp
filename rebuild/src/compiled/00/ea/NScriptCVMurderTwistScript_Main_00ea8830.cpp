// NScript::CV_MurderTwistScript::Main() -- the Murder Twist quest main: bind the leader / brothers / friends / buried-gem entity scripts and spawn the MagicRuneProcess and GemsFoundProcess threads
// Leaf: ?Main@CV_MurderTwistScript@NScript@@UAEXXZ
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA8830, 0x3da bytes, plain `ret`.
// Callees: operator new 0x00BFEA1A, CCharString 0x0099EBF0 / 0x0099EC30 / ~ 0x0099EAE0, AddEntityScriptBinding 0x00CB8230
//   (binding vtable 0x012EE73C), CScriptBase::PostAddScriptedEntities 0x00CB8930, CSpawnedFuncBase 0x00CDD450 (spawn vtable
//   0x012EE648), AddSpawnedFunction 0x00CB7E50; threads MagicRuneProcess 0x00EA8C20, GemsFoundProcess 0x00EAD9F0;
//   CGameScriptInterface slot 64.
// Naming wave 35: identity outer script vtable 012ee634 slot 2 (slot 1 RegisterMain pushes "Main" 0x012C2F94); enclosing 00ea8830 (slot 2) registers 7 entity scripts whose PDB Alloc outer is CV_MurderTwistScript; PDB ?Main@CV_MurderTwistScript@NScript@@; refs=1; was CV_MurderTwistScript::Main (namespace spelling) (wave3/labels_alloc.tsv); PDB ?Main@CV_MurderTwistScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CV_MurderTwistScript@@UAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
};
// Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CCountedPointer.h"                     // CCountedPointer<T> for CSpawnedFuncBase::PPredicate (header contract)
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY   // the copy of ~CSpawnedFuncBase calls the predicate pointer destructor, as 0x00CDD4C0 does
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"                         // vtable per instantiation; ctor inline, slot 4 SuspendableProcess

class CScriptThing;
class CScriptDataBase;
class CEntityScriptBase;
class CActiveEntityScriptBase;
#include "engine/CCountedPointer.h"

#define FABLE_RETAIL_NSCRIPT
// CEntityScriptBinding<T>: the shared retail template. Class table 0x012EE73C: GetEntityScriptName 0x00EA8C10, CreateActiveEntityScript 0x00EAD860; the names stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#include "engine/CEntityScriptBinding.h"

class CGameScriptInterface;
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
class CV_MurderTwistScript : public CScriptBase {
public:
    struct CMurderTwistLeader {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_MurderTwistScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00EA8E50
    };
    struct CMurderTwistBrotherYounger {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_MurderTwistScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00EAAE40
    };
    struct CMurderTwistBrother {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_MurderTwistScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00EAAF10
    };
    struct CMurderTwistBrotherOlder {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_MurderTwistScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00EABA10
    };
    struct CMurderTwistBrotherFriend {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_MurderTwistScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00EAC4E0
    };
    struct CMurderTwistBrotherOlderFriend {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_MurderTwistScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00EACDE0
    };
    struct CMurderTwistBuriedGem {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_MurderTwistScript& parent, CScriptDataBase* data, const CScriptThing& thing);   // 0x00EAD730
    };
    CGameScriptInterface* Game;                          // +0x40
    void* PMasterData;                                   // +0x44
    void MagicRuneProcess();                             // 0x00EA8C20
    void GemsFoundProcess();                             // 0x00EAD9F0
public:
    virtual void Main();                          // PDB ?Main@CV_MurderTwistScript@NScript@@UAEXXZ
};
}
using NScript::CV_MurderTwistScript;

void NScript::CV_MurderTwistScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CV_MurderTwistScript>("MurderTwistLeader", this, &CMurderTwistLeader::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_MurderTwistScript>("MurderTwistBrotherYounger", this, &CMurderTwistBrotherYounger::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_MurderTwistScript>("MurderTwistBrother", this, &CMurderTwistBrother::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_MurderTwistScript>("MurderTwistBrotherOlder", this, &CMurderTwistBrotherOlder::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_MurderTwistScript>("MurderTwistBrotherFriend", this, &CMurderTwistBrotherFriend::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_MurderTwistScript>("MurderTwistBrotherOlderFriend", this, &CMurderTwistBrotherOlderFriend::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_MurderTwistScript>("MurderTwistBuriedGem", this, &CMurderTwistBuriedGem::Alloc, 0));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
    AddSpawnedFunction(new CSpawnedFunc<CV_MurderTwistScript>("MagicRuneProcess", 0, this, &CV_MurderTwistScript::MagicRuneProcess), CCharString(""));
    AddSpawnedFunction(new CSpawnedFunc<CV_MurderTwistScript>("GemsFoundProcess", 0, this, &CV_MurderTwistScript::GemsFoundProcess), CCharString(""));
}