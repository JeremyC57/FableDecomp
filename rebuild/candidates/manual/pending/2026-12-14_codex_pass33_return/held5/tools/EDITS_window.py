# EDITS_window.py <repo> <stage ev_window> <stage ev_callers> : the merge-rule edit list of the CSoundEvent landing. Every staged file is the
# landed file with only (1) the row's own same-TU CheckState body removed (strip_checkstate.py, done before this script for the 14 providers),
# (2) respelt declarations / calls / Leaf lines, each replacement asserted. No statement changes; landed tests are not touched.
import sys,re,os,glob
repo,W,C=sys.argv[1:4]
D='// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.'
def path(addr):
    return glob.glob(f'{repo}/rebuild/src/compiled/00/*/*_{addr}.cpp')[0]
def edit(addr,dst,reps=(),words=(),leaf=None,note=None,descr=True,after=()):
    src=path(addr); rel=os.path.relpath(src,repo); out=os.path.join(dst,rel)
    s=open(out if os.path.exists(out) else src,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'
    for a,b in reps:
        assert s.count(a)>=1,(addr,a); s=s.replace(a,b)
    for a,b in words:
        assert re.search(r'\b'+a+r'\b',s),(addr,a); s=re.sub(r'\b'+a+r'\b',b,s)
    for a,b in after:   # comment fixes, written against the text after the word respells
        assert s.count(a)>=1,(addr,a); s=s.replace(a,b)
    L=s.split(nl); i=[k for k,l in enumerate(L) if l.startswith('// Leaf:')]
    if leaf:
        if i: L[i[0]]='// Leaf: '+leaf
        else: L.insert(1,'// Leaf: '+leaf); i=[1]
    if note: L.insert((i[0]+1) if i else 1,note)
    elif descr and not any(l.startswith('// Descriptive') for l in L): L.insert((i[0]+1) if i else 1,D)
    os.makedirs(os.path.dirname(out),exist_ok=True); open(out,'w',encoding='utf-8',newline='').write(nl.join(L))
M='@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z'
# --- the 14 providers (already stripped into W) ---
edit('00c20850',W,leaf='?WaitForData'+M)
edit('00c20880',W,leaf='?WaitForMemory'+M)
edit('00c20920',W,leaf='?StopWaitingForData'+M)
edit('00c20b00',W,leaf='?PlayVirtual'+M)
edit('00c20bb0',W,leaf='?StopVirtual'+M)
edit('00c21780',W)
# the stream buffer: the class name of the landed selves 0x00C26410 / 0x00C26480 (?AddUsers@CStreamBuffer@@QAEXPAUCPanel@@J@Z, ?RemoveUsers@...),
# bound here under exactly those spellings (was the stand-in CSoundChannel::Start / Stop)
AU=('void Start(CSoundEventManager* manager, long priority);','void AddUsers(struct CPanel* panel, long priority);')
RU=('void Stop(CSoundEventManager* manager, long priority);','void RemoveUsers(struct CPanel* panel, long priority);')
edit('00c20950',W,[AU,RU,('m_pChannel->Start(manager,','m_pChannel->AddUsers((CPanel*)manager,')],[('CSoundChannel','CStreamBuffer')],leaf='?WaitForPhysicalPlayer@CSoundEvent@@QAEXPAUCSoundEventManager@@PAUCStreamBuffer@@@Z')
edit('00c209c0',W,[AU,RU,('channel->Stop(manager,','channel->RemoveUsers((CPanel*)manager,')],[('CSoundChannel','CStreamBuffer')],leaf='?StopWaitingForPhysicalPlayer@CSoundEvent@@QAEPAUCStreamBuffer@@PAUCSoundEventManager@@@Z')
edit('00c20a20',W,[AU,RU,('m_pChannel->Start(manager,','m_pChannel->AddUsers((CPanel*)manager,')],[('CSoundChannel','CStreamBuffer')],leaf='?PlayPhysical@CSoundEvent@@QAEXPAUCSoundEventManager@@PAUCStreamBuffer@@PAUCPhysicalPlayer@@@Z')
edit('00c20b50',W,[AU,RU,('channel->Stop(manager,','channel->RemoveUsers((CPanel*)manager,')],[('CSoundChannel','CStreamBuffer')],leaf='?StopPhysical@CSoundEvent@@QAEPAUCStreamBuffer@@PAUCSoundEventManager@@@Z')
edit('00c20ce0',W,[AU,RU,('m_pChannel->Stop(manager,','m_pChannel->RemoveUsers((CPanel*)manager,'),('m_pChannel->Start(manager,','m_pChannel->AddUsers((CPanel*)manager,')],[('CSoundChannel','CStreamBuffer')],leaf='?SetPriority@CSoundEvent@@QAEXPAUCSoundEventManager@@J@Z')
edit('00c21560',W,[('void* LeaveState2(','void  LeaveState2('),('void* LeaveState3(','struct CStreamBuffer* LeaveState3('),('void* LeaveState4(','void  LeaveState4('),
                   ('void* LeaveState5(','void  LeaveState5('),('void* LeaveState6(','struct CStreamBuffer* LeaveState6(')],
     [('LeaveState2','StopWaitingForData'),('LeaveState3','StopWaitingForPhysicalPlayer'),('LeaveState4','StopWaitingForMemory'),('LeaveState5','StopVirtual'),('LeaveState6','StopPhysical')])
edit('00c21040',W,[],[('GetLevel','GetPlaybackPosition'),('SEventLevel','SSamplePlaybackPosition')])
edit('00c20e80',W,[('CSoundParams::Matches @ 0x00C34530 (bool)','CPositionHolder::SetPosition @ 0x00C34530 (bool)'),('struct CSoundParams {','struct CPositionHolder {'),
                   ('bool Matches(long a, long b);','bool SetPosition(float first, float second);'),('CSoundParams m_params;','CPositionHolder m_params;'),
                   ('void MarkIfMatches(long a, long b);','void SetPositionParameters(float first, float second);'),
                   ('void CSoundEvent::MarkIfMatches(long a, long b)','void CSoundEvent::SetPositionParameters(float first, float second)'),('m_params.Matches(a, b)','m_params.SetPosition(first, second)')],
     leaf='?SetPositionParameters@CSoundEvent@@QAEXMM@Z')
# the position holder at event+0x38: bound under the class and signatures the unit binds through libpk/CSoundPosition.h (CQuadHolder), so the
# already split callees 0x00C34410 / 0x00C34440 / 0x00C345F0 do not gain a spelling (was the local stand-in CSoundParams)
GP=('float GetPitch(CSoundEventManager* manager);','float GetPitch(const CSoundEventManager* manager) const;')
GG=('float GetGain(CSoundEventManager* manager);','float GetGain(const CSoundEventManager* manager) const;')
for _a in ('00c20880','00c20950','00c20b00'): edit(_a,W,[GP,GG],[('CSoundParams','CQuadHolder')])
# 0x00C20A20 already takes CQuadHolder from libpk/CSoundPosition.h for GetValue: its three other holder reads go through the same header
# class (the header's opt-in declares them), in place of the local CSoundParams declarations
edit('00c20a20',W,[('#include "libpk/CSoundPosition.h"','#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33\n#include "libpk/CSoundPosition.h"'),
                   ('    float GetPitch(CSoundEventManager* manager);   // 0x00C34410\n    float GetGain(CSoundEventManager* manager);    // 0x00C34440\n',''),
                   ('    float GetDistance();                    // 0x00C345F0\n',''),
                   ('m_params.GetDistance()','m_params.PositionHolder.GetPan()'),('m_params.GetPitch(manager)','m_params.PositionHolder.GetPitch(manager)'),('m_params.GetGain(manager)','m_params.PositionHolder.GetGain(manager)')])
# --- other landed rows of the window ---
edit('00c20c10',W,[],[('GetLevel','GetPlaybackPosition'),('SEventLevel','SSamplePlaybackPosition')])
edit('00c21380',W,[],[('GetLevel','GetPlaybackPosition'),('SEventLevel','SSamplePlaybackPosition')])
edit('00c20c50',W,[],[('SetParam70','SetUserPitch')])
edit('00c20e50',W,[('class CUnprovenVector_00c345b0;','struct CSoundPosition;')],[('CUnprovenVector_00c345b0','CSoundPosition')],leaf='?Set3DPosition@CSoundEvent@@QAEXABUCSoundPosition@@@Z')
edit('00c219f0',W,[('class CInputEvent;','struct CSoundEventManager;'),('void BeginEvent(CInputEvent* event);','void StopWaitingForMemory(CSoundEventManager* manager);'),
                   ('void HandleEvent(CInputEvent* event);','void Play(CSoundEventManager* manager);'),('long ProcessEvent(CInputEvent* event);','long RetryAfterMemory(CSoundEventManager* manager);'),
                   ('::ProcessEvent(CInputEvent* event)','::RetryAfterMemory(CSoundEventManager* manager)'),('BeginEvent(event);','StopWaitingForMemory(manager);'),('HandleEvent(event);','Play(manager);')],
     [('CInputEventProcessor_00c219f0','CSoundEvent')],leaf='?RetryAfterMemory@CSoundEvent@@QAEJPAUCSoundEventManager@@@Z',
     after=[('// CSoundEvent::ProcessEvent(CInputEvent*) --','// CSoundEvent::RetryAfterMemory(CSoundEventManager*) (was the placeholder CInputEventProcessor_00c219f0\'s ProcessEvent(CInputEvent*)) --')])
edit('00c21ba0',W,[('void Init(long mode);','void CheckState(long expected);'),('Init(0);','CheckState(0);')],[('CScriptModuleBase','CSoundEvent')],leaf='??0CSoundEvent@@QAE@XZ',after=[('// CSoundEvent::CSoundEvent() --','// CSoundEvent::CSoundEvent() (was spelled with the propagated game label CScriptModule' 'Base) --'),
            # the constructor's TU emits the class vftable: its local view declares the twelve slots under the unit's spellings, so its
            # ??_7CSoundEvent@@6B@ copy is the same table as the unit's (was one stand-in slot v00)
            ('struct CSoundEvent {                 // vtable 0x012B3674\n    virtual void v00();\n',
             'struct CSoundEvent {                 // vtable 0x012B3674 (the twelve slots, as libpk/CSoundEventGroup.h declares them)\n'
             '    virtual long* GetIndexSlot();\n    virtual void ResetLevel(struct CSoundEventManager* manager);\n'
             '    virtual void SetUserGain(CSoundEventManager* manager, float gain);\n    virtual void SetPlaybackParameter(CSoundEventManager* manager, float value);\n'
             '    virtual void ResetPlaybackState(CSoundEventManager* manager);\n    virtual void Set3DPosition(CSoundEventManager* manager, const struct CSoundPosition& position);\n'
             '    virtual void SetPositionParameters(CSoundEventManager* manager, float first, float second);\n    virtual void ApplyPan(CSoundEventManager* manager, float pan);\n'
             '    virtual bool GetPositionFlag(CSoundEventManager* manager);\n    virtual float GetGain(CSoundEventManager* manager, long* remaining);\n'
             '    virtual long GetPlaybackKind(CSoundEventManager* manager);\n    virtual bool QueryAudible(CSoundEventManager* manager);\n')])
# 0x00C21C20 Initialise is NOT a merge edit: the landed text models CSoundEvent / CSoundEventManager locally and passes strict headers only
# because it hides them in a namespace; spelled CSoundEvent it would be HEADER_POLICY. Codex's shared-header unit is staged for it instead
# (stage_respell.py, source and test).
# --- the vftable 0x012B3674: the unit object emits ??_7CSoundEvent@@6B@, so the three landed slot functions carry the slot's spelling ---
# slot 9: virtual (the explicit vptr member becomes the compiler's own; same layout)
edit('00c21380',W,[('    void*         __vftable;                    // +0x00\n',''),
                   ('    float GetGain(CSoundEventManager* manager, long* muted);','    virtual float GetGain(CSoundEventManager* manager, long* muted);   // vftable slot 9 (the vptr is +0x00)')],
     leaf='?GetGain@CSoundEvent@@UAEMPAUCSoundEventManager@@PAJ@Z')
# slot 10: the placeholder class and method get the slot's name; the callee 0x00C206E0 is bound under its landed self
edit('00c213b0',W,[('void Method();                         // 0x00C206E0','long GetPlaybackKind();                // 0x00C206E0'),
                   ('    void ForwardIgnoringArgs_00c213b0(long);','    virtual long GetPlaybackKind(struct CSoundEventManager* manager);   // vftable slot 10'),
                   ('void CClass_00c213b0::ForwardIgnoringArgs_00c213b0(long)','long CClass_00c213b0::GetPlaybackKind(CSoundEventManager*)'),
                   ('    Method();','    return GetPlaybackKind();')],
     [('CClass_00c213b0','CSoundEvent')],leaf='?GetPlaybackKind@CSoundEvent@@UAEJPAUCSoundEventManager@@@Z')
# slot 0 (0x00C21D50, the first function after the window): placeholder struct T -> CSoundEvent, virtual; the vptr takes the first 4 pad bytes
edit('00c21d50',W,[('struct Sub { int dummy; };\nstruct T {\n    char pad[0xc];\n    Sub field;\n    Sub* GetAddr();\n};','struct CSoundEvent {\n    char pad[0xc - 4];                     // the vptr is +0x00\n    long Index;                            // +0x0c\n    virtual long* GetIndexSlot();          // vftable slot 0 of 0x012B3674\n};'),
                   ('Sub* T::GetAddr() { return &this->field; }','long* CSoundEvent::GetIndexSlot() { return &this->Index; }')],
     leaf='?GetIndexSlot@CSoundEvent@@UAEPAJXZ')
# --- landed callers outside the window: only their bindings at window addresses ---
edit('00c12680',C,[('long IsActive();','long IsActive() const;')],[('IsPlayingVirtual','IsVirtualPlayback')],descr=False)
edit('00c10cd0',C,[('void Assign(CSoundEventManager* manager, void* slot);','void AssignPhysicalPlayer(CSoundEventManager* manager, struct CPhysicalPlayer* player);'),
                   ('long Place(CSoundEventManager* manager);','long RetryAfterMemory(CSoundEventManager* manager);'),
                   ('pending->Assign(this, slot);','pending->AssignPhysicalPlayer(this, (CPhysicalPlayer*)slot);'),('placed->Place(this)','placed->RetryAfterMemory(this)'),
                   ('CSoundEvent::Assign @ 0x00C21750, CSoundEvent::Place @ 0x00C219F0','CSoundEvent::AssignPhysicalPlayer @ 0x00C21750, CSoundEvent::RetryAfterMemory @ 0x00C219F0')],descr=False)
edit('00c12270',C,[('void OnCreated(CTCHero_00c12270* hero);','void Restart(struct CSoundEventManager* manager);'),('entity->OnCreated(this);','entity->Restart((CSoundEventManager*)this);')],
     [('CEntity_00c12270','CSoundEvent')],leaf='?OnEntityCreatedByScript@CTCHero_00c12270@@QAEXPAX@Z',descr=False,
     note='// 2026-12-14: the callee at 0x00C21700 is bound under its CSoundEvent name (Restart). This row\'s own class and method names are still placeholders (naming pass).')
edit('00c12300',C,[('long IsActive();                            // 0x00C20840','long IsActive() const;                      // 0x00C20840'),('void CountInto(CPanelItemStats* stats);','void CountInto(struct CSoundEventStats* stats);'),('item->CountInto(stats);','item->CountInto((CSoundEventStats*)stats);')],
     [('CPanelItem','CSoundEvent')],leaf='?GetItemStatistics@CPanel@@QAEXPAUCPanelItemStats@@@Z',descr=False,
     note='// 2026-12-14: the callees at 0x00C20840 / 0x00C20F60 are bound under their CSoundEvent names. This row\'s own class name is still a placeholder (naming pass).')
edit('00c11950',C,[('void Update(CEditControlCentre_00c11950* centre);','void ResumeAfterData(struct CSoundEventManager* manager);'),('element->Update(this);','element->ResumeAfterData((CSoundEventManager*)this);')],
     [('CElement_00c11950','CSoundEvent')],leaf='?UpdateAllThemeElements@CEditControlCentre_00c11950@@QAEXPAX@Z',descr=False,
     note='// 2026-12-14: the callee at 0x00C21A20 is bound under its CSoundEvent name (ResumeAfterData). This row\'s own class and method names are still placeholders (naming pass).')
edit('00c239b0',C,[],[('SEntry_00c239b0','CSoundEvent')],leaf='??0CEventSubscription_00c239b0@@QAE@K@Z',descr=False,
     note='// 2026-12-14: the element class is spelled CSoundEvent (constructor 0x00C21BA0, destructor 0x00C207F0). This row\'s own name is left to the naming pass.')
