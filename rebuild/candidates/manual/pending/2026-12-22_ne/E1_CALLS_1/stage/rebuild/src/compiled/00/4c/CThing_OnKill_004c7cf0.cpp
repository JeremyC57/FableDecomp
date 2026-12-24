// CThing::OnKill() -- tell the quest manager the thing is deactivated (passing whether its level is unloading), call OnKill on every component with component adds forbidden, then notify the thing manager of the kill
// Leaf: ?OnKill@CThing@@MAEXXZ
// Name (NF120, PRIORITY q3944 follow-up): Ego_r.pdb 0x004CA3B0 / FableWin.pdb 0x01CF3640 ?OnKill@CThing@@MAEXXZ (protected virtual, CThing
//   vtable slot 12); its only landed caller 0x00664370 (CThingCreatureBase::OnKill's qualified base call, now on the shared headers) binds this
//   spelling. Was public non-virtual (QAEXXZ); the local model is respelled in place (vptr at +0x00).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pThingManager (0x013B8A1C) is the private static CThing::PCurrentThingManager, read through the inline
//   static accessor GetPCurrentThingManager() as retail code outside CThing does (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pQuestManager (0x013B89FC) is the private static CCountedPointer<CQuestManager>
//   CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7CF0, 90 bytes. CThing vtable 0x01239ABC slot 12.
// Callees: CQuestManager::OnDeactivateEntity(CThing*, bool) @ 0x004AFB00 on the quest manager @ 0x013B89FC;
// for_each<pair<ETCInterfaceType, CTCBase*>*, CCallOnKill> @ 0x004CB9F0 (SGI algorithm built /Gr: first in ecx,
// last in edx, the 1-byte functor by value on the stack; manifest label "_Copy_backward<CPixelFormat*>" is
// propagated); CThingManager::OnThingKill(CThing*) @ 0x00520C80 on the thing manager @ 0x013B8A1C.
// Shape: the landed CThing::OnDie (0x004C7D50) model: Components first/last at +0x44/+0x48, AddingTCsPermitted bit 6
// of +0x93 cleared around the for_each with a value-initialised functor (`mov byte ptr [esp+4],0` into the
// `push ecx` slot). LevelIsUnloading (bit 4 of +0x93) is widened to the bool argument with
// `xor eax,eax ; mov al ; shr al,4 ; and eax,0FFFFFF01h`.
// Naming (NF491 sr491): callee ?OnThingKill@CThingManager@@QAEXPAVCThing@@@Z -> ?OnThingKill@CThingManager@@QAEXAAVCThing@@@Z (ptr2ref p0; unit with the self 0x00520C80)
class CTCBase;
class CThing;

struct SComponentPair {                              // pair<ETCInterfaceType, CTCBase*>, 8 bytes
    long     first;
    CTCBase* second;
};

class CCallOnKill { public:                                 // empty functor: p.second->OnKill()
    void operator()(SComponentPair& p) const;
};enum ETCInterfaceType { ETCInterfaceType_Force32 = 0x7fffffff };
namespace std { template <class T1, class T2> struct pair; }


namespace std { template <class T1, class T2> T2 __fastcall for_each(T1, T1, T2); }   // 0x004CB9F0

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};
class CQuestManager { public:
    void OnDeactivateEntity(CThing& thing, bool levelUnloading);   // 0x004AFB00
};

class CThingManager { public:
    void OnThingKill(CThing& thing);                 // 0x00520C80
};


class CThing {
private:
    static CThingManager* PCurrentThingManager;      // 0x013B8A1C ?PCurrentThingManager@CThing@@0PAVCThingManager@@A (private static)
public:
    static CThingManager* __fastcall GetPCurrentThingManager() { return PCurrentThingManager; }   // Ego_r / FableWin ?GetPCurrentThingManager@CThing@@SIPAVCThingManager@@XZ (inline)
private: public:
    unsigned char   m_pad04[0x40];                   // +0x04 (the vptr is +0x00)
    SComponentPair* m_componentsFirst;               // +0x44  Components (CVectorMap)
    SComponentPair* m_componentsLast;                // +0x48
    SComponentPair* m_componentsEnd;                 // +0x4c
    unsigned char   m_pad50[0x43];
    unsigned char   NotPausedDuringCutscenes : 1;    // +0x93 bit 0
    unsigned char   DeathPersistent : 1;
    unsigned char   KillOnLevelUnload : 1;
    unsigned char   ActivatedScript : 1;
    unsigned char   LevelIsUnloading : 1;            // bit 4
    unsigned char   IsAffectedByBulletTimeOverride : 1;
    unsigned char   AddingTCsPermitted : 1;          // bit 6
protected:
    virtual void OnKill();                           // slot 12
};

void CThing::OnKill()
{
    CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().OnDeactivateEntity(*this, LevelIsUnloading);
    AddingTCsPermitted = false;
    std::for_each< std::pair<ETCInterfaceType,CTCBase*>*,CCallOnKill >((std::pair<ETCInterfaceType,CTCBase*>*)m_componentsFirst, (std::pair<ETCInterfaceType,CTCBase*>*)m_componentsLast, CCallOnKill());
    AddingTCsPermitted = true;
    CThing::GetPCurrentThingManager()->OnThingKill(*this);
}