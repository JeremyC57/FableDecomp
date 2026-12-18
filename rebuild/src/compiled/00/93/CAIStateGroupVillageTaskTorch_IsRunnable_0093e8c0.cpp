// CAIStateGroup_VillageTaskTorch::IsRunnable() -- clear the task, ask the creature's village for a torch task; keep it only when the task's torch exists and its graphic appearance has the torch dummy object (else clear it again); runnable when a task remains
// Leaf: ?IsRunnable@CAIStateGroup_VillageTaskTorch@@UAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093E8C0, length 318 bytes (plain `ret`, virtual).
// Callees: CBaseIntelligentPointer ctor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / dtor 0x00A01C10 (PTask
//          assignments through CIntelligentPointer<CVillageTaskTorch> temporaries, vtable 0x0128B088), GFGetPVillageInterface
//          0x007EE540, CTCVillage::GetBestTorchTaskForThing 0x006590C4 (forwards to 0x00660034 on TorchTasks +0x4c),
//          CTCGraphicAppearance::GetDummyObject 0x004C08C0 (name = the global CCharString 0x013BACA0).
// Layout: Ego_r.pdb CAIStateGroup_VillageTaskTorch: PTCVillageMember +0x14, PTask +0x18; the task's torch pointer +0x08;
//          the thing's graphic appearance component cached at +0x64.
// Shape: a named appearance local, an uninitialised CRightHandedSet and a GetCreature() accessor; the task is read into a
// named local before reaching its torch pointer (`lea ecx,[eax+8]`), and the pointer assignment reads the source item into
// a local before SetPItem (so `&PTask` is formed after the GetPItem call, as retail).
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BACA0 ACTION_POINT_01 (global, const; initializer 0x0121E980), was g_TorchDummyName.
class CCharString { public: void* PStringData; };
extern const CCharString ACTION_POINT_01;            // 0x013BACA0 (dynamically initialised global name)
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector First; C3DVector Second; };
struct CTCGraphicAppearance {
    bool GetDummyObject(const CCharString& name, long zero1, unsigned long zero2, C3DVector* position, CRightHandedSet* orientation, float scale);   // 0x004C08C0
};
class CThing { public:
    unsigned char _pad[0x64];
    CTCGraphicAppearance* PTCGraphicAppearance; // +0x64
};
class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    void* m_pItem;                              // +0x04
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    void* GetPItem() const;                     // 0x00A01B50
    void SetPItem(CBaseObject* item);                  // 0x00A01B90
};
struct CThingPointer : CBaseIntelligentPointer {
    CThing* GetThing() const { return (CThing*)GetPItem(); }
};
class CVillageTaskTorch { public:
    unsigned char _pad[8];
    CBaseIntelligentPointer PTorch;             // +0x08 CIntelligentPointer<CThing>
};
struct CTaskPointer : CBaseIntelligentPointer { // CIntelligentPointer<CVillageTaskTorch>, vtable 0x0128B088
    virtual void v00();
    CTaskPointer(CVillageTaskTorch* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CTaskPointer& operator=(const CTaskPointer& other) { void* item = other.GetPItem(); SetPItem((CBaseObject*)item); return *this; }
    CVillageTaskTorch* GetTask() const { return (CVillageTaskTorch*)GetPItem(); }
};
class CThingAICreature;
class CTCVillageMember;
class CTCVillage { public:
    CVillageTaskTorch* GetBestTorchTaskForThing(const CThing& thing);   // 0x006590C4 (Ego_r.pdb / FableWin.pdb)
};
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingAICreature* PCreature;                // +0x18
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
};
struct CAIStateGroup_VillageTaskTorch : CAIStateGroupBase {
    CTCVillageMember* PTCVillageMember;         // +0x14
    CTaskPointer      PTask;                    // +0x18
    CThingAICreature* GetCreature() const { return PBrain->PCreature; }
    virtual bool IsRunnable();
};

bool CAIStateGroup_VillageTaskTorch::IsRunnable()
{
    PTask = 0;
    CTCVillage* village = ((CTCVillageMember*)PTCVillageMember)->GetPVillage();
    if (village) {
        PTask = village->GetBestTorchTaskForThing(*(CThing*)GetCreature());   // CThingAICreature's CThing base is at +0 (the local model forward-declares CThingAICreature)
        if (PTask.GetTask()) {
            CVillageTaskTorch* task = PTask.GetTask();
            CThing* torch = (CThing*)task->PTorch.GetPItem();
            if (torch) {
                CTCGraphicAppearance* appearance = torch->PTCGraphicAppearance;
                C3DVector position(0, 0, 0);
                CRightHandedSet orientation;
                if (!appearance->GetDummyObject(ACTION_POINT_01, 0, 0, &position, &orientation, 1.0f))
                    PTask = 0;
            }
        }
    }
    return PTask.GetTask() != 0;
}