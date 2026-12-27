// CGameScriptThing::CGameScriptThing(CWorld*) -- the empty script thing: no thing, default name, zero positions, the owning world
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CFF60, length 123 bytes (padded to 128).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (NULL), CCharString::CCharString @ 0x0099E4B0 (x2),
//          CCharString::operator= @ 0x0099EFB0 from the static default name @ 0x013BAFCC.
// Vtables: CGameScriptThing 0x012852CC, CIntelligentPointer<CThing> 0x01238C6C.
// Shape: the +4/+8 zero words stored BEFORE the class vtable belong to a `__declspec(novtable)` CScriptThing base whose
// member has an inline constructor; the intelligent pointer is built by its (CThing*) constructor with NULL; the name
// assignment and the 64-bit UID clear are body statements (after the init list).
// Leaf: ??0CGameScriptThing@@QAE@PAVCWorld@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
class CThing;
class CWorld;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
struct CCountedPointerWords {                      // the script thing's counted-pointer pair (+0x04 / +0x08)
    void* m_pObject;
    void* m_pCount;
    CCountedPointerWords() : m_pObject(0), m_pCount(0) {}
};
struct __declspec(novtable) CScriptThing : CBaseClass { // the script-facing interface: no vtable store of its own
    CCountedPointerWords m_ref;                    // +0x04
    CScriptThing() {}
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer() {}
    CIntelligentPointer(T* item) { SetPItem(item); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CCharString { public:
    void* m_pData;
    CCharString();                                 // 0x0099E4B0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};
namespace { extern CCharString SThingNullName; }         // 0x013BAFCC (the default script-thing name)
#include "engine/C3DVector.h"
class CGameScriptThing : public CScriptThing { public:
    CIntelligentPointer<CThing> PThing;            // +0x0c
    long             ScriptCounter;                // +0x14
    unsigned __int64 ThingUID;                     // +0x18
    CCharString      Name;                         // +0x20
    CCharString      DataString;                   // +0x24
    C3DVector        Pos;                          // +0x28
    C3DVector        HomePos;                      // +0x34
    float            AngleXY;                      // +0x40
    CWorld*          World;                        // +0x44
    virtual void v00();                            // own vtable (0x012852CC)
    CGameScriptThing(CWorld* world);
    CGameScriptThing(CWorld* world, CThing* thing);
    void InitFromThing(CThing* thing);             // 0x008CFFE0
};

CGameScriptThing::CGameScriptThing(CWorld* world)
    : PThing(0), ScriptCounter(0), Pos(0.0f, 0.0f, 0.0f), HomePos(0.0f, 0.0f, 0.0f), AngleXY(0.0f), World(world)
{
    Name = SThingNullName;
    ThingUID = 0;
}