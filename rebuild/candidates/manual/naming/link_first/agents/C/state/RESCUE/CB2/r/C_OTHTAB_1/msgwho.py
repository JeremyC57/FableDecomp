import re,os,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_OTHTAB_1/'; H=S+'wt_coord/rebuild/include/engine/'; I=R+'inc/engine/'
def rd(p): return open(p,newline='').read()
def wr(p,t): open(p,'w',newline='').write(t)
def sub(t,a,b,n=1):
    assert t.count(a)>=1,(a[:60],t.count(a)); return t.replace(a,b,n)
W='account C, 2026-12-26'
# 1 CEventTalkedTo
t=rd(H+'NEntityEvents_CEventTalkedTo.h')
t=sub(t,'''    virtual EEventType GetType() const;                                  // slot 1, 0x0084AFD0
private:''','''    virtual EEventType GetType() const;                                  // slot 1, 0x0084AFD0
#ifdef FABLE_RETAIL_CEVENTTALKEDTO_GETTERS   // opt-in (%s, row 0x008D1B80): FableWin.pdb ?StatGetType@CEventTalkedTo@NEntityEvents@@SI?AW4EEventType@2@XZ and ?GetPTalkedToBy@CEventTalkedTo@NEntityEvents@@QBEPAVCThing@@XZ, inline in Fable.exe (0x008D1C46 type 2, 0x00A01B50 on +8)
    static EEventType __fastcall StatGetType() { return (EEventType)2; }
    CThing* GetPTalkedToBy() const { return TalkedToBy.Get(); }
#endif
private:'''%W)
wr(I+'NEntityEvents_CEventTalkedTo.h',t)
# 2 CEventKnockedOut
wr(I+'NEntityEvents_CEventKnockedOut.h','''#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTKNOCKEDOUT_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTKNOCKEDOUT_H
// NEntityEvents::CEventKnockedOut (new, account C, 2026-12-26, row 0x008D21B0): RTTI-less in Fable.exe (no class table is stored there). Ego_r.pdb and
// FableWin.pdb: base CEventBase, 0x10 bytes, KnockedOutBy +0x08 (private), as in Fable.exe (0x008D21B0 and 0x00811470 read the pointer at +8). Written
// functions StatGetType, GetType, the constructor, GetPKnockedOutBy and OnAdd; the copy constructor, the destructor and operator= are compiler-generated in
// both PDBs, so none is declared. CEventBase: the shared five-slot base of NEntityEvents_CEventCreatureCharging.h, as engine/NEntityEvents_CEventTalkedTo.h
// takes it. Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "rebuild_abi.h"
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NEntityEvents {
class CEventKnockedOut : public CEventBase {
public:
    static EEventType __fastcall StatGetType() { return (EEventType)8; }
    virtual EEventType GetType() const;                                  // slot 1
#ifdef FABLE_RETAIL_CEVENTKNOCKEDOUT_GETTERS   // needs CThing complete (the cast in CIntelligentPointer<CThing>::Get)
    CThing* GetPKnockedOutBy() const { return KnockedOutBy.Get(); }
#endif
    virtual void OnAdd(const CTCEntityEvents& events);                   // slot 2, 0x00811470
private:
    CIntelligentPointer<CThing> KnockedOutBy;                            // +0x08
};
}
FABLE_STATIC_ASSERT_AT(32, sizeof(NEntityEvents::CEventKnockedOut) == 0x10);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTKNOCKEDOUT_H
''')
# 3 CGameScriptThingManager
wr(I+'CGameScriptThingManager.h','''#ifndef FABLE_ENGINE_CGAMESCRIPTTHINGMANAGER_H
#define FABLE_ENGINE_CGAMESCRIPTTHINGMANAGER_H
// CGameScriptThingManager (new, account C, 2026-12-26; rows 0x00704A80, 0x008D1890, 0x008D1B80, 0x008D1DD0, 0x008D21B0). Ego_r.pdb and FableWin.pdb: no base, no virtual
// function; protected members ScriptThings (+0x00) and NullThing. Fable.exe has NullThing at +0x04 (0x00704730 copies it from there, 0x00704AF0 stores it): its
// std::list is one pointer, the PDBs' list is 12 bytes. Written in both PDBs: the default constructor, the destructor, GetNullScriptThing.
// The includer sets FABLE_RETAIL_NSCRIPT and FABLE_RETAIL_STLP_LIST first.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
class CGameScriptThingManager {
public:
    class CScriptThingInfo {                                             // Ego_r.pdb, 16 bytes
    public:
        unsigned __int64              ThingUID;                          // +0x00
        CCountedPointer<CScriptThing> PScriptThing;                      // +0x08
        CScriptThingInfo() { }
    };
    CGameScriptThingManager();                                           // 0x00704A80
    ~CGameScriptThingManager();
    CScriptThing GetNullScriptThing();                                   // 0x00704730
protected:
    std::list<CScriptThingInfo> ScriptThings;                            // +0x00
    CScriptThing                NullThing;                               // +0x04
};
FABLE_STATIC_ASSERT_AT(29, sizeof(CGameScriptThingManager) == 0x10);
#endif // FABLE_ENGINE_CGAMESCRIPTTHINGMANAGER_H
''')
# 4 CTCDoor
t=rd(H+'CTCDoor.h')
t=sub(t,'''    virtual void Copy(const CTCBase&);                                   // 12 0x007305A0
''','''    virtual void Copy(const CTCBase&);                                   // 12 0x007305A0
#ifdef FABLE_RETAIL_CTCDOOR_ISOPEN   // opt-in (%s, row 0x008D0820): ?IsOpen@CTCDoor@@QBE_NXZ (FableWin.pdb; public and written in both class records), inline in Fable.exe (0x008D086E: +0x12, +0x13, +0x10)
#ifndef FABLE_RETAIL_CTCDOOR_VANDALISM
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_DOOR; }
#endif
    bool IsOpen() const { return !Opening && !Closing && CurrentOpen; }
#endif
'''%W)
wr(I+'CTCDoor.h',t)
# 5 CQuestManager
t=rd(H+'CQuestManager.h')
a='''private:
    unsigned char _pad_0x04[0x5c - 0x04];                    // +0x04 PGameScriptThingManager'''
i=t.index(a); e=t.index('\n',i+len(a)); old=t[i:e+1]
new='''#ifdef FABLE_RETAIL_CQUESTMANAGER_GAMESCRIPTTHINGMANAGER   // opt-in (%s, row 0x008D1B80): ?GetGameScriptThingManager@CQuestManager@@QAEAAVCGameScriptThingManager@@XZ (FableWin.pdb), inline in Fable.exe, over the first member with its type of Ego_r.pdb
    class CGameScriptThingManager& GetGameScriptThingManager() { return *PGameScriptThingManager; }
private:
    CCountedPointer<class CGameScriptThingManager> PGameScriptThingManager;   // +0x04
    unsigned char _pad_0x0c[0x5c - 0x0c];                    // +0x0c RuntimeQuestPersistence .. AvailableQuestCardTypes
#else
%s#endif
'''%(W,old)
t=t[:i]+new+t[e+1:]; wr(I+'CQuestManager.h',t)
# rows
DEF='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_SCRIPT
#define FABLE_RETAIL_CQUESTMANAGER_GAMESCRIPTTHINGMANAGER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSCRIPTBASE_GETPACTIVETHREAD_INLINE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_SCRIPTFRAMES_INLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
'''
INC='''#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
#include "engine/CGameScriptThingManager.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"
#include "engine/CTCEntityEvents.h"
'''
FR='''        CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
        long last_frame = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
        long current_frame = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
'''
END='    return CQuestManager::Get().GetGameScriptThingManager().GetNullScriptThing();\n}\n'
SH='''// Class table 0x012852CC, slot %d. Retail: Fable.exe 0x%s, thiscall, `ret 4` (the hidden CScriptThing result).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the const lower bound of the component map 0x004365B0 (component 0x42, CTCEntityEvents), %s
//   CThing::GetScriptThing 0x004C7E50, CGameScriptThingManager::GetNullScriptThing 0x00704730. Data: CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass 0x013B89FC.
'''
def body(cls,get,ev):
    return '''    if (IS_THING_ALIVE(PThing)) {
%s        const CTCEntityEvents* events;
        if (PThing->PeekTC(&events)) {
            for (std::list<CCountedPointer<NEntityEvents::CEventBase> >::const_iterator it = events->GetEvents().begin();
                 it != events->GetEvents().end(); ++it) {
                NEntityEvents::CEventBase* event = (*it).Get();
                if (event->GetType() == NEntityEvents::%s::StatGetType()
                    && event->WorldFrame > last_frame && event->WorldFrame <= current_frame) {
                    NEntityEvents::%s* %s = GFDebugPDynamicCast(event, (NEntityEvents::%s*)0);
                    if (%s->%s())
                        return %s->%s()->GetScriptThing();
                }
            }
        }
    }
'''%(FR,cls,cls,ev,cls,ev,get,ev,get)
def row(a,fn,desc,slot,call,extra_def,extra_inc,b):
    t='// CGameScriptThing::%s() const -- %s\n// Leaf: ?%s@CGameScriptThing@@UBE?AVCScriptThing@@XZ\n'%(fn,desc,fn)+SH%(slot,'%08X'%int(a,16),call)
    t+=DEF+extra_def+INC+extra_inc+'\nCScriptThing CGameScriptThing::%s() const\n{\n'%fn+b+END
    wr(R+'e/%s.cpp'%a,t)
row('008d1b80','MsgWhoTalkedToMe','the script thing of whoever talked to this live thing in the current script frame interval, else the null script thing',28,"the event's GetType (slot 1),",
 '#define FABLE_RETAIL_CEVENTTALKEDTO_GETTERS\n','#include "engine/NEntityEvents_CEventTalkedTo.h"\n#include "engine/GFDebugPDynamicCast.h"\n',body('CEventTalkedTo','GetPTalkedToBy','talked_to'))
row('008d21b0','MsgWhoKnockedMeOut','the script thing of whoever knocked this live thing out in the current script frame interval, else the null script thing',33,"the event's GetType (slot 1),",
 '#define FABLE_RETAIL_CEVENTKNOCKEDOUT_GETTERS\n','#include "engine/NEntityEvents_CEventKnockedOut.h"\n#include "engine/GFDebugPDynamicCast.h"\n',body('CEventKnockedOut','GetPKnockedOutBy','knocked_out'))
row('008d1dd0','MsgWhoExpressedToMe','the script thing of the creature that performed an expression to this live thing in the current script frame interval, else the null script thing',30,"the event's GetType (slot 1),",
 '#define FABLE_RETAIL_CTHINGPHYSICAL\n#define FABLE_RETAIL_CTHINGGAMEOBJECT\n#define FABLE_RETAIL_CTHINGCREATUREBASE\n#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETTERS\n','#include "engine/CThingCreatureBase.h"\n#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"\n#include "engine/GFDebugPDynamicCast.h"\n',body('CEventExpressionPerformedTo','GetPPerformedBy','expression'))
row('008d1890','MsgWhoHitMe','the script thing of whoever hit this live thing in the current script frame interval, else the null script thing',26,"CTCEntityEvents::GetEvent<const CEventHitBy, CFilter_Bind3<CIsHitEventHasHitByThing, CIsEventCreatedAfter, CIsEventCreatedBeforeOrOn> > 0x008D4ED0, CEventHitBase::GetPHitBy 0x00810FC0,",
 '#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS\n','#include "engine/NEntityEvents_CEventHitBy.h"\n#include "engine/CFilter_Bind3.h"\n#include "engine/NEntityEvents_EventFilters.h"\n','''    if (IS_THING_ALIVE(PThing)) {
%s        const CTCEntityEvents* events;
        if (PThing->PeekTC(&events)) {
            const NEntityEvents::CEventHitBy* event;
            if (events->GetEvent(&event, CFilter_Bind3<NEntityEvents::CIsHitEventHasHitByThing, NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn>(
                    NEntityEvents::CIsHitEventHasHitByThing(), NEntityEvents::CIsEventCreatedAfter(last_frame), NEntityEvents::CIsEventCreatedBeforeOrOn(current_frame))))
                return event->GetPHitBy()->GetScriptThing();
        }
    }
'''%FR)
B='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
'''
BI='''#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
'''
wr(R+'e/008d0820.cpp','''// CGameScriptThing::IsOpenDoor() const -- whether this live thing is a door that stands open and is neither opening nor closing
// Leaf: ?IsOpenDoor@CGameScriptThing@@UBE_NXZ
// Class table 0x012852CC, slot 64. Retail: Fable.exe 0x008D0820, thiscall. Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the const lower bound of the
//   component map 0x004365B0 (component 0x26, CTCDoor).
'''+B+'#define FABLE_RETAIL_CTCDOOR\n#define FABLE_RETAIL_CTCDOOR_ISOPEN\n'+BI+'''#include "engine/CTCDoor.h"

bool CGameScriptThing::IsOpenDoor() const
{
    if (IS_THING_ALIVE(PThing)) {
        const CTCDoor* door;
        if (PThing->PeekTC(&door))
            return door->IsOpen();
    }
    return false;
}
''')
wr(R+'e/008d4690.cpp','''// CGameScriptThing::GetScriptCounter() -- the script counter
// Leaf: ?GetScriptCounter@CGameScriptThing@@UAEJXZ
// Class table 0x012852CC, slot 74. Retail: Fable.exe 0x008D4690, thiscall: ScriptCounter +0x14.
'''+B+BI+'''
long CGameScriptThing::GetScriptCounter()
{
    return ScriptCounter;
}
''')
# 00704a80 on the new header
p=R+'e/00704a80.cpp'; t=rd(p)
if 'engine/CGameScriptThingManager.h' not in t:
    i=t.index('class CGameScriptThingManager {'); j=t.index('\nCGameScriptThingManager::CGameScriptThingManager()\n{')+1
    t=t[:i]+t[j:]; t=sub(t,'inline CScriptThing::CScriptThing() { }','#include "engine/CGameScriptThingManager.h"\n\ninline CScriptThing::CScriptThing() { }'); wr(p,t)
# 00811470: the local class gives way
t=rd(glob.glob(S+'wt_coord/rebuild/src/compiled/00/81/*_00811470.cpp')[0])
i=t.index('namespace NEntityEvents {\nclass CEventBase'); j=t.index('void CEventKnockedOut::OnAdd')
t=t[:i]+'#include "engine/NEntityEvents_CEventKnockedOut.h"\n\nnamespace NEntityEvents {\n'+t[j:]
t=t.replace('m_pKnockedOutBy','KnockedOutBy')
wr(R+'e/00811470.cpp',t)
