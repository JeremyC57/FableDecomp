# respell_providers.py <dir of the stripped provider rows> : local-model respells so the five stripped rows bind the names the unit and Codex's
# respell units use (one address, one name). Every replacement is asserted to occur; no statement changes.
import sys,re,glob
D=sys.argv[1]
def edit(addr,reps,words=()):
    p=glob.glob(f'{D}/*_{addr}.cpp')[0]; s=open(p,encoding='utf-8',newline='').read()
    for a,b in reps:
        assert s.count(a)>=1,(addr,a); s=s.replace(a,b)
    for a,b in words:
        assert re.search(r'\b'+a+r'\b',s),(addr,a); s=re.sub(r'\b'+a+r'\b',b,s)
    open(p,'w',encoding='utf-8',newline='').write(s)
edit('00c21560',[('void* LeaveState2(','void  LeaveState2('),('void* LeaveState3(','struct CStreamBuffer* LeaveState3('),('void* LeaveState4(','void  LeaveState4('),
                 ('void* LeaveState5(','void  LeaveState5('),('void* LeaveState6(','struct CStreamBuffer* LeaveState6(')],
     [('LeaveState2','StopWaitingForData'),('LeaveState3','StopWaitingForPhysicalPlayer'),('LeaveState4','StopWaitingForMemory'),('LeaveState5','StopVirtual'),('LeaveState6','StopPhysical')])
for a in ('00c20b50','00c20ce0'):
    edit(a,[('void Start(CSoundEventManager* manager, long priority);','void AddUsers(CSoundEventManager* manager, long priority);'),
            ('void Stop(CSoundEventManager* manager, long priority);','void RemoveUsers(CSoundEventManager* manager, long priority);'),
            ('->Stop(manager','->RemoveUsers(manager')]+([('m_pChannel->Start(manager','m_pChannel->AddUsers(manager')] if a=='00c20ce0' else []),
         [('CSoundChannel','CStreamBuffer')])
edit('00c21040',[],[('GetLevel','GetPlaybackPosition'),('SEventLevel','SSamplePlaybackPosition')])
edit('00c20b00',[('long GetSample();','struct CSample* GetSample();'),('long sample = m_sample.GetSample();','CSample* sample = m_sample.GetSample();'),
                 ('void Start(long sample, SEventLevel* level, float pitch);','void Start(struct CSample* sample, SEventLevel* level, float pitch);'),
                 ('float GetPitch(CSoundEventManager* manager);','float GetPitch(const CSoundEventManager* manager) const;')],
     [('SEventLevel','SSamplePlaybackPosition'),('CSoundParams','CQuadHolder')])
