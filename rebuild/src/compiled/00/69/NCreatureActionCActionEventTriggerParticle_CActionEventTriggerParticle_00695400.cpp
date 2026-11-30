// NCreatureAction::CActionEventTriggerParticle::CActionEventTriggerParticle(long a, CThingCreatureBase& b, CGameCameraManager& c) -- inlined event base (CBase(), a cleared flag byte at +4), the three words at +8/+0xc/+0x10, this class's vtable, two CCharStrings at +0x18 / +0x1c default-constructed out of line, a cleared byte at +0x21
// Leaf: ??0CActionEventTriggerParticle@NCreatureAction@@QAE@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z
// Naming (NF544, 2026-11-30): Ego_r.pdb / FableWin.pdb: (long, CThingCreatureBase&, CGameCameraManager&), the Alloc arguments; the inlined
//   novtable base stores ActivationFrame, &thing and &camera manager at +0x08 / +0x0c / +0x10 (Ego_r CActionEventBase: PThing,
//   PCameraManager pointers; were three longs). engine/NCreatureActionEvents.h declares only the default constructor (NF533-1). Was
//   ??0CActionEventTriggerParticle@NCreatureAction@@QAE@JJJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00695400, length 63 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CCharString::CCharString() @ 0x0099E4B0 twice. Vtable 0x0125C0D8 = NCreatureAction::CActionEventTriggerParticle (rtti-vtables.tsv). Shape: the
// three arguments are loaded into ecx/eax/edx first, the flag byte and the three words belong to an intermediate `novtable` base (see the landed CActionEventRemoveObject @ 0x006922C0:
// they are all stored before this class's vtable, around the first string's `lea ecx`), then the vtable, the two strings, the trailing byte, and `this` is returned.
// The chunk label "CEnginePrimitiveManager::CEnginePrimitiveManager" is propagated (the 0x0069xxxx module is game code).
#include "fable_string.h"

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

class CThingCreatureBase;
class CGameCameraManager;
namespace NCreatureAction {
struct __declspec(novtable) CActionEventBase : CBaseClass {   // abstract: no vtable store of its own; it owns the flag and the three words
    bool m_bTriggered;                             // +0x04
    long m_a;                                      // +0x08
    CThingCreatureBase* m_b;                       // +0x0c PThing
    CGameCameraManager* m_c;                       // +0x10 PCameraManager
    CActionEventBase(long a, CThingCreatureBase& b, CGameCameraManager& c) : CBaseClass(), m_bTriggered(false), m_a(a), m_b(&b), m_c(&c) { }
};

struct CActionEventTriggerParticle : CActionEventBase {               // vtable 0x0125C0D8
    long        m_d;                               // +0x14 (not initialised here)
    CCharString m_name;                            // +0x18
    CCharString m_param;                           // +0x1c
    bool        m_flag0;                           // +0x20 (not initialised here)
    bool        m_flag;                            // +0x21
    virtual void v00();
    CActionEventTriggerParticle(long a, CThingCreatureBase& b, CGameCameraManager& c);
};
}

NCreatureAction::CActionEventTriggerParticle::CActionEventTriggerParticle(long a, CThingCreatureBase& b, CGameCameraManager& c)
    : CActionEventBase(a, b, c)
    , m_name(), m_param()
    , m_flag(false)
{
}