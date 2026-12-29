// CAIBrain::ForceReset(CBrainOutput& output) -- terminates the active state group, pumps updates until none is in flight, cleans it up and hands back its last output; clears the active and pending groups; true when an output was copied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088BA40, length 113 bytes.
// Leaf: ?ForceReset@CAIBrain@@QAE_NAAVCBrainOutput@@@Z
// Callees: CAIStateGroupBase::Terminate @ 0x008FCF40, this brain's virtual slot 1 (+0x04),
// CAIStateGroupBase::CleanupMain @ 0x008FD050, CBrainOutput::operator= @ 0x0088C840.
// Caller: CAIBrain::ForceReset() (0x0088BB60) passes a stack CBrainOutput.
// Shape: the result is a bool local that starts false (`xor bl,bl`) and takes OutputValid when the output is
// copied; both group pointers are cleared on every path.
// Layout: the retail CAIBrain is the PDB layout (engine/CAIBrain.h) shifted down by one dword from +0x28 on (the
// retail CVectorMap is 0x10 bytes), as the landed 0x0088B810 / 0x0088B870 found -- modelled locally because
// engine/CAIBrain.h does not declare UpdateStateGroup: Component +0x14, Creature +0x18, StateGroupList +0x28 (8-byte {key, group} pairs),
// PActiveStateGroup +0x38, PLastStateGroup +0x3c, PPendingStateGroup +0x40, Output +0x44 (CBrainOutput, 0x48),
// OutputValid +0x8c, UpdatingStateGroup +0x8d, PCurrentUpdateZone +0xa0, OnKillCalled +0xa4.
// CAIStateGroupBase (PDB): ScriptAIPriority +8, Terminated +0x10, Priority +0x11, Enabled +0x12.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#include "engine/campfire_types.h"

class CAIStateGroupBase { public:
    virtual void v00(); virtual void v01();
    virtual void OnStart();                              // slot 2 (+0x08)
    void*         PBrain;                                // +0x04
    long          ScriptAIPriority;                      // +0x08
    void*         Name;                                  // +0x0c CCharString
    bool          Terminated;                            // +0x10
    unsigned char Priority;                              // +0x11
    bool          Enabled;                               // +0x12
    void Terminate();                                    // 0x008FCF40 (Terminated = true)
    void CleanupMain();                                  // 0x008FD050
    bool IsRunnableMain();                         // 0x008FCF10
    void Activate();                                     // 0x008FCF50
};
struct CStateGroupEntry {
    long               Key;                              // +0x00
    CAIStateGroupBase* Group;                            // +0x04
};
class CBrainUpdateZone { public:
    unsigned char _pad[8];
    unsigned long UpdatePeriod;                          // +0x08 frames between updates
};
class CMainGameComponent { public:
    unsigned long GetFrameNumber();                      // 0x004167C8
};
struct CThingAICreatureCalls {
    unsigned char    _pad[0x18];
    unsigned __int64 m_updateOffset;                     // +0x18 per-creature frame offset (64-bit)
};

class CAIBrain { public:
    virtual void v00();
    virtual void UpdateStateGroup();                     // slot 1 (+0x04)
    unsigned char           _pad04[0x10];
    CMainGameComponent*     Component;                   // +0x14
    CThingAICreatureCalls*  Creature;                    // +0x18
    unsigned char           _pad1c[0x0c];
    CStateGroupEntry*       StateGroupBegin;             // +0x28 StateGroupList (retail CVectorMap)
    CStateGroupEntry*       StateGroupEnd;               // +0x2c
    unsigned char           _pad30[0x08];
    CAIStateGroupBase*      PActiveStateGroup;           // +0x38
    CAIStateGroupBase*      PLastStateGroup;             // +0x3c
    CAIStateGroupBase*      PPendingStateGroup;          // +0x40
    CBrainOutput            Output;                      // +0x44
    bool                    OutputValid;                 // +0x8c
    bool                    UpdatingStateGroup;          // +0x8d
    bool                    StateGroupUpdated;           // +0x8e
    bool                    InitialisedCreaturePosition; // +0x8f
    void*                   PBrainDef;                   // +0x90
    unsigned char           UpdateZones[0x0c];           // +0x94 retail vector
    CBrainUpdateZone*       PCurrentUpdateZone;          // +0xa0
    bool                    OnKillCalled;                // +0xa4
    CBrainUpdateZone* GetUpdateZone(long zone);          // 0x0088B910
    void OnKill();
    bool ForceReset(CBrainOutput& output);
    bool IsReadyToRunStateGroupWithHigherScriptPriorityThan(long priority, long zone);
};

bool CAIBrain::ForceReset(CBrainOutput& output)
{
    bool copied = false;
    if (PActiveStateGroup) {
        if (!PActiveStateGroup->Terminated)
            PActiveStateGroup->Terminate();
        while (UpdatingStateGroup)
            UpdateStateGroup();
        OutputValid = false;
        PActiveStateGroup->CleanupMain();
        if (OutputValid) {
            copied = OutputValid;
            output = Output;
        }
    }
    PPendingStateGroup = 0;
    PActiveStateGroup = 0;
    return copied;
}