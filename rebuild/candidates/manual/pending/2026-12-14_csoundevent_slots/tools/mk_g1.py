# mk_g1.py : stage the four slot rows into the worktree (owner edit already applied): tests of the 26 unit rows, 4 thin sources, 4 tests
import glob, re, os
T='rebuild/tests/00/c2/'; SRC='rebuild/src/compiled/00/c2/'
OWN=SRC+'CSoundEvent_UpdateTrackedParameters_00c213c0.cpp'
def edit(s):
    def rep(old,new,cnt=1):
        nonlocal s
        assert s.count(old)==cnt,(old,s.count(old)); s=s.replace(old,new)
    rep('// Controllers for calls outside the 26 production members.','// Controllers for calls outside the 30 production members.')
    rep('inline void CSoundEvent::ResetLevel(CSoundEventManager*) { action(1); }\n','')
    rep('inline void CSoundEvent::SetUserGain(CSoundEventManager*, float) { action(1); }\n','')
    rep('inline void CSoundEvent::SetPlaybackParameter(CSoundEventManager*, float) { action(1); }\n','')
    rep('inline bool CSoundEvent::QueryAudible(CSoundEventManager*) { action(1); return false; }\n',
        '// IsAudible 0x00C20C10 is a window row outside the unit: slot 11 (QueryAudible 0x00C20FE0) forwards to it.\n'
        'static bool audible;\nstatic CSoundEventManager* audibleManager;\n'
        'inline bool CSoundEvent::IsAudible(CSoundEventManager* manager) { check(this==current); audibleManager=manager; action(2); return audible; }\n')
    rep('''    // Make the six controlled slots visible to the production vftable.
    actions=0;
    e->CSoundEvent::ResetLevel(m);
    e->CSoundEvent::SetPlaybackParameter(m,1);
    e->CSoundEvent::SetUserGain(m,1);
    e->CSoundEvent::GetGain(m,0);
    e->CSoundEvent::GetPlaybackKind(m);
    e->CSoundEvent::QueryAudible(m);
    check(actions==0x111111);
''','''    // Make the two controlled slots (9 and 10) visible to the production vftable.
    actions=0;
    e->CSoundEvent::GetGain(m,0);
    e->CSoundEvent::GetPlaybackKind(m);
    check(actions==0x11);
''')
    rep('    check(actions==0x1111111);\n','    check(actions==0x111);\n')
    rep('    requireMember(&CQuadHolder::GetGain);\n','    requireMember(&CQuadHolder::GetGain);\n    requireMember(&CSoundEvent::IsAudible);\n')
    rep('''    actions=0; e->RestartPlayback(m);
    check(actions==14 && e->Playback.Fraction==1 && e->Playback.LoopsRemaining==0);
''','''    actions=0; e->RestartPlayback(m);
    check(actions==14 && e->Playback.Fraction==1 && e->Playback.LoopsRemaining==0);
    // The four production forwarders of vftable slots 1, 11, 2 and 3 (0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000), called directly.
    e->Playback=pos;
    actions=0; e->CSoundEvent::ResetLevel(m);
    check(actions==14 && e->Playback.Fraction==1 && e->Playback.LoopsRemaining==0);
    audible=false; audibleManager=0; actions=0;
    check(!e->CSoundEvent::QueryAudible(m) && actions==2 && audibleManager==m);
    audible=true; audibleManager=0;
    check(e->CSoundEvent::QueryAudible(m) && actions==0x22 && audibleManager==m);
    {
        const float keptGain=e->PositionHolder.m_userGain, keptPitch=e->PositionHolder.m_userPitch;
        setters=setterOrder=0;
        e->CSoundEvent::SetUserGain(m,7.5f);
        check(setters==1 && setterOrder==1 && e->PositionHolder.m_userGain==7.5f && e->PositionHolder.m_userPitch==keptPitch);
        e->CSoundEvent::SetPlaybackParameter(m,-2.25f);
        check(setters==2 && setterOrder==7 && e->PositionHolder.m_userPitch==-2.25f && e->PositionHolder.m_userGain==7.5f);
        e->PositionHolder.m_userGain=keptGain; e->PositionHolder.m_userPitch=keptPitch;
    }
''')
    return s
members=sorted(f for f in glob.glob(SRC+'*.cpp') if 'CSoundEvent_UpdateTrackedParameters_00c213c0.cpp"' in open(f).read())+[OWN]
assert len(members)==26
ref=None
for f in members:
    t=T+os.path.basename(f)[:-4]+'_test.cpp'; s=edit(open(t).read()); open(t,'w').write(s)
    if f==OWN: ref=s
NEW=[('00c20fd0','ResetLevel','?ResetLevel@CSoundEvent@@UAEXPAUCSoundEventManager@@@Z','5 bytes: vftable 0x012B3674 slot 1, `jmp` to RestartPlayback 0x00C20DF0 (a member of this unit).'),
     ('00c20fe0','QueryAudible','?QueryAudible@CSoundEvent@@UAE_NPAUCSoundEventManager@@@Z','5 bytes: vftable 0x012B3674 slot 11, `jmp` to IsAudible 0x00C20C10 (a window row outside the unit).'),
     ('00c20ff0','SetUserGain','?SetUserGain@CSoundEvent@@UAEXPAUCSoundEventManager@@M@Z','13 bytes: vftable 0x012B3674 slot 2, pushes its float and calls SetUserGain(float) 0x00C20C80; the manager is ignored.'),
     ('00c21000','SetPlaybackParameter','?SetPlaybackParameter@CSoundEvent@@UAEXPAUCSoundEventManager@@M@Z','13 bytes: vftable 0x012B3674 slot 3, pushes its float and calls SetUserPitch(float) 0x00C20C50; the manager is ignored.')]
for a,n,leaf,what in NEW:
    open(SRC+f'CSoundEvent_{n}_{a}.cpp','w').write(f'''// Leaf: {leaf}
// Flags: /O2 /Oy /W3
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe 0x{a.upper()[2:].rjust(8,'0')}, {what}
// Option S member of 00c213c0. Build and link only one production object.
#include "../src/compiled/00/c2/CSoundEvent_UpdateTrackedParameters_00c213c0.cpp"
''')
    assert ref.count('00c213c0_TEST PASS')==1
    open(T+f'CSoundEvent_{n}_{a}_test.cpp','w').write(ref.replace('00c213c0_TEST PASS',f'{a}_TEST PASS'))
s=open(OWN).read()
old='// Option S owner: 26 CSoundEvent methods of one libpk translation unit'
assert s.count(old)==1; s=s.replace(old,'// Option S owner: 30 CSoundEvent methods of one libpk translation unit'); open(OWN,'w').write(s)
print('ok')
