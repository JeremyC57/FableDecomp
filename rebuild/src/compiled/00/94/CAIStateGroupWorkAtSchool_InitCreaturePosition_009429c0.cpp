// Leaf: ?InitCreaturePosition@CAIStateGroup_WorkAtSchool@@MAE_NXZ
// Respell (agent BEH60, 2026-12-07): was ?InitCreaturePosition@CAIStateGroup_WorkAtSchool@@QAEJXZ (made-up access and long return); the PDB spelling (Ego_r +
//   FableWin) ?InitCreaturePosition@CAIStateGroup_WorkAtSchool@@MAE_NXZ (protected virtual bool) at retail vftables 0x0128BC08 / 0x0128BC44 (TellStory) slot 3.
//   Narrow respell: the row-local class declares it protected virtual (its row-local polymorphic base already has the vptr; no member moves). The bool result
//   is the int-valued `&&` returned directly (retail `mov eax,1` / shared `xor eax,eax`, as 0x00931200); the creature is read once after IsRunnable (the comma
//   operand), as retail keeps it in esi.
// CAIStateGroup_WorkAtSchool::InitCreaturePosition() -- place the teacher beside the school when the state is runnable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009429C0, length 57 bytes (+ int3 padding).
// Callees: virtual slot 11 (+0x2c, IsRunnable) on this, CBaseIntelligentPointer::GetPItem
// @ 0x00A01B50 (the creature's work-building pointer at CThingAICreature+0x170, reached through
// its inline accessor: `lea ecx,[esi+170h]`), CThingCreatureBase::AutoPlaceNearBuilding
// (CThingBuilding*, float) @ 0x00666EF0.
// Shape: the IdleAtHome @ 0x00917330 shape with the creature kept in esi (named local read before
// the 5.0f push) and the building taken from the creature itself; long result (`mov eax,1` /
// shared `xor eax,eax`). Base modelled locally (the generated header flattens it).
class CThingBuilding;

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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

class CThingAICreature { public:
    unsigned char _pad[0x170];
    CIntelligentPointer<CThingBuilding> PWorkBuilding;      // +0x170 CIntelligentPointer<CThingBuilding>
    CThingBuilding* GetPWorkBuilding() { return PWorkBuilding.GetPItem(); }
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingAICreature* Creature;                 // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};

struct CAIStateGroup_WorkAtSchool : CAIStateGroupBase {
protected:
    virtual bool InitCreaturePosition();        // slot 3 (Ego_r + FableWin MAE_N: protected virtual bool)
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00666EF0 ?AutoPlaceNearBuilding@CThingCreatureBase@@QAE_NPBVCThingBuilding@@M@Z (was ?AutoPlaceNearBuilding@CThingAICreature@@QAE_NPAVCThingBuilding@@M@Z)
class CThingCreatureBase { public: bool AutoPlaceNearBuilding(CThingBuilding const*, float); };
bool CAIStateGroup_WorkAtSchool::InitCreaturePosition()
{
    CThingAICreature* creature;
    return IsRunnable()
        && (creature = PBrain->Creature, reinterpret_cast<CThingCreatureBase*>(creature)->AutoPlaceNearBuilding(creature->GetPWorkBuilding(), 5.0f));
}
