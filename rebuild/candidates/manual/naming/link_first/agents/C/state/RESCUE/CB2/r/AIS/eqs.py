"""eqs.py KIT : in each Alloc trial object of the kit, every ??_G / ??0 / ??1 copy against Fable.exe at its home (self_symbols / rttivt / LIST_A). Any tool failure stops the run."""
import re,sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; R=L+'r/'+K+'/'; T=S+'wt_cb2_g/'
def run(c):
    r=subprocess.run(c,capture_output=True,text=True,cwd=T)
    if r.returncode or not r.stdout.strip(): sys.exit('EQS tool error: %s\n%s'%(' '.join(c),r.stderr[-300:]))
    return r.stdout
SS={}
for l in open(T+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SS.setdefault(q[1],q[0])
for l in open(L+'tt/rttivt.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[2]=='0': SS['??_G%s@@UAEPAXI@Z'%q[0]]=q[3]
LA={}
for l in open(L+'r/AIS/LIST_A.tsv'):
    q=l.rstrip('\n').split('\t'); LA[q[5]]=q; SS['??0%s@@QAE@XZ'%q[1]]=q[0]
import struct
_x=open(os.environ['FABLE_EXE'],'rb').read(); _pe=struct.unpack_from('<I',_x,60)[0]; _k=struct.unpack_from('<H',_x,_pe+6)[0]; _o=_pe+24+struct.unpack_from('<H',_x,_pe+20)[0]
def dw(v):
    for i in range(_k):
        vs,va,rs,rp=struct.unpack_from('<IIII',_x,_o+40*i+8)
        if va<=v-0x400000<va+rs: return struct.unpack_from('<I',_x,rp+v-0x400000-va)[0]
for tb,c in ((0x01231C4C,'VCThingPlayerCreature'),(0x01238C6C,'VCThing'),(0x01237F14,'$$CBVCThingPlayerCreature'),(0x0123E7D8,'VCThingCreatureBase'),(0x0123E7E0,'VCThingAICreature'),(0x01244344,'VCThingBuilding'),(0x0125A858,'VCThingObject'),(0x01237F1C,'$$CBVCThing'),(0x0125C29C,'$$CBVCThingGameObject')):
    SS['??_G?$CIntelligentPointer@%s@@@@UAEPAXI@Z'%c]='%08x'%dw(tb)          # slot 0 of the pointer's class table (RTTI)
n=eq=0; bad=[]; nohome={}
for a in open(R+'in.txt').read().split():
    if a not in LA: continue
    o=R+'e/%s.obj'%a
    if not os.path.exists(o): bad.append((a,'no object')); continue
    n+=1
    for s in sorted(set(re.findall(r'\(sec +[1-9]\d*\).* (\?\?(?:_G|0|1)\S+)$',run(['llvm-objdump','-t',o]),re.M))):
        h=SS.get(s)
        if not h: nohome[s]=nohome.get(s,0)+1; continue
        x=run(['python3',L+'tools/eqretail.py',o,h,'^'+re.escape(s)+'$']).split('\n')[0]
        if re.search(r' \d+ EQ ',x): eq+=1
        else: bad.append((a,LA[a][1][14:],s,h,x.split('next')[0][-12:]))
for b in bad: print(*b)
for s in sorted(nohome): print('NOHOME',nohome[s],s)
print('EQS',K,'objects',n,'copies equal',eq,'differ',len(bad),'without a home',len(nohome))
