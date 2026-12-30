"""joined.py: texts of rows that join the kit and named a class or function that the kit takes away: jsrc/ROW.cpp (first comment line of unwind rows: the parent's present name), jtests/ROW.cpp (unwind rows of the
parents with such a test: the parent's new test on the row's own object). Everything else of the joined rows stays HEAD's."""
import re,glob,os,shutil,sys
L='SCRATCH/lanes/CD2/'; N=L+'n3/'; T=L+'tree/rebuild/'
sys.path[:0]=[L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']; os.chdir(L+'tree'); import census_pairs as CP; ent=CP.catalog('.')
own=open(N+'rows.txt').read().split(); J=[r for r in open(N+'joined.txt').read().split() if r not in own]; nm=dict(l.rstrip('\n').split('\t')[:2] for l in open(N+'names.tsv'))
for d in('jsrc','jtests'): shutil.rmtree(N+d,ignore_errors=True); os.makedirs(N+d)
def say(n):
    if n=='?GetChecked@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ': return 'PKCAutoDelete<CBankData>::GetChecked'
    m=re.match(r'\?\?([01])(\w+)@@',n)
    if m: return m[2]+'::'+('~' if m[1]=='1' else '')+m[2]
    m=re.match(r'\?(\w+)@(?:(\w+)@)?@',n); return (m[2]+'::' if m[2] else '')+m[1]
ns=nt=0; OLDT=set(re.findall(r'^(\w{8}) test',open(N+'out/old01.txt').read(),re.M))|{'012116c5','012133c0'}
for r in J:
    s=open(T+'src/compiled/'+ent[r]['Source'],errors='replace').read(); m=re.search(r' of (\S+)( \(parent @ 0x([0-9A-F]{8})\))',s)
    if not m or r<'01200000': continue
    p=m[3].lower(); par=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',s)[1]
    if p in own:
        w=say(nm[p])
        if w!=m[1]:
            x=s[:m.start()]+' of '+w+s[m.end(1):]; x=x if x.endswith('\n') else x+'\n'
            if m[1].split('::')[-1]!=w.split('::')[-1] or m[1].split('::')[0]!=w.split('::')[0] and (m[1].startswith('_unatt') or 'CAutoDeletePointer' in m[1]): open(N+f'jsrc/{r}.cpp','w').write(x); ns+=1; print(r,m[1],'->',w)
    if r in OLDT:
        assert p in own and os.path.exists(N+f'tests/{p}.cpp'),(r,p); t=open(N+f'tests/{p}.cpp').read(); pat=ent[r]['PassPattern']; assert pat in(f'{r}_TEST PASS',f'{p}_TEST PASS'),(r,pat)
        t=t.replace(f'// Behaviour test of 0x{p.upper()}, run on the object of the row',f'// Behaviour test of 0x{p.upper()}, the parent of the unwind row 0x{r.upper()}, run on the object of the row'); assert t.count(f'#define ROW "{p}"')==1
        if pat.startswith(r): t=t.replace(f'#define ROW "{p}"',f'#define ROW "{r}"').replace(f'{p}_TEST',f'{r}_TEST')
        open(N+f'jtests/{r}.cpp','w').write(t); nt+=1
def test(r,*R):
    t=open(T+'tests/'+ent[r]['TestSource'],newline='').read()
    for a,b in R: assert a in t,(r,a); t=t.replace(a,b)
    open(N+f'jtests/{r}.cpp','w',newline='').write(t)
LOCK=('g_lock_0143bb14','g_soundSystemLock')   # HEAD's test has the older name of the lock and does not link with HEAD's object either
FILL='static char g_dirt; static void Fill() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; }   // the stack below the call is filled with 0x5A: a start value that the function does not store is noticed\n'
test('00c09110',('#include <stdlib.h>\n','#include <stdlib.h>\n#include <string.h>\n'+FILL),('api->ExtractMetaData(','(Fill(), api)->ExtractMetaData('),('reinterpret_cast<CProcessor_00c09110*>','reinterpret_cast<PKCFileManager*>'),LOCK)
for r in('00c088d0','00c2cad0'): test(r,LOCK); nt+=1
for r,c in(('00c08b80','api->EnableAtmosSystem('),('00c08c50','api->EnableMusicSystem('),('00c09270','api->Process()')): test(r,LOCK,('#include <stdlib.h>\n','#include <stdlib.h>\n#include <string.h>\n'+FILL),(c,'(Fill(), api)'+c[3:])); nt+=1
test('00c0af20',('CSprite','CSoundPlayer'),('m_pSprite','m_pPlayer'),('g_spriteUpdates','g_playerUpdates'),('CDisplay display; CSoundPlayer sprite;','CDisplay display; CSoundPlayer player;'),('&sprite','&player'))
def src(r,*R):
    global ns
    t=open(T+'src/compiled/'+ent[r]['Source'],newline='').read()
    for a,b in R: assert t.count(a)==1,(r,a,t.count(a)); t=t.replace(a,b)
    open(N+f'jsrc/{r}.cpp','w',newline='').write(t); ns+=1
src('012133c0',('// Leaf: ?Play@CPhysicalPlayer@@QAEXPAUCSoundEventManager@@PAUSPlayDesc@@PAUCSoundEvent@@PAUSEventLevel@@MM@Z','// Leaf: '+nm['00c271f0']))
src('00c0af20',('the landed Shutdown 0x00C091F0 (m_pFirst)','CSoundSystem::Update 0x00C091F0'),("the owner's display Refresh @ 0x00C11180","CSoundEventManager::MarkGainChanged @ 0x00C11180"),('(the owner model of the landed SetSlot 0x00C0B380: display at +0x38,','(the sound system has the event manager at +0x38, the'),('// Vendor naming wave V1 (one address, one name): 0x00C11180 ?SetFlagBit1@CLockedFlagOwner_00c11180@@QAEXXZ (was ?Refresh@CDisplay@@QAEXXZ)\n',''),("refresh the owner's display object and its optional sprite",'mark the gain of the event manager as changed and update the music player, when there is one'),('the sprite update is a tail','the music player\'s update is a tail'),('and sprite Update\n//   @ 0x00C15B90','and CSoundPlayer::UpdateGain\n//   @ 0x00C15B90'),('sprite at +0x60','music player at +0x60'))
print('sources',ns,'tests',nt+2)
