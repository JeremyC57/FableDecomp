"""edit.py ROOT : 0073d860 (~CModeStandBase, virtual spelling) and the three power-up constructors on the shared CModeStandBase / CTCCreatureModeManager / CAnimFilterOfGroup; class body = RS3's text (virtual records of the PDBs)"""
import sys,os,re,glob,subprocess
root=sys.argv[1]; K=os.environ['KEEP']+'/MODES_1/'; S=os.environ['S']
def path(a): return subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
def wr(f,t): os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',encoding='utf-8',newline='').write(t)
c=open(K+'0073d860.cpp').read(); wr(path('0073d860'),c); H=c[c.index('#define'):c.index('class __declspec(novtable)')]
for a in ('008db030','008db0e0','008db190'):
    f=path(a); old=open(f,encoding='utf-8',newline='').read().replace('\r\n','\n'); r3=open(glob.glob(S+'/research/RS3/rows/*_%s.cpp'%a)[0],encoding='utf-8').read().replace('\r\n','\n')
    head=''.join(l+'\n' for l in old.split('\n') if l.startswith('//')); m=old[old.index('class CMainGameComponent {'):]; m=m[:m.index('};')+3]
    n=r3[r3.index('namespace NCreatureMode{class CModeGuildmaster'):].rstrip('\n'); n=n.replace(' private:public:',' public:').replace('private:public:','')
    if a=='008db0e0':   # RS3 had no table for this class: vtgate2 gives the functions of vftable 0x012685F0 (FableWin.pdb class record)
        o='class CModeGuildmasterPowerUpShield:public CModeStandBase{public:'; assert n.count(o)==1
        n=n.replace(o,'''class CModeGuildmasterPowerUpShield:public CModeStandBase{
public:
    // slot 0: the implicit destructor, 0x007435E0
    virtual unsigned long GetType() const;                                                     // slot 1  0x00742E40
    virtual void FrameUpdate();                                                                // slot 3  0x008E20F0
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00742E50
    virtual void OnActivate();                                                                 // slot 5  0x008E0060
    virtual void OnDeactivate();                                                               // slot 6  0x008D7A90
''')
    wr(f,head+'// Classes: the shared CModeStandBase (declares its destructor 0x0073D860), CModeBase and CAnimFilterOfGroup; the row had its own copies of them.\n'+H+'#include "engine/CModeStandBase.h"\n#include "stlport/fable_containers.h"\nclass CThingAICreature;\n'+m+n+'\n')
open(K+'rows.txt','w').write('0073d860\n008db030\n008db0e0\n008db190\n'); print('4 rows')
