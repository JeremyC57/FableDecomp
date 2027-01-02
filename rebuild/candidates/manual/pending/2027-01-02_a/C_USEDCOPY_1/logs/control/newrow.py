"""newrow.py KITDIR NRDIR TREE EXE : the new rows of a kit, after the builder (which makes no new row). NRDIR has src.py (LEAF, NEW), st/ (source, test) and o/ (our objects, mk.cc). Writes stage/, FILES, NEW_ROWS, ROWS.txt, rows.txt, BOUNDS,
LABELS, SELF_SYMBOLS, EXPECTED_MOVES and _work/obj of KITDIR. The `bytes` column comes from our own object: its call and data fields get the address that rebuild/oracles (reloc_bindings.tsv, self_symbols.tsv) has for the name.
EXE is only compared with, afterwards, over the whole length; one differing byte stops the script before it writes. Same rule as logs/control/fill_bytes.py of C_NEWROWS_1. Writes no list of the tree: the gate's apply_new_rows.py does that."""
import os,sys,struct,shutil,hashlib,subprocess
KD,NR,W,EXE=[x.rstrip('/') for x in sys.argv[1:5]]; sys.argv=['x']*3; kit=os.path.basename(KD); sys.path[:0]=[NR,os.environ['KEEP'],os.environ['S']+'/oc/pyemu']; from lib7 import funcs; from src import LEAF,NEW
B={}
for f,n,a in(('reloc_bindings',0,1),('self_symbols',1,0)):
    for l in open(W+'/rebuild/oracles/%s.tsv'%f,errors='replace').read().splitlines():
        q=l.split('\t')
        if len(q)>1: B.setdefault(q[n],set()).add(q[a].lower())
d=open(EXE,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
def retail(a,n):
    for i in range(ns):
        va,rs,ro=struct.unpack_from('<III',d,so+40*i+12); r=a-0x400000
        if va<=r<va+rs: return d[ro+r-va:ro+r-va+n]
have=open(W+'/rebuild/build_candidates.ps1',errors='replace').read(); man={l.split('\t')[0] for l in open(W+'/rebuild/manifest/functions.tsv')}; out=[]
for a,leaf in LEAF.items():
    N=NEW[a]; assert "Address = '%s'"%a not in have and a not in man,a; _,b,rel=funcs(NR+'/o/%s.obj'%a)[leaf]; b=bytearray(b); assert len(b)==N['length'],len(b)
    for off,ty,s in rel:
        t=B.get(s,set()); assert len(t)==1,(a,s,t); to=int(min(t),16); assert ty in(6,0x14); x=struct.unpack_from('<I',b,off)[0]
        struct.pack_into('<I',b,off,(x+to-(int(a,16)+off+4 if ty==0x14 else 0))&0xffffffff); print('%s +%#04x %s %s 0x%s'%(a,off,'call' if ty==0x14 else 'data',s,min(t)))
    assert bytes(b)==retail(int(a,16),len(b)),a+' differs from Fable.exe'; print(a,len(b),'bytes of our object, equal to Fable.exe in every byte, call and data fields included'); out.append((a,leaf,N,b.hex()))
def app(f,l):
    p=KD+'/'+f; t=open(p).read() if os.path.exists(p) else ''; open(p,'w').write((t if not t or t.endswith('\n') else t+'\n')+l+'\n')
new=[]
for a,leaf,N,h in out:
    assert a not in open(KD+'/rows.txt').read().split(),a+' is in the kit already'
    for k,e in(('src/compiled','.cpp'),('tests','_test.cpp')):
        p='rebuild/%s/%s%s'%(k,N['file'],e); t=KD+'/stage/'+p; os.makedirs(os.path.dirname(t),exist_ok=True); shutil.copyfile(NR+'/st/'+p,t); x=open(t,'rb').read(); new.append(p); assert not os.path.exists(W+'/'+p)
        app('FILES.tsv','\t'.join([p,hashlib.sha1(x).hexdigest(),str(x.count(b'\n')),'stage/'+p,'new row '+('source' if k!='tests' else 'test'),'']))
    app('NEW_ROWS.tsv','\t'.join([a,N['module'],N['name'],str(N['length']),h,N['file']+'.cpp',N['file']+'_test.cpp',N['passp'],N['flags'],'','add']))
    app('ROWS.txt',a); app('rows.txt',a); app('BOUNDS.tsv','%s\t%d\t%s::%s\t%s: %s'%(a,N['length'],N['module'],N['name'],kit,N['evidence'])); app('LABELS.tsv','%s\t%s::%s\t%s'%(a,N['module'],N['name'],N['evidence']))
    app('SELF_SYMBOLS.tsv','%s\t%s\tRELOCATION_MATCH\t%s'%(a,leaf,leaf)); app('EXPECTED_MOVES.tsv','%s\t-\t%s'%(a,N['sets'])); shutil.copyfile(NR+'/o/%s.obj'%a,KD+'/_work/obj/%s.new.obj'%a)
open(os.environ['L']+'/newfiles.lst','w').write('\n'.join(new+['ghidra_out/labels_kits_%s_%s.tsv'%(kit,__import__('time').strftime('%Y-%m-%d',__import__('time').gmtime()))])+'\n')   # restore.sh takes exactly these files out of the worktree again
