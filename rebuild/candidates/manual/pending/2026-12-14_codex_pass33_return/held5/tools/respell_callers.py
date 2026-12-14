# respell_callers.py <repo> <stage dir> : three landed callers bind old spellings at addresses the unit names; local-model respells, asserted, no
# statement changes (0x00C12680 would otherwise leave ?IsPlayingVirtual@CSoundEvent@@QAEJXZ bound at two addresses, 0x00C207A0 and 0x00C20F40).
import sys,re,os
repo,st=sys.argv[1:3]; D='// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.'
def edit(rel,reps,words=(),note=None):
    s=open(repo+'/rebuild/src/compiled/'+rel,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'
    for a,b in reps:
        assert s.count(a)>=1,(rel,a); s=s.replace(a,b)
    for a,b in words:
        assert re.search(r'\b'+a+r'\b',s),(rel,a); s=re.sub(r'\b'+a+r'\b',b,s)
    L=s.split(nl)
    if note: L.insert(1,note)
    elif not any(l.startswith('// Descriptive') for l in L):
        i=([k for k,l in enumerate(L) if l.startswith('// Leaf:')] or [0])[0]; L.insert(i+1,D)
    p=st+'/rebuild/src/compiled/'+rel; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='utf-8',newline='').write(nl.join(L))
edit('00/c1/CSoundEventManager_CountPlayingEvents_00c12680.cpp',[('long IsActive();','long IsActive() const;')],[('IsPlayingVirtual','IsVirtualPlayback')])
edit('00/c1/CSoundEventManager_AssignPendingItems_00c10cd0.cpp',
     [('void Assign(CSoundEventManager* manager, void* slot);','void AssignPhysicalPlayer(CSoundEventManager* manager, struct CPhysicalPlayer* player);'),
      ('long Place(CSoundEventManager* manager);','long RetryAfterMemory(CSoundEventManager* manager);'),
      ('pending->Assign(this, slot);','pending->AssignPhysicalPlayer(this, (CPhysicalPlayer*)slot);'),('placed->Place(this)','placed->RetryAfterMemory(this)'),
      ('CSoundEvent::Assign @ 0x00C21750, CSoundEvent::Place @ 0x00C219F0','CSoundEvent::AssignPhysicalPlayer @ 0x00C21750, CSoundEvent::RetryAfterMemory @ 0x00C219F0')])
edit('00/c2/CSoundEvent_IsAudible_00c20c10.cpp',[],[('GetLevel','GetPlaybackPosition'),('SEventLevel','SSamplePlaybackPosition')])
# two callers with placeholder classes: only their bindings at the unit's addresses are respelled; their own names are left to the naming pass
edit('00/c1/unattributed_OnEntityCreatedByScript00c12270_00c12270.cpp',
     [('void OnCreated(CTCHero_00c12270* hero);','void Restart(struct CSoundEventManager* manager);'),('entity->OnCreated(this);','entity->Restart((CSoundEventManager*)this);')],
     [('CEntity_00c12270','CSoundEvent')],
     note='// 2026-12-14: the callee at 0x00C21700 is bound under its CSoundEvent name (Restart). This row\'s own class and method names are still placeholders (naming pass; Codex proposes CSoundEventManager::RestartEventsUsing).')
edit('00/c1/CPanel_GetItemStatistics_00c12300.cpp',
     [('long IsActive();                            // 0x00C20840','long IsActive() const;                      // 0x00C20840'),
      ('void CountInto(CPanelItemStats* stats);','void CountInto(struct CSoundEventStats* stats);'),('item->CountInto(stats);','item->CountInto((CSoundEventStats*)stats);')],
     [('CPanelItem','CSoundEvent')],
     note='// 2026-12-14: the callees at 0x00C20840 / 0x00C20F60 are bound under their CSoundEvent names. This row\'s own class name is still a placeholder (naming pass; Codex proposes CSoundEventManager::GetEventStatistics).')
