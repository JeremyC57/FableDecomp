from b3 import *
wr('0088b870','''// CAIBrain::FindNextStateGroupToUse(long priority) -- the first enabled, runnable state group whose priority is above `priority`; the list is kept in falling priority, so the walk ends at the first that is not
// Leaf: ?FindNextStateGroupToUse@CAIBrain@@AAEPAVCAIStateGroupBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088B870, 70 bytes.
// Callees: CAIStateGroupBase::IsRunnableMain 0x008FCF10.
// Classes: engine/CAIBrain.h; CAIStateGroupBase is written here because engine/CAIStateGroupBase.h does not declare IsRunnableMain.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CKeyPairCompareGreater.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/CAIBrain.h"

class CAIStateGroupBase { public:
    bool IsRunnableMain();            // 0x008FCF10
    unsigned char _pad_0x00[0x11];
    unsigned char Priority;           // +0x11
    bool          Enabled;            // +0x12
};

CAIStateGroupBase* CAIBrain::FindNextStateGroupToUse(long priority)
{
    typedef CVectorMap<long, CAIStateGroupBase*, CKeyPairCompareGreater<long, CAIStateGroupBase*> > CStateGroups;
    for (CStateGroups::iterator it = StateGroupList.begin(); it != StateGroupList.end(); ++it) {
        CAIStateGroupBase* group = it->second;
        if ((long)group->Priority <= priority)
            return 0;
        if (group->IsRunnableMain())
            return group;
    }
    return 0;
}''')
t=ro('0088bac0')
def rp(t,*L):
    for a,b in L: assert t.count(a)==1,(t.count(a),a[:90]); t=t.replace(a,b)
    return t
t=rp(t,('// Leaf: IsReadyToRunStateGroupWithHigherScriptPriorityThan\n','// Leaf: ?IsReadyToRunStateGroupWithHigherScriptPriorityThan@CAIBrain@@QAE_NJJ@Z\n'),
('CAIBrain::GetUpdateZone @ 0x0088B910 (propagated label CEngineWorldMap::BuildAndSaveSea)','CAIBrain::GetUpdateZone @ 0x0088B910'),
('CAIStateGroupBase::IsEnabledAndRunnable\n// @ 0x008FCF10','CAIStateGroupBase::IsRunnableMain\n// @ 0x008FCF10'),
('class CBrainUpdateZone { public:\n    unsigned char _pad[8];\n    unsigned long UpdatePeriod;                          // +0x08 frames between updates\n};\n','#define FABLE_RETAIL_FLIGHT_PASS29\n#include "engine/CBrainUpdateZone.h"\n'),
('    CBrainUpdateZone*       PCurrentUpdateZone;          // +0xa0','    const CBrainUpdateZone* PCurrentUpdateZone;          // +0xa0'),
('    CBrainUpdateZone* GetUpdateZone(long zone);          // 0x0088B910\n','private:\n    const CBrainUpdateZone* GetUpdateZone(long distance) const;   // 0x0088B910\npublic:\n'),
('ScriptPriorityThan(long priority, long zone);\n};','ScriptPriorityThan(long priority, long distance);\n};'),
('ScriptPriorityThan(long priority, long zone)\n{\n    CBrainUpdateZone* updateZone = GetUpdateZone(zone);','ScriptPriorityThan(long priority, long distance)\n{\n    const CBrainUpdateZone* updateZone = GetUpdateZone(distance);'),
('updateZone->UpdatePeriod','updateZone->InterruptionFrequency'),
('ScriptPriorityThan(long priority, long zone) --','ScriptPriorityThan(long priority, long distance) --'))
wr('0088bac0',t)
t=ro('0088bcb0')
t=rp(t,('class CBrainUpdateZone { public:\n    long Unknown;\n    unsigned long UpdatePeriod;                         // +4\n    unsigned long PriorityCheckPeriod;                  // +8\n};\n','#define FABLE_RETAIL_FLIGHT_PASS29\n#include "engine/CBrainUpdateZone.h"\n'),('PCurrentUpdateZone->UpdatePeriod','PCurrentUpdateZone->UpdateFrequency'),('PCurrentUpdateZone->PriorityCheckPeriod','PCurrentUpdateZone->InterruptionFrequency'))
wr('0088bcb0',t)
t=ro('0088b910'); a=t.index('// CAIBrain::GetUpdateZone(long distance)'); b=t.index('#define FABLE_RETAIL_FLIGHT')
wr('0088b910','''// CAIBrain::GetUpdateZone(long distance) const -- the last of the brain's update zones whose distance lies below `distance`, or null
// Leaf: ?GetUpdateZone@CAIBrain@@ABEPBVCBrainUpdateZone@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088B910, 101 bytes (+ int3 padding). No callees.
// Classes: CBrainUpdateZone and the vector are the shared ones; CAIBrain is written here because engine/CAIBrain.h does not declare the function.
#define FABLE_RETAIL_FLIGHT_PASS29
#include "stlport/fable_containers.h"
#include "engine/CBrainUpdateZone.h"

class CAIBrain {
    unsigned char                 _pad0[0x94];
    std::vector<CBrainUpdateZone> UpdateZones;         // +0x94
    const CBrainUpdateZone* GetUpdateZone(long distance) const;
};

const CBrainUpdateZone* CAIBrain::GetUpdateZone(long distance) const
{
    const CBrainUpdateZone* found = 0;
    for (unsigned long i = 0; i < UpdateZones.size(); ++i)
        if (UpdateZones[i].Distance < distance)
            found = &UpdateZones[i];
    return found;
}''')
wr('008fcf50','''// CAIStateGroupBase::ClearTerminateFlag() -- the group is no longer asked to end
// Leaf: ?ClearTerminateFlag@CAIStateGroupBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FCF50, 5 bytes.
// The class is written here because engine/CAIStateGroupBase.h does not declare the function.
class CAIStateGroupBase { public:
    unsigned char _pad_0x00[0x10];
    bool          Terminated;         // +0x10
    void ClearTerminateFlag();
};
void CAIStateGroupBase::ClearTerminateFlag()
{
    Terminated = false;
}''')
