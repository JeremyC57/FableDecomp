"""tab.py TABLE COUNT ... : slots of class tables in Fable.exe with the landed leaf of each function and the names bound to it; dis ADDR LEN : disassembly"""
import os,re,struct,sys,glob,subprocess
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rd(a,k):
    for _,vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
if sys.argv[1]=='dis':
    for i in range(2,len(sys.argv),2):
        a=int(sys.argv[i],16); open('/tmp/x.%d'%os.getpid(),'wb').write(rd(a,int(sys.argv[i+1]))); print('==',sys.argv[i])
        print('\n'.join(l for l in subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--no-show-raw-insn','--adjust-vma=%#x'%a,'/tmp/x.%d'%os.getpid()],capture_output=True,text=True).stdout.splitlines()[7:])); os.remove('/tmp/x.%d'%os.getpid())
    sys.exit()
bind={}
for l in open('rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'):
    q=l.split('\t'); bind.setdefault(q[1],[]).append(q[0]) if len(q)>1 else 0
def leaf(a):
    p=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); m=re.search(r'// Leaf: (\S+)',open(p[0],errors='replace').read()) if p else None
    return m[1] if m else ('row, no leaf line' if p else 'NOT LANDED')
for i in range(1,len(sys.argv),2):
    t=sys.argv[i]; print(t,[x for x in bind.get(t,[])])
    for k in range(int(sys.argv[i+1])):
        a='%08x'%struct.unpack('<I',rd(int(t,16)+4*k,4))[0]; print('  %2d %s %-75s %s'%(k,a,leaf(a)[:75],[x[:50] for x in bind.get(a,[])][:2]))
