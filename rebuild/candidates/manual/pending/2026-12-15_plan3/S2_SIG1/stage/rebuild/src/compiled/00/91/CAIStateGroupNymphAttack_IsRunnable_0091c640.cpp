// CAIStateGroup_NymphAttack::IsRunnable() -- the nymph component is active and its target is in line of sight.
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the call to 0x0091C220: ?IsTargetInLineOfSight@CAIStateGroup_NymphAttack@@QAE_NPAVCThing@@@Z -> ?IsTargetInLineOfSight@CAIStateGroup_NymphAttack@@AAE_NPAVCThingCreatureBase@@@Z (Ego_r + FableWin)
// Leaf: ?IsRunnable@CAIStateGroup_NymphAttack@@UAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091C640, length 95 bytes (+ int3 padding). Vtable slot 11 of
// CAIStateGroup_NymphAttack (0x01289E78).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined interface lookup on PBrain->Creature, type 0xF5 = bit 21
// of the bitset dword at +0x3c), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the component's target pointer
// at +0x68), IsTargetInLineOfSight(CThingCreatureBase*) @ 0x0091C220.
// Shape: lookup tested, the component's flag byte at +0x59 tested (`mov cl ; test cl,cl`), then the line-of-sight
// result is returned as is; both misses share the `xor al,al` tail. Frame: one `push ecx` for the key.
class CTCBase;
class CThing;
class CThingCreatureBase;

#include "engine/C3DVector.h"

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with LowerBound @ 0x0040F020 -- the shape of the landed
// GetInterface_0x.. bodies, inlined into the AI bodies through GetTC<T>().
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CWorld;

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
protected:
    const CWorld& PeekWorld() const;    // 0x008FCFA0 (PBrain->+0x1c->+0x24)
public:
    unsigned long* GetPWorldSeed() const;       // 0x008FCFD0 (world random seed)
    void Terminate();                           // 0x008FCF40 (Terminated = true)
    bool IsStopping();                          // 0x008FD010
    long AIAction_DoNothing();                  // 0x0097E200 (EAIActionReturn)
};

class CTCNymph { public:                               // interface type 0xF5 component
    unsigned char _pad[0x59];
    bool m_active;                              // +0x59
    unsigned char _pad5a[0xe];
    CIntelligentPointer<CThing> PTarget;            // +0x68 CIntelligentPointer<CThingCreatureBase> (read as a CThing pointer: CThingCreatureBase is only declared here)
};

struct CAIStateGroup_NymphAttack : CAIStateGroupBase {
private:
    bool IsTargetInLineOfSight(CThingCreatureBase* target);   // 0x0091C220
public:
    virtual bool IsRunnable();
};

bool CAIStateGroup_NymphAttack::IsRunnable()
{
    CTCNymph* pNymph;
    if (PBrain->PCreature->GetTC(TCI_NYMPH, &pNymph)) {
        if (pNymph->m_active)
            return IsTargetInLineOfSight(reinterpret_cast<CThingCreatureBase*>(pNymph->PTarget.Get()));   // same pointer: CThing is CThingCreatureBase's primary base
    }
    return false;
}