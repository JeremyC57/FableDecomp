# the caller rows of C_R3HDR_0: names of the homes, shared headers. After port_h0.py.
import glob
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/src/compiled/'; O=L+'in/C_R3HDR_0/src/'
D='#define FABLE_RETAIL_'
rd=lambda r: open(glob.glob(W+'*/*/*_%s.cpp'%r)[0]).read()
def put(r,*p,cuts=()):
    t=rd(r)
    for a,b in p: assert a in t,(r,a); t=t.replace(a,b)
    for a,e,b in cuts: i=t.index(a); j=t.index(e,i)+len(e); t=t[:i]+b+t[j:]
    open(O+r+'.cpp','w').write(t.rstrip('\n')+'\n')
EV=D+'CCHARSTRING\n'+D+'CSYMBOLMAP\n'+D+'UPDATE_ACTION_ANIMATION_PASS29\n#include "stlport/fable_containers.h"\n#include "fable_string.h"\n#include "engine/NAnimationEvents_CManager.h"\n'
put('006923a0',('        CAnimManager_Calls* manager = GetAnimManager_006f90b0();\n        if (manager->','        NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();\n        if (manager.'),('return manager->','return manager.'),
 (D+'BASE_OBJECT\n',D+'BASE_OBJECT\n'+EV.split('#inc')[0]),('#include "engine/CCreatureActionBase.h"\n','#include "engine/CCreatureActionBase.h"\n#include "stlport/fable_containers.h"\n#include "fable_string.h"\n#include "engine/NAnimationEvents_CManager.h"\n'),('\nclass CCharString;\n','\n'),
 ('the anim-manager getter @ 0x006F90B0\n// (returns the global @ 0x013BABB4; its "GFGetPreMainMemoryUsed" label is propagated)','NAnimationEvents::GetGameEventManager\n// @ 0x006F90B0 (returns the global @ 0x013BABB4)'),('   CCreatureActionBaseVirtuals view. The manager callees keep their HEAD stand-in spellings. Bytes unchanged.','   CCreatureActionBaseVirtuals view. Bytes unchanged.'),
 cuts=[('struct CAnimManager_Calls {','};\n\n',''),('CAnimManager_Calls* __fastcall GetAnimManager_006f90b0();','\n\n','')])
put('00856a20',('    CAnimManager_Calls* manager = GetAnimManager();\n','    NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();\n'),('manager->','manager.'),('class CCharString;\n',EV),
 ('the anim-manager getter @ 0x006F90B0 (__fastcall, no arguments; label "GFGetPreMainMemoryUsed" propagated)','NAnimationEvents::GetGameEventManager @ 0x006F90B0 (__fastcall, no arguments)'),
 cuts=[('struct CAnimManager_Calls {','};\n',''),('CAnimManager_Calls* __fastcall GetAnimManager();','\n','')])
t='''// CCreatureActionBase::InitialiseActionPause() -- asks the event manager whether the action's animation has the event ACTION_PAUSE_ON_THIS_FRAME; the answer is not used
// Leaf: ?InitialiseActionPause@CCreatureActionBase@@AAEXXZ
// Name: Ego_r.pdb 0x00518CA0 + FableWin.pdb 0x01DB4C10 ?InitialiseActionPause@CCreatureActionBase@@AAEXXZ; the caller 0x00694890 (UpdateActionAnimation) binds it.
// Callees: GetAnimationIndex (slot 7), NAnimationEvents::GetGameEventManager 0x006F90B0, NAnimationEvents::CManager::AnimHasEvent 0x006F9720.
// Data symbol (NF415, 2026-11-25): the event name was the bare VA 0x13bac90; it is the const CCharString
//   ACTION_PAUSE_ON_THIS_FRAME @ 0x013BAC90 (Ego_r.pdb + FableWin.pdb `dynamic initializer for 'ACTION_PAUSE_ON_THIS_FRAME'';
//   reloc_bindings ?ACTION_PAUSE_ON_THIS_FRAME@@3VCCharString@@B, defined by the landed initializer row 0x0121E900).
'''+D+'BASE_OBJECT\n'+D+'CCREATUREACTIONBASE\n'+D+'CCHARSTRING\n'+D+'CSYMBOLMAP\n'+D+'UPDATE_ACTION_ANIMATION_PASS29\n'+D+'CCREATUREACTIONBASE_UPDATEANIM\n'+'''#include "engine/CCreatureActionBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
extern const CCharString ACTION_PAUSE_ON_THIS_FRAME;   // 0x013BAC90

void CCreatureActionBase::InitialiseActionPause()
{
    long animation = GetAnimationIndex();
    if (animation > 0) {
        NAnimationEvents::CManager& manager = NAnimationEvents::GetGameEventManager();
        manager.AnimHasEvent(animation, ACTION_PAUSE_ON_THIS_FRAME);
    }
}
'''
open(O+'00692380.cpp','w').write(t)
put('006f9130',(' float GetEmbeddedEventTime(unsigned long,const CCharString&)const;','private:\n float GetEmbeddedEventTime(unsigned long,const CCharString&)const; // private in Ego_r.pdb 0x0071E7B0 and FableWin.pdb'))
t='''// NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long animation, const CCharString& event) const -- the time of an animation event in seconds: the event's part of the duration (from the embedded events when they are enabled and the animation carries the event, else from the manager's own event table) times the animation's duration
// Leaf: ?GetEventTimeInSeconds@CManager@NAnimationEvents@@QBEMKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9790, length 141 bytes.
// Name: Ego_r.pdb 0x0071EE50 + FableWin.pdb; the callers 0x006946C0, 0x00694890 and 0x00858A20 bind it.
// Callees: CMeshDataBank::PeekAnimation @ 0x00A242C0, C3DAnimationInfo::GetAnimationStats @ 0x00A269C0 (counted pointer by hidden result),
//   AnimHasEmbeddedEvent @ 0x006F90D0, GetEmbeddedEventTime @ 0x006F9130, GetExtraEventTime @ 0x006F96C0, operator delete @ 0x00BFE9BC.
// Shape: the product is held in a `double` local and returned as `(float)seconds`: VC7.1 then stores it into the dead
//   `animation` argument slot (`fst [esp+18h]`) before popping edi/esi; a float local or the product returned directly
//   pops first.
'''+''.join(D+x+'\n' for x in 'CCHARSTRING CSYMBOLMAP UPDATE_ACTION_ANIMATION_PASS29 NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS ANIMATION_EVENTS_LOAD_PASS29 CCOUNTEDPOINTER'.split())+'''#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/CCountedPointer.h"
class C3DAnimationStats { public:                    // Duration is private in engine/C3DAnimationStats.h, which has no getter for it yet
    unsigned char _pad[0xc];
    float         Duration;                        // +0x0c
};
class C3DAnimationInfo { public:
    CCountedPointer<const C3DAnimationStats> GetAnimationStats() const;   // 0x00A269C0
};
class CMeshDataBank { public:
    const C3DAnimationInfo* PeekAnimation(unsigned long animation) const;   // 0x00A242C0
};
float NAnimationEvents::CManager::GetEventTimeInSeconds(unsigned long animation, const CCharString& event) const
{
    CCountedPointer<const C3DAnimationStats> stats = MeshDataBank->PeekAnimation(animation)->GetAnimationStats();
    float time;
    if (UseEmbeddedEvents && AnimHasEmbeddedEvent(animation, event))
        time = GetEmbeddedEventTime(animation, event);
    else
        time = GetExtraEventTime(animation, event);
    double seconds = time * stats->Duration;
    return (float)seconds;
}
'''
open(O+'006f9790.cpp','w').write(t)
put('00b21630',('CCountedPointer<CSplineRandomOffsetData>  Spl','CCountedPointer<CSplineRandomOffsetData>  Spl'),('C3DMeshFileUniqueVerticesChunk::WriteToFile','C3DMeshFileUniqueVerticesChunk::WriteToFile'),
 ('class CPSCSplineBase : public CPSCBase { public:          // vtable 0x012A0B14\n','class CPSCSplineBase : public CPSCBase { public:          // vtable 0x012A0B14\n    class CSplineRandomOffsetData { public:\n        void WriteBinary(CDataOutputStream& stream) const;     // 0x00B20630\n    };\n    class CSplinePosParamData { public:\n        void WriteBinary(CDataOutputStream& stream) const;     // 0x00B20B10\n    };\n'),
 cuts=[('struct CSplineRandomOffsetData {','};\n\n',''),('struct CSplinePosParamData {','};\n\n','')])
put('00b22310',('        CSplineRandomOffsetData& operator=(const CSplineRandomOffsetData& other);   // 0x00B20B60','        void Copy(const CSplineRandomOffsetData& other);           // 0x00B20B60 (private in FableWin.pdb; see the header)' if 0 else '        void Copy(const CSplineRandomOffsetData& other);           // 0x00B20B60'),
 ('*SplineRandomOffsetData.Data = *source->SplineRandomOffsetData.Data;','SplineRandomOffsetData->Copy(*source->SplineRandomOffsetData.Data);'),('0x00B211B0 / operator= 0x00B20B60','0x00B211B0 / Copy 0x00B20B60'))
t=rd('009d5240'); i=t.index('class CBankFileAsync')


t=rd('009eb430'); i=t.index('#include "fable_compiler.h"')
t=t[:i].replace('looked up through a ToLower temporary passed to an inline FindInput wrapper (a\n// direct `RegisteredConsoleInputs.find(...)` hoists the map\'s `lea` above the ToLower call)','looked up through a ToLower temporary passed to the map\'s inline find')+''.join(D+x+'\n' for x in 'CCHARSTRING CCHARSTRING_GETASLOWERCASE STLP_LIST_BASE_OUTOFLINE CSTRINGPARSER CPARSEDITEM CPARSEDITEM_ISSTRING STLP_MAP STLP_TREE_MFIND_DECL CCONSOLE_REGISTEREDINPUTS CCONSOLE_RUNCOMMANDLINE CCONSOLECOMMANDLINE_GETSTRING'.split())+'''#include "engine/CConsole.h"
#include "engine/CStringParser.h"
#include "engine/CParsedItem.h"
class CConsoleInputBase { public:
    virtual void v00();
    virtual void Execute(const CCharString& commandLine, CConsole* console);  // slot 1 (+0x04)
};
CCharString __fastcall operator+(const char* text, const CCharString& string);    // 0x0099F690

void CConsole::RunCommandLine()
{
    CStringParser parser(FrontCommandLine.GetString(), 0, CCharString(""), 0);
    CParsedItem item;
    if (parser.ReadNextItem(item)) {
        if (item.IsString()) {
            CCharString name = item.GetString();
            std::map<CCharString, CCountedPointer<CConsoleInputBase> >::iterator it = RegisteredConsoleInputs.find(name.GetAsLowerCase());
            CConsoleInputBase* input = 0;
            if (it != RegisteredConsoleInputs.end())
                input = it->second.Get();
            if (!input)
                SendMessageToUser("unknown input - " + name);
            else
                input->Execute(FrontCommandLine.GetString(), this);
        } else
            SendMessageToUser("command line was not a string");
    }
}
'''
open(O+'009eb430.cpp','w').write(t)
t=rd('009d5240'); i=t.index('class CBankFileAsync')
open(O+'009d5240.cpp','w').write(t[:i].rstrip('\n')+'\n'+''.join(D+x+'\n' for x in 'STATICBLOCKS_TEXTURE_HELPERS CBANKFILEASYNC_SETENABLEFAILUREHANDLING CBANKFILEASYNC_POOLALLOCFLAGS'.split())+'''#include "engine/CBankFileAsync.h"

void __fastcall CBankFileAsync::SetEnableFailureHandling(bool enable)
{
    PoolAllocFlags = enable ? 0 : 2;
}
''')
