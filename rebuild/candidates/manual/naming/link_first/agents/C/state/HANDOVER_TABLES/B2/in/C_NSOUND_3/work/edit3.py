"""edit3.py: texts of C_NSOUND_3 on top of st.orig (prepared texts merged with HEAD and C_NSOUND_2). Heads by hand, bodies from d1 to d4. Every replacement is asserted."""
import glob,os,re,sys
L='SCRATCH/lanes/CD2/'; N=L+'n3/'; sys.path.insert(0,N); os.chdir(N)
def path(r):
    f=glob.glob(N+'st/rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))
    if not f:
        h=glob.glob(L+'tree/rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0]; f=[N+'st/'+os.path.relpath(h,L+'tree')]; os.makedirs(os.path.dirname(f[0]),exist_ok=True); open(f[0],'w').write(open(h).read())
    return f[0]
os.makedirs('src0',exist_ok=True)
import shutil
V={}
for d in ('d1','d2','d3','d4','d5'):
    m=__import__(d); V.update(m.B)
def head(r): return ''.join(re.match(r'(?:(?://[^\n]*)?\n)*',open(path(r)).read())[0].rstrip('\n')+'\n')
def bytesline(r): return ''.join(l+'\n' for l in head(r).split('\n') if l.startswith('// Retail bytes:'))
def body(t): return re.sub(r'^(?:(?://[^\n]*)?\n)*','',t,count=1)
W={}
def new(r,lines,keepbytes=True):
    h='\n'.join(l for l in lines.strip('\n').split('\n'))+'\n'
    if keepbytes: h=h.replace('@BYTES\n',bytesline(r))
    assert '@BYTES' not in h,r; W[r]=h+body(V[r])
def keep(r,*R):
    h=head(r)
    for a,b in R: assert h.count(a)==1,(r,h.count(a),a); h=h.replace(a,b)
    W[r]=h+body(V.get(r) or open(path(r)).read())
def whole(r,*R):
    t=V.get(r) or open(path(r)).read()
    for a,b in R: assert t.count(a)==1,(r,t.count(a),a); t=t.replace(a,b)
    W[r]=t
NOPDB='Descriptive names: libpk is in no PDB name set and has no RTTI.'
new('00c08a80','''
// CSoundSystem::StopMusic() -- under the library's lock, tells the music player at +0x60, when there is one, to stop at once.
// Leaf: ?StopMusic@CSoundSystem@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08A80, 93 bytes, EH frame (the lock).
@BYTES
// Name: descriptive (libpk is in no PDB name set and has no RTTI). The object at +0x60 is what GetMusicSystem answers; its function 0x00C15AA0 fades both
//   streams out in no time and lets the idle ones run to their end. The only caller, ~CSoundSystem 0x00C09380, calls this first and then waits for the end in
//   0x00C08AE0. Was FrameUpdate of CCreatureActionHeroJump_00c08a80, a label propagated from the game.
// Shape: esi is popped before the branch, `this` is not needed any more.
''')
new('00c08ae0','''
// CSoundSystem::WaitForMusic() -- asks the music player at +0x60 under the library's lock until it has finished, and sleeps 100 ms after every question
// Leaf: ?WaitForMusic@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08AE0, 133 bytes (`ret`), EH frame (the lock).
// Name: descriptive (libpk is in no PDB name set and has no RTTI). The only caller, ~CSoundSystem 0x00C09380, comes here right after StopMusic 0x00C08A80.
//   Was WaitForSprite; the object at +0x60 is the music player of table 0x012B2A74, no sprite.
// Callees: PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0 over the lock 0x0143BB14, CSoundPlayer::IsFinished 0x00C15B00, Sleep (IAT 0x0143FE1C, held in edi).
// Shape: the lock lives in an inner scope (state 0 while it is alive, -1 before Sleep); the done flag is bl.
''')
new('00c091f0','''
// CSoundSystem::Update() -- one step of the sound library under its lock: drops the owners that nobody uses, then updates the mixer, the events and, when there is one, the atmosphere system
// Leaf: ?Update@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C091F0, 116 bytes, EH frame (the lock).
// Identity (descriptive names, libpk is in no PDB name set and has no RTTI): `this` is the sound system of table 0x012B1E24. The two callers are its own pumps:
//   0x00C092AA in Process 0x00C09270, when the timer does not drive it (+0x74 is 0), and 0x00C09345 in TimerUpdate 0x00C092D0, when GetTickCount has
//   passed +0x78.
// Callees: PurgeUnreferencedOwners 0x00C091A0, CAudioParamBlock::Update 0x00C0AF20 on +0x34, CSoundEventManager::Update 0x00C12880 on +0x38,
//   PKCDeferredBank::Advance 0x00C14DD0 on +0x64.
''')
new('00c14dd0','''
// PKCDeferredBank::Advance() -- one step of the atmosphere system under the library's lock: its atmospheres, its maps and its running instances, then the count of steps at +0x70
// Leaf: ?Advance@PKCDeferredBank@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14DD0, 112 bytes, EH frame (the lock).
@BYTES
// Name: descriptive (libpk is in no PDB name set and has no RTTI); libpk/CSoundAtmos.h declares the class. The only caller is CSoundSystem::Update 0x00C091F0.
//   Was a member of CActionSummonerLightning_00c14dd0, a label propagated from the game.
// The object at +8 is a CResourceRegistry; its function 0x00C2A890 is landed as a member of CNavigatorSwitch, an older name of the same object.
''')
new('00c15aa0','''
// CSoundPlayer::StopAll() -- under the library's lock, stops both streams of the instance manager at +8, when there is one
// Leaf: ?StopAll@CSoundPlayer@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15AA0, 93 bytes, EH frame (the lock).
@BYTES
// Name: descriptive (libpk is in no PDB name set and has no RTTI), that of the function it hands on to, CInstanceManager::StopAll 0x00C2D2D0. The only caller is
//   CSoundSystem::StopMusic 0x00C08A80. Was Update of the stand-in CTarget_00c08a80.
// Shape: esi is popped before the branch, `this` is not needed any more.
''')
new('00c15b00','''
// CSoundPlayer::IsFinished() -- under the library's lock, whether both streams of the instance manager at +8 have finished; true when there is no manager
// Leaf: ?IsFinished@CSoundPlayer@@QAE_NXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15B00, 133 bytes, EH frame (the lock).
@BYTES
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the caller CSoundSystem::WaitForMusic 0x00C08AE0 waits until it answers true. Was a member of
//   CAnimateThing_00c15b00, a label propagated from the game.
// Shape: esi is popped before the branch and ebx pushed only on the path that asks; the answer stays in bl across the lock's destructor.
''')
keep('00c15d50',('Query at 00c2d420 leads','GetCurrentInfo 00c2d420 leads'))
keep('00c15ea0')
keep('00c11cb0',('chunk 431/435\'s CPanel/CPanelItem names came from propagated UI labels (renamed from 00/c1/CPanel_UpdateItems_00c11cb0.cpp).','the older names of the panel came from propagated labels of the interface.'),('CSoundEventPool::operator[] @ 0x00C13620 (bounds-checked; element size 0xB4)','PKCFrallocStatic<CSoundEvent>::Get @ 0x00C13620 (bounds-checked; element size 0xB4)'))
new('00c12270','''
// CSoundEventManager::DetachBuffer(CStreamBuffer* buffer) -- under the library's lock, restarts every event of the pool that plays from this stream buffer
// Leaf: ?DetachBuffer@CSoundEventManager@@QAEXPAUCStreamBuffer@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12270, 134 bytes, EH frame (the lock).
@BYTES
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the caller, the pool's handler 0x00C22080, comes here before it releases and deletes the buffer.
//   Was OnEntityCreatedByScript of CTCHero_00c12270, a label propagated from the game.
// Callees: PKCFrallocStatic<CSoundEvent>::Get 0x00C13620 on the pool at +0x5C, CSoundEvent::Restart 0x00C21700.
// Shape: the count at +0x60 is read again for every event; ebx and ebp are saved on the path of the loop only.
''')
keep('00c12720',("chunk 431/435's CPanel/CPanelItem names came from propagated UI labels; this row drops the address suffix of its\n//   class names (renamed from 00/c1/CSoundEventManager00c12720_TraceEvents_00c12720.cpp).",'the older names of the panel came from propagated labels of the interface.'),('the classes are named by address, names descriptive.','the names are descriptive.'))
keep('00c12880',('+0x7c8 is the flag word the landed SetFlagBit1 0x00C11180 sets.','+0x7c8 is the flag word in which MarkGainChanged 0x00C11180 sets a bit.'),("The +0x7bc part and\n//   the 0x00C12040 / 0x00C21A50 callees keep descriptive placeholder names.","+0x7bc\n//   holds the CAudioResources."))
OLD="Chunk 431 and the landed 0x00C208E0 /\n//   0x00C21620 / 0x00C21330 use placeholder names for the same class (CPanelItem, CStateMachineObject, ...).\n"
for r in ('00c20880','00c20950','00c20b00'):
    h=head(r); assert OLD in h
    keep(r,(' Chunk 431 and the landed 0x00C208E0 /\n//   0x00C21620 / 0x00C21330 use placeholder names for the same class (CPanelItem, CStateMachineObject, ...).',''),*([('CStreamBuffer::Start @ 0x00C26410','CStreamBuffer::AddUsers @ 0x00C26410')] if r=='00c20950' else []))
h=head('00c21780'); i=h.index('// Type identity:'); j=h.index('// Shape:'); 
W['00c21780']=(h[:i]+h[j:]).replace(' (all\n//   CSoundEvent bodies, ecx = the event) bind placeholders (NAME_FIXES.tsv).',' are all\n//   functions of the event.').replace('virtual slots 1 (start streaming) / 3 (is streamed)','virtual slots 1 ReadIntoBuffer / 3 IsStreamed').replace('slot 17 Find, GetPhysicalPlayer 0x00C10C90 (bound `void*` result)','slot 17 FindBySample, GetPhysicalPlayer 0x00C10C90').replace('before it pushes m_priority','before it pushes the priority')+body(V['00c21780'])
assert 'NAME_FIXES' not in W['00c21780'].split('#define')[0], 'name fixes'
keep('00c22080',('the panel\'s pool ran out of memory','the event manager\'s pool ran out of memory'),('detach it from the panel','detach it from the manager'),("stores the panel at +4 and a key at +8; CPanelItemSet::Allocate 0x00C22100","stores the event manager at +4 and a key at +8; CSoundEventSet::AllocateHandle 0x00C22100"),("the panel's buffer queues at +0x2B4","the manager's buffer queues at +0x2B4"),('(`m_size >= key`), CPanel::DetachBuffer','(`m_users >= key`), CSoundEventManager::DetachBuffer'))
W['00c26090']=head('00c26090')+'\n'+body(V['00c26090'])
keep('00c267e0')
new('00c2d8e0','''
// CAudioFormat::HasLoop() -- 1 when the sample has a loop start or a loop end, else 0
// Leaf: ?HasLoop@CAudioFormat@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D8E0, 23 bytes.
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the caller 0x00C271F0 calls it so. Was IsAnyMemberNonZero_00c2d8e0.
''')
new('00c2d900','''
// CAudioFormat::GetLoopStart() const -- the loop start of the sample
// Leaf: ?GetLoopStart@CAudioFormat@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2D900, 4 bytes: mov eax,[ecx+4] ; ret
// Name: descriptive (libpk is in no PDB name set and has no RTTI); the callers 0x00C271F0 and 0x00C351B0 take the loop's length as GetLoopEnd less this. Was GetIntMember_00c2d900.
''')
keep('00c2d910')
keep('00c351b0',('Start(CSample* source, SSamplePlaybackPosition* request, float speed) -- primes a sample playback position: duration, intro/loop/tail','Start(CSample* sample, SSamplePlaybackPosition* position, float pitch) -- primes a sample playback position: byte rate, intro/loop/tail'),('which drops the loop handle --','which drops the loops that remain --'),('the start tick and the scaled play time','the start tick and the rate at this pitch'),('the catalog label "CWeaponDrawState" is propagated and unproven: the record is filled from a sample\n//   description (callees read a wave-format word at +0xe, a block word at +0xc and a rate at +0x10) by the three\n//   callers 0x00C208BF / 0x00C20989 / 0x00C20B2E of the 0x00C2xxxx audio code; member names are descriptive.','the virtual player at +0x78 of a sound event (libpk/CVirtualPlayer.h); the three callers 0x00C208BF / 0x00C20989 / 0x00C20B2E are\n//   functions of CSoundEvent. The names are descriptive (libpk is in no PDB name set and has no RTTI). Was CWeaponDrawState::Initialize.'),('&source->Info in edi','&sample->m_format in edi'),('the dead `source` slot','the dead `sample` slot'),('`Duration * speed`','`BaseRate * pitch`'))
keep('00c312c0',('// The classes are named by address.\n','// Names: descriptive (libpk is in no PDB name set and has no RTTI).\n'))
new('00c35510','''
// PKCThreadProc(void* parameter) -- the procedure of a libpk thread: runs the worker of the thread manager in the parameter, then releases the manager's semaphore; a null manager is reported first
// Leaf: ?PKCThreadProc@@YGKPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35510, 197 bytes, `ret 4`, EH frame (the text of the report).
@BYTES
// Name: descriptive (libpk is in no PDB name set and has no RTTI). The constructor 0x00C355E0 hands this address to CreateThread; the report names .\\PKCThreadManager.cpp, line 6.
//   Was ProcessThreadManager of CThreadHost_00c35510. Twin: 0x00C62E60.
''')
keep('00c355e0',('// The classes are named by address.\n','// The class is named by address here; 0x00C48640 and ~PKCThreadManager 0x00C354A0 show that it is PKCThreadManager.\n'))
V['00c1ac40']=V['00c1ac40'].replace('PKCTRRedblackNode','PKCTRRedblackMapNode')
keep('00c1ac40',('PKCDefaultFileManager(void* owner)','PKCDefaultFileManager(unsigned long unitSize)'))
h=head('00c10dd0'); i=h.index('// CEditControlCentre_00c10dd0'); i0=h.index(' Only the row\'s own name changed'); i1=h.index('// Descriptive: class CSoundEventManager')
W['00c10dd0']='// CSoundEventManager::SetRolloffCurve(float curve) -- under the library\'s lock, sets the roll-off of the library, marks gain and roll-off as changed and lets the atmosphere system, when there is one, update its maps; returns 0\n'+h[:i0]+'\n'+h[i1:i]+'// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10DD0, 119 bytes, EH frame (the lock).\n'+bytesline('00c10dd0')+body(V['00c10dd0'])
keep('00c12300',('CPanelItemArray::operator[] @ 0x00C13620','PKCFrallocStatic<CSoundEvent>::Get @ 0x00C13620'))
whole('00c12140')
whole('00c11330',('The manifest label is propagated; the class is named by address.','The class of the manifest label is propagated; the local views below are named by address.'),('// CInventory_00c11330::ProcessSelection(void*) -- EH-framed','// The body -- EH-framed'),('told through virtual slot 1 with `this` and the inventory','told through virtual slot 1 with `this` and the manager') if 'told through virtual slot 1 with `this` and the inventory' in open(path('00c11330')).read() else ('// The body','// The body') )
whole('00c4b300',('PKCStaticQueue<SReadRequest>(long) 0x00C4BE80 (+0x34), PKCMailbox<SReadRequest>(PKCQueue<SReadRequest>*, long)','PKCStaticQueue<unsigned long>(long) 0x00C4BE80 (+0x34), PKCMailbox(void* queue, long)'),(' apart from the EH handler, so the landed\n//   CScriptEntry_00c4bc20 / PKCReadSignal spellings are this template, NAME_FIXES.tsv)',' apart from the EH handler)'),('and CBufferedReader_00c3aac0\n//   0x00C3AAC0 (base)','and 0x00C3AAC0 (base)'),('// Shape: member-order initialisers; each trace is a nested-block CString then CDebugBreak, both homed in the dead segment slot.','// Shape: member-order initialisers; each trace is a nested-block CString then CDebugBreak, both homed in the dead slot of `params`.'),
 ('PKCBufferedReaderParams {granularity, look-behind, look-ahead}: descriptive names from\n//   the copies (+8, +0x10, +0x0C)','PKCBufferedReaderParams {Granularity, ExtraBuffers, BaseBuffers}: descriptive names from\n//   the copies (+8, +0x10, +0x0C)'),('block size and buffer counts from the segment,','block size and buffer counts from the parameters,'),
 ('PKCBufferedReader(void* source, const PKCBufferedReaderParams& segment) -- set up' if 'PKCBufferedReader(void* source, const PKCBufferedReaderParams& segment) -- set up' in V['00c4b300'] else 'PKCBufferedReader(void* source, const PKCBufferedReaderParams& params) -- set up','PKCBufferedReader(void* source, const PKCBufferedReaderParams& params) -- set up'),
 (' The landed callers spell it ??0PKCBufferedReader@@QAE@PAXABUSStreamSegment@@@Z (COggVorbisStream rows);\n//   reloc_bindings also holds the stale ??0CStreamReader@@... / ??0CReaderBase_00c4b300@@... spellings (NAME_FIXES.tsv).',''))
whole('00c4b270'); whole('00c1a510'); whole('00c1b720',(' No PDB name set holds a PKCTR symbol, so the classes are named by address.',' No PDB name set holds a PKCTR symbol: the names are descriptive.'),("the allocator's virtual Alloc (slot 1, no arguments)","the allocator's virtual Allocate (slot 1, no arguments)"))
whole('00c09380',('// CSoundSystem::~CSoundSystem()','// CSoundSystem::~CSoundSystem()'),('stops its work (@ 0x00C08A80 and WaitForSprite 0x00C08AE0)','stops the music and waits for its end (0x00C08A80, 0x00C08AE0)'),('the +0x60 object is the sprite the landed CSoundSystem::WaitForSprite 0x00C08AE0\n//   polls.','the +0x60 object is the music player.'),('(FrameUpdate 0x00C08A80, DeleteAllBanks','(StopMusic 0x00C08A80, WaitForMusic 0x00C08AE0, DeleteAllBanks'),('; of the member classes only the loader\'s (+0x5C) keeps an address name, CProcessor_00c09110.','. The object at +0x5C is the PKCFileManager.'))
whole('00c094a0',('// Naming (naming wave 21): the setup record is the 0x30-byte CSoundSystemSetup the landed','// The setup record is LHA::CInitialiseOptions of FableWin.pdb and Ego_r.pdb, 0x30 bytes; the class keeps the name CSoundSystemSetup, its members have\n//   the names of the PDBs. The landed'),(' builds and CreateSoundSystem_00c096e0 0x00C096E0\n//   passes on',' builds it and\n//   CreateSoundSystem_00c096e0 0x00C096E0 passes it on'),(' The field names of this TU are kept (name-only pass).',''),('The record, world-entry, container, agent and setting names below are the\n//   earlier landing\'s descriptive names and are unverified.','The world-entry and setting names below are the\n//   earlier landing\'s descriptive names and are unverified.'))
for r,n in (('00c1b200','00c1b200'),('00c1b250','00c1b250')):
    whole(r,(' No PDB name set holds a PKCTR symbol, so the classes are named by address.',' No PDB name set holds a PKCTR symbol: the names are descriptive.'),('struct PKCTRAllocator_%s;'%n,'class CMapNodeAllocator;'),('PKCTRAllocator_%s*    PAllocator; '%n,'CMapNodeAllocator*    PAllocator; '))
whole('00c1b470',('is propagated; the classes are named by address.','is propagated; the names are descriptive.'),('struct PKCTRAllocator_00c1b470;','class CMapNodeAllocator;'),('PKCTRAllocator_00c1b470*    PAllocator; ','CMapNodeAllocator*    PAllocator; '))
for r in ('00c1c030','00c1c0b0'):
    whole(r,('// Leaf: GetDefaultRate%s\n'%('Ratio' if r=='00c1c0b0' else ''),'// Leaf: ?GetDefaultRate%s@CAudioDevice@@QAE%sXZ\n'%(('Ratio','M') if r=='00c1c0b0' else ('','K'))),("fetches the library's default settings block","fetches the capabilities of the sound library (GameCODA's _CCAPS)"),('GetDefaultSettings @ 0x00C33400','CODA_GetCaps @ 0x00C33400'),*([('its rate word (+0x60) to the word at +0x6C','the mixer\'s samples per second (+0x60) to its samples per frame (+0x6C)')] if r=='00c1c0b0' else [('its rate word (+0x60)','the mixer\'s samples per second (+0x60)'),('copies the 0xA0-byte default block','copies the 0xA0-byte block')]))
for r in ('00c1bd80',):
    t=open(path(r)).read().replace('sharpness','curve'); W[r]=t
# AddUsers 0x00C26410 and RemoveUsers 0x00C26480 take the event manager, as libpk/CStreamBuffer.h has it and 0x00C20950 calls it now: the homes and all callers
for r,n in (('00c26410','AddUsers'),('00c26480','RemoveUsers')):
    h=head(r); assert h.count('// Leaf: %s\n'%n)==1; h=h.replace('// Leaf: %s\n'%n,'// Leaf: ?%s@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z\n'%n)
    h=re.sub(r'\bCPanel\b','CSoundEventManager',h).replace('the panel item state handlers','functions of CSoundEvent'); W[r]=re.sub(r'\bpanel\b','manager',h)+body(V[r])
CU=' Chunk 431 and the landed 0x00C208E0 /\n//   0x00C21620 / 0x00C21330 use placeholder names for the same class (CPanelItem, CStateMachineObject, ...).'
for r in ('00c20a20','00c20ce0','00c209c0','00c20b50'):
    h=head(r); assert h.count(CU)==1 or r=='00c20ce0',r; h=h.replace(CU,'')
    for a,b in (('CStreamBuffer::Start','CStreamBuffer::AddUsers'),('CStreamBuffer::Stop ','CStreamBuffer::RemoveUsers '),("ReadLevel slot 2",'GetPosition slot 2'),('(-1, same-TU stand-in as in the landed siblings)','(-1)')): h=h.replace(a,b)
    W[r]=h+body(V[r])
W['00c09380']=re.sub(r'call FrameUpdate','call StopMusic',re.sub(r'call WaitForSprite','call WaitForMusic',W['00c09380']))
whole('00c2d2d0',('CSoundPlayer::UpdateInstances 0x00C15AA0','CSoundPlayer::StopAll 0x00C15AA0'))
# the homes of two functions that 0x00C21780 calls with the types of the shared headers now
x=open(path('00c10c90')).read()
for p,q in [('?GetPhysicalPlayer@CSoundEventManager@@QAEPAXK@Z','?GetPhysicalPlayer@CSoundEventManager@@QAEPAUCPhysicalPlayer@@K@Z'),('struct CSoundEventManager;\nstruct CSoundEvent {','struct CSoundEventManager;\nstruct CPhysicalPlayer;\nstruct CSoundEvent {'),('    void* GetPhysicalPlayer(unsigned long priority);','    CPhysicalPlayer* GetPhysicalPlayer(unsigned long priority);'),('void* CSoundEventManager::GetPhysicalPlayer','CPhysicalPlayer* CSoundEventManager::GetPhysicalPlayer'),('        return slot;','        return static_cast<CPhysicalPlayer*>(slot);'),('    return m_eventSet.GetFreeSlot();','    return static_cast<CPhysicalPlayer*>(m_eventSet.GetFreeSlot());')]:
    assert x.count(p)==1,p; x=x.replace(p,q)
W['00c10c90']=x
W['00c1ea60']='''// CSample::LoadData(CSoundEventManager* manager, CStreamBuffer* buffer) -- copies the sample's data into the pool memory of the stream buffer and answers the result
// Leaf: ?LoadData@CSample@@QAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EA60, 31 bytes, thiscall, `ret 8`.
// Identity: the only caller is CSoundEvent::Play 0x00C21780, on the sample of the event. The names are descriptive (libpk is in no PDB name set and has no RTTI);
//   the class is that of libpk/CCustomDriver.h. Was CSoundSample::LoadData, an older name of the same class.
// Callees: CStreamBuffer::GetPoolData 0x00C26260, the virtual slot 2 of the sample, CopyData.
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
struct CStreamBuffer;
struct CSoundEventManager;
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"

long CSample::LoadData(CSoundEventManager* manager, CStreamBuffer* buffer)
{
    return CopyData(buffer->GetPoolData(manager));
}
'''
# two rows that open a file through CSoundSystem::Loader, a PKCFileManager now
FMH='#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23           // the class of the file manager\n#include "libpk/PKCFileManager.h"\n'
for r,R in {'00c08d40':[('#include "libpk/PKCAutoDelete.h"\n','#include "libpk/PKCAutoDelete.h"\n'+FMH),('class PKCFileManager;\n',''),('OpenBankFile(reinterpret_cast<PKCFileManager*>(Loader), ','OpenBankFile(Loader, '),('static_cast<CStreamBlockReader*>(Loader->Open(fileName))','reinterpret_cast<CStreamBlockReader*>(Loader->Open(fileName))')],
 '00c0e600':[('#include "libpk/CSoundSystemOwner.h"\n','#include "libpk/CSoundSystemOwner.h"\n'+FMH),('static_cast<CStreamBlockReader*>(m_pSystem->Loader->Open(path))','reinterpret_cast<CStreamBlockReader*>(m_pSystem->Loader->Open(path))')]}.items():
    x=open(path(r)).read()
    for p,q in R: assert x.count(p)==1,(r,p); x=x.replace(p,q)
    W[r]=x
# HasBankSegments 0x00C16C10: one name and one answer type at its home and in its caller
x=W.get('00c17640') or open(path('00c17640')).read(); assert x.count('static bool HasBankSegments(')==2; W['00c17640']=x.replace('static bool HasBankSegments(','static long HasBankSegments(')
x=open(path('00c16c10')).read()
for p,q in [('// Leaf: HasBankSegments\n','// Leaf: ?HasBankSegments@@YAJPAVCSegmentFile@@@Z\n'),('static __declspec(noinline) bool HasBankSegments(','static __declspec(noinline) long HasBankSegments('),
 ('''// Caller: the bank loader @ 0x00C16FE2 (after ReadBankInfoCount @ 0x00C16E10).''','''// Caller: the bank loader @ 0x00C16FE2 (after ReadBankInfoCount @ 0x00C16E10). It asks the whole word (0x00C16FE7: 85 C0, test eax,eax), so the answer is a\n//   long; with a bool answer the caller has test al,al.''')]:
    assert x.count(p)==1,p; x=x.replace(p,q)
W['00c16c10']=x
# shared classes in three more rows (tried on the lane's trees, equal with Fable.exe); their bodies stand in keep/ROW.body
for r in ('00c11330','00c1ac40','00c16c10'):
    x=W.get(r) or open(path(r)).read(); b=open(N+f'keep/{r}.body').read(); W[r]=re.match(r'(?:(?://[^\n]*)?\n)*',x)[0]+b
def cut(r,*R):
    x=W.get(r) or open(path(r)).read()
    for a,b in R: assert x.count(a)==1,(r,x.count(a),a); x=x.replace(a,b)
    W[r]=x
x=W['00c11330']; h=x[:x.index('#define FABLE')]; by=[l for l in h.split('\n') if l.startswith('// Retail bytes:')]; assert len(by)==1
W['00c11330']='''// CSoundEventManager::EventStop(unsigned int handle) -- under the library's lock, looks the event up by its number and tells it to stop, then gives the waiting events their turn
// Leaf: ?EventStop@CSoundEventManager@@UAEXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C11330, 116 bytes, thiscall, `ret 4`, EH frame (the lock).
// Name: slot 22 (+88) of the class table 0x012B2748; LHA::CEngine in Ego_r.pdb and FableWin.pdb has `void EventStop(unsigned)` there. The class is libpk's own,
//   its name is descriptive; the basis is in rebuild/oracles/descriptive_names.tsv.
// Callees: PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0 over the lock 0x0143BB14, CSoundEventSet::FindInChildThenSelf 0x00C21E20 on the set at +0x2C (the name
//   that 0x00C11520 uses for it), slot 1 of the event, CSoundEventManager::AssignPendingItems 0x00C10CD0.
// Sibling: EventRelease 0x00C114B0 does the same with slot 4 and without the last call.
'''+x[x.index('#define FABLE'):]
cut('00c1ac40',('// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).\n','// The queue, the mailbox, the semaphore and the critical section come from libpk/PKCMailbox.h.\n'))
cut('00c08a80',(' Was FrameUpdate of CCreatureActionHeroJump_00c08a80, a label propagated from the game.',''))
cut('00c08ae0',('//   Was WaitForSprite; the object at +0x60 is the music player of table 0x012B2A74, no sprite.','//   The object at +0x60 is the music player of table 0x012B2A74.'))
cut('00c12270',('//   Was OnEntityCreatedByScript of CTCHero_00c12270, a label propagated from the game.\n',''))
cut('00c14dd0',('//   Was a member of CActionSummonerLightning_00c14dd0, a label propagated from the game.\n',''))
cut('00c15aa0',(' Was Update of the stand-in CTarget_00c08a80.',''))
cut('00c15b00',(' Was a member of\n//   CAnimateThing_00c15b00, a label propagated from the game.',''))
cut('00c1ea60',(' Was CSoundSample::LoadData, an older name of the same class.',''))
cut('00c2d7b0',(' The label CTCInventory_CheckSlotTypeNegative was propagated.',''))
cut('00c2d8e0',(' Was IsAnyMemberNonZero_00c2d8e0.','')); cut('00c2d900',(' Was GetIntMember_00c2d900.','')); cut('00c351b0',(' Was CWeaponDrawState::Initialize.',''))
cut('00c35510',('//   Was ProcessThreadManager of CThreadHost_00c35510. Twin:','//   Twin:'))
exec(open(N+'cure.py').read())
_r=(sub if 'sub' in globals() else None); exec(open(N+'w/src.py').read(),{'__name__':'src','OUT':W})   # last pass: the rows on the shared descriptions
for r in ('00c355e0','00c35510'): W.pop(r,None); os.remove(path(r))   # both are in C_NSOUND_2 now
for r,t in W.items():
    t=t if t.endswith('\n') else t+'\n'; assert len(re.findall(r'^// Leaf:',t,re.M))==1,(r,'Leaf'); open(path(r),'w').write(t)
# every other row: the marks of the older stand-ins
for f in glob.glob(N+'st/rebuild/src/compiled/*/*/*.cpp'):
    t=open(f).read()
    if len(re.findall(r'^// Leaf:',t,re.M))!=1: print('LEAF',f)
print('edit3',len(W),'rows')
