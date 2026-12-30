"""n2.py: head comments of the hand texts against their final code (after n1.py)"""
from n1 import *
def C(a,com,mid=()):
    """the comment block at the head (all lines up to the first line of code or blank) becomes com; Leaf and Flags lines stay"""
    p=ST+src(a); L=text(p).replace('\r','').split('\n'); i=0
    while i<len(L) and L[i].startswith('//'): i+=1
    keep=[l for l in L[:i] if l.startswith(('// Leaf:','// Flags:'))]; c=['// '+l if l else '//' for l in com.strip().split('\n')]
    t='\n'.join(c[:1]+keep+c[1:]+L[i:])
    for o,n in mid: assert o in t,(a,o); t=t.replace(o,n)
    open(p,'w',encoding='latin1',newline='').write(re.sub(r'\n{3,}','\n\n',t).rstrip('\n')+'\n')
def cl(a,*subs):
    p=ST+src(a); t=text(p).replace('\r','')
    for o,n in subs: assert o in t,(a,o); t=t.replace(o,n)
    open(p,'w',encoding='latin1',newline='').write(t)
R_='Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, '
cl('009d52d0',('// The input-stream object has no generated header;','// Offsets of CBankFileAsyncData (engine/CBankFileAsyncData.h):'))
C('00bf67f0','''CLandscapeBackgroundTreeNode::InvalidateEdge(long x, long y, long length, LANDSCAPE_EDGE_STRIP_SIDE side) -- an edge that touches this node goes on to the sub node and marks the tesselation as out of date
Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF67F0, 309 bytes.
Callee: virtual slot 6 of the sub node, CLandscapeBackgroundSubNodeBase::InvalidateEdge. Name: Ego_r.pdb.''')
cl('00bdc150',('// Call-surface view of CLandscapeBackgroundTreeNode (its engine header carries the layout only).\n',''))
C('00c1efc0','''CFactory::Create(unsigned long type, CItem* source) -- an item of the asked type with the key, the hash or the name of source, and the entries of source's table
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1EFC0, length 853 bytes, __fastcall (type in ecx, source in edx), /EHsc.
Type codes 0x10101 .. 0x20203: byte 0 the kind (1 key, 2 hash, 3 name), byte 1 and byte 2 the table (single, row, list, table).
Callees: operator new 0x00BFEA1A, the constructors of the twelve item classes (libpk/CItem.h has their addresses), CItemTable::CopyFrom 0x00C34870.
An unknown code leaves a null item, which is then used, as in retail. The class name CFactory is descriptive (libpk has no PDB).''')
C('00c30840','''CLoadLog::AddError() -- a new message marked as an error, added to the log's list; the log is no longer valid. The caller streams the text into the string.
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C30840, length 92 bytes.
The error twin of CLoadLog::AddMessage 0x00C307E0. Callees: operator new 0x00BFEA1A, virtual slot 9 (Add) of the list at +0x00.
Globals: _afxPchNil 0x0139C900, g_nextMessageSerial 0x0143BB44 (both inside the expanded constructor of the message).''')
C('00c3d090','''CCodaContext::SetError(int error) -- keep the first error in CODA_Error and pass it to the error callback
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D090, length 35 bytes (the setter at 0x00C3D0C0 is another function).
Name: SDK 2.10 of CODA (CCodaContext, CODA_Error). Callers pass ecx = 0x0143BB58, the global context CODA.
Shape: the global is read once, the argument is stored into it and pushed again through edx; both early exits share `ret 4`
  (the sibling call rewrites the argument slot and jumps).''')
C('00c3e760','''CSalPlatform::ReadyToProcess() -- true when the output stream (and the reverb output stream, when there is one) can take a frame: then the mixer's buffers and the reverb input are cleared. Without an output stream every second call answers true. The hardware layer is told that the frame starts.
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E760, 156 bytes (+ int3 padding), bool result.
Name: SDK 2.10 (CODAApi.lib). Caller: CCodaContext::Process 0x00C3D470, which goes on with ProcessXtc 0x00C3E800 and ProcessOutput 0x00C3E890.
Callees, all virtual: CSalOutput::FrameIsReady (slot 6), CSalMixer::MixFrameClear (slot 2), CSalHw::ProcessStart (slot 10).
Shape: `active = active && ..FrameIsReady()` and then `if (active)` give the arms `mov [g],1 ; jmp` and `xor al,al ; mov [g],al ; ret`.
  The flag is a file static (its address is never taken), so the +0x184 load stands above its store. The reverb's Clear is an inline
  member: on its own `this` the load of +0x21c rises above the byte store at +8.''')
C('00c3e890','''CSalPlatform::ProcessOutput() -- finish a frame: tell the hardware layer, show the mixer's 32-bit buffers to the pre-limiter callback, write the channels into the output stream's 16-bit block in speaker order, show that block to the output callback, then the reverb frame into its own stream
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E890, 438 bytes of code and a jump table of 6 entries (0x00C3EA48).
Name: SDK 2.10 (CODAApi.lib). Caller: CCodaContext::Process 0x00C3D470 (at 0x00C3D5D9), after ReadyToProcess and ProcessXtc.
Callees, all virtual: CSalHw::ProcessEnd (slot 11), CSalOutput::FrameLock and FrameUnlock (slots 7 and 8), CSalMixer::GetFrame(dest, channel)
  (slot 10), CSalBaseReverb::GetFrame (slot 7); the two callbacks at +0x1a8 (before the limiter, 0) and +0x1a4 (after it, 1).
Descriptor: format 32 for the mixer's buffers and 1 for the block, 44100 Hz, channels << 8 as the size.
Speaker order: the mixer keeps front L/R in channels 0/1, rear L/R in 2/3, centre / LFE in 4/5; a 5.1 block wants FL FR C
  LFE RL RR, so its six places take the channels 0, 1, 4, 5, 2, 3 (3 and 5 channels write nothing).''')
C('00c438f0','''CCodaSource::SetPlayCursor(unsigned int cbPlayCursor) -- keep the cursor and pass it to the voice, when there is one
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C438F0. Name: SDK 2.10 of CODA.
Callee: CSalVoice::SetPlayCursor, virtual slot 14, as a tail jump.''')
C('00c59890','''CSalBaseVoice::CalcPitchLFO(const _CPITCHLFO*) -- the pitch LFO of one frame: state 0 waits out the start delay and then enters the rising half (counter = half a period); in the rising (0x80) and the falling (0x100) half the halves change when the counter runs out and the LFO pitch is multiplied by the factor of the half; the state goes back into the status bits 7 and 8
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59890, length 161 bytes; `ret 4`.
Name: SDK 2.10 of CODA. Caller: 0x00C5AEAD in the software voice's frame. No callees. Constant 0.0f @ 0x0122DEDC.
Shape: a switch on `m_ffStatus & 0x180` (0 / 0x80 / 0x100; the default 0x180 writes the state straight back in its own tail copy);
  case 0 falls into the other two. `state = ..` stands BEFORE the counter store in both arms (`mov esi,80h` / `xor esi,180h` ahead of
  the store); the other order puts the state into edx. `m_nPitchLFOFrames-- > 0` is `lea edx,[eax-1] ; mov [ecx+48h],edx ; jg`,
  `!= 0.0f` is `fucompp ; test ah,44h ; jnp`.''')
C('00c5ab50','''CSalSwBaseVoice::CalcMultiFuncLFO(const _CMULTIFUNCLFO*) -- the multi function LFO of one frame: state 0 waits out the start delay and then enters the rising half (counter = half a period); in the rising (0x8000) and the falling (0x10000) half the halves change when the counter runs out, then pitch, gain and filter cutoff are each multiplied by the factor of the half when their modulation is not zero; the state goes back into the status bits 15 and 16
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5AB50, length 294 bytes (+ int3 padding); `ret 4`.
Name: SDK 2.10 of CODA. Caller: 0x00C5AED5 in the software voice's frame, after UpdateMultiFuncLFO 0x00C5A9D0, which computes the factors.
  No callees. Constant 0.0f @ 0x0122DEDC.
Shape, as in CSalBaseVoice::CalcPitchLFO 0x00C59890: a switch on `m_ffStatus & 0x18000`; the default writes the state straight back in its
  own tail copy, case 0 falls into the other two, `state = ..` stands before the counter store in both arms.''')
C('00cb7d60','''CScriptBase::IsEntityScriptBound(const CCharString& name) const -- true when an entity script is bound under this name
Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB7D60, length 61 bytes.
Callees: LowerBound of the map EntityScriptBindings 0x00CBA1F0, CCharString::FastCompare 0x009E6530 (the map's order), both inside the expanded Find.
Shape: Find reads end() once, right after the LowerBound call (`mov esi,[esi+4]`); the caller then compares with a fresh end()
  (`mov ecx,[ebx+1Ch]`) and answers with `xor eax,eax ; setne al`.''')
cl('00cbbe50',('// std::__insertion_sort(SKeyedNameRecord* first, SKeyedNameRecord* last, CKeyPairCompareLess comp) -- STLport insertion sort over 24-byte {unsigned __int64 key, long, long, CCharString} records:','// std::__insertion_sort over the 24-byte pairs of a unique id and its CPersistInfo --'))
p=ST+src('00cbbe50'); t=text(p).replace('\r',''); i=t.index('// Element: the callee orders'); j=t.index('\n',t.index('// induction register'))+1
t=t[:i]+'''// Element: unsigned __int64 first, then CPersistInfo (engine/CRuntimeScriptedEntityPersist.h: the id and the script text); 0x18 bytes.
// Label: catalogued as `_Insertion_sort1<NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst>` (propagated).
// Shape: the by-value `*i` is built in the argument area (`sub esp,18h ; mov eax,esp`): four dword moves, then the string's copy
// constructor on `[eax+10h]`.
'''+t[j:]; open(p,'w',encoding='latin1',newline='').write(t)
cl('00cbc2b0',('// SGI __final_insertion_sort<SElement24*, Compare>(24-byte elements)','// std::__final_insertion_sort over the 24-byte pairs of a unique id and its CPersistInfo'))
C('00c26280','''CStreamBuffer::Covers(long users) -- true when the buffer has at least that many users
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C26280.
Name: descriptive (libpk has no PDB), the one that the caller 0x00C22080 binds.''')
C('00c62150','''CAmbientChannel::GetHandleTable(CAmbientSource* source) -- the sound system's event table, reached through the source's owner
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62150, length 20 bytes (`ret 4`, ecx unused).
Name: descriptive (libpk has no PDB), as its twin CAmbientTrigger::GetHandleTable 0x00C62440. Callers: 0x00C62190, 0x00C6229C, 0x00C622E7, 0x00C622FC.
Each step is one load: source -> +0 -> +4 -> +0 -> +4 -> +0x38.''')
C('00c44ab0','''CAmbientEmitter::GetAdjustedVolume() -- the emitter's volume after the gain send faders that its definition asks for
Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44AB0, 134 bytes (`ret`).
Callees: CSoundPlayParameterOverride 0x00C203A0 and CSoundPosition 0x00C20390 (the shared inline constructor of CPKVoiceParams),
  CAmbientDef::ApplyTo 0x00C383D0, CAmbientEmitter::GetVolume 0x00C44A90, CSoundPlayParameterOverride::GetGainSendFaders 0x00C27BC0,
  CAudioParamBlock::GetGain 0x00C0B420, whose result is the result here.
Names: descriptive (libpk has no PDB); libpk/CAmbientEvent.h declares the function and 0x00C44DC0 multiplies its result.''',
 [('// 0x00C44A90 ?GetVolume@CAmbientEmitter@@QBEMXZ (chunk 687, descriptive; naming wave 20: `this` is the libpk ambient emitter, the member name Initialize stays descriptive)','// 0x00C44A90')])
C('00d9e9e0','''NScript::CQ_MinionCampScript::CBriarRose::Init() -- Briar Rose at the start of the camp: more health, information over her, not pushable, not targetable; the count of hits comes from the script definitions
Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9E9E0, length 157 bytes (vtable 0x012D6D0C, slot 2). Name: Ego_r.pdb.
Callees: the game interface's slots 265 ModifyThingHealth, 360 SetThingHasInformation, 844 SetIsPushableByHero (the CScriptThing by value) and
  469 EntitySetTargetable; slot 89 SetTimer of pDSTGame 0x0143E8F8. MCNumHitsBetweenForcePushes stands at +0xd38 of the definition 0x0143E90C.
Shape: the by-value CScriptThing is built in the argument area by the copy constructor that is expanded here; so are the destructor and
  the assignment, which are defined below the headers.''')
C('00d9ecf0','''NScript::CQ_MinionCampScript::CMC_MinionGuard::SetTarget(const CScriptThing& target) -- the guard's best enemy target becomes the thing, which is kept as Target
Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9ECF0, length 86 bytes. Name: Ego_r.pdb.
Callee: the game interface's slot 451 GiveThingBestEnemyTarget; the assignment of the CScriptThing is expanded (operator delete 0x00BFE9BC for the count block).''')
C('00df2090','''NScript::CQ_SummoningTheShipScript::CSTS_BriarRose::FollowHero(bool follow) -- Briar Rose drops her target and follows the hero, or stops following
Retail: Fable.exe (TLC, VC7.1) function @ 0x00DF2090, length 96 bytes. Name: Ego_r.pdb.
Callees: the game interface's slots 452 ClearThingBestEnemyTarget, 70 GetHero, 229 EntityFollowThing (distance 1.0) and 230 EntityStopFollowing.
Shape: the vtable of the outer call is read into ebx before the inner GetHero call.''')
C('00f079d0','''NScript::CQ_AmbushTradersScript::CAT_BanditAlly::SwitchBanditAllegience() -- the bandit turns on the hero: no information, no alliance, enemies in both directions, no health bar, no following
Retail: Fable.exe (TLC, VC7.1) function @ 0x00F079D0, length 162 bytes (+ int3 padding). Name: Ego_r.pdb.
Callees: the game interface's slots 361 ClearThingHasInformation, 70 GetHero (four times), 600 EntityUnsetThingAsAllyOfThing (twice), 597
  EntitySetThingAsEnemyOfThing (twice), 338 RemoveQuestInfoElement, 230 EntityStopFollowing, 235 EntitySetAsAllowedToFollowHero.
Shape: the address of Me is formed once (edi); the vtable of each outer call is read into ebx before the inner GetHero call.''')
p=ST+src('00e76040'); t=text(p).replace('\r',''); i=t.index('// Layout: the game script interface pointer'); j=t.index('// Shape: every argument'); t=t[:i]+t[j:]; k=t.find('// CGameScriptInterface is the retail'); 
if k>=0: e=t.index('\n',t.index('918 slots')) +1; t=t[:k]+t[e:]
open(p,'w',encoding='latin1',newline='').write(t)
for a in ('00c30840','00c3d090','00c334f0','00c62320','00c77780','00ca8090'):              # the notes on names that are gone
    p=ST+src(a); t=re.sub(r'(?m)^// Naming \(R1, 2026-12-24\)[^\n]*\n','',text(p).replace('\r','')); open(p,'w',encoding='latin1',newline='').write(t)
