# calls.py <retail> <ego_r.exe> <retail_va> <len> <egor_va> <len> : callee names on both sides (retail via catalog names, Ego_r via its PDB table), in order
import sys,os,subprocess,re,tempfile,bisect
sys.path.insert(0,os.path.dirname(__file__)); import pecut
R='/home/user/FableDecomp'
def calls(img,a,n):
    b=pecut.cut(img,a,n); f=tempfile.NamedTemporaryFile(delete=False); f.write(b); f.close()
    o=subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--adjust-vma=%#x'%a,f.name],capture_output=True,text=True).stdout; os.unlink(f.name)
    out=[]
    for l in o.splitlines():
        m=re.search(r'^\s*([0-9a-f]+):\t.*\t(call|jmp)\s+0x([0-9a-f]+)$',l)
        if m:
            t=int(m.group(3),16)
            if not (a<=t<a+n): out.append((int(m.group(1),16)-a,m.group(2),t))
        m=re.search(r'^\s*([0-9a-f]+):\t.*\tret\s*(0x[0-9a-f]+)?\s*$',l)
        if m: out.append((int(m.group(1),16)-a,'ret',int(m.group(2) or '0',16)))
    return out
cat={}
for l in open(R+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[int(q[0],16)]=q[1]
import csv
for r in csv.DictReader(open(R+'/rebuild/manifest/functions.tsv',encoding='utf-8-sig'),delimiter='\t'):
    try: a=int(r['address'],16)
    except: continue
    cat.setdefault(a,'['+r['module']+'::'+r['name']+']')
eg={}
for l in open(R+'/ghidra_out/egor_obj_functions.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>=6 and re.fullmatch(r'[0-9a-f]{8}',q[2]): eg[int(q[2],16)]=q[5]
RI=pecut.load(sys.argv[1]); EI=pecut.load(sys.argv[2])
ra,rl,ea,el=int(sys.argv[3],16),int(sys.argv[4]),int(sys.argv[5],16),int(sys.argv[6])
def thunk(img,t):  # follow jmp thunks (ILT)
    b=pecut.cut(img,t,5)
    if b[0]==0xE9: import struct; return (t+5+struct.unpack('<i',b[1:])[0])&0xffffffff
    return t
print('retail %08x'%ra)
for o,k,t in calls(RI,ra,rl): print('  +%03x %s %s'%(o,k,('%#x'%t) if k=='ret' else '%08x %s'%(t,cat.get(t,'?'))))
print('ego_r %08x'%ea)
for o,k,t in calls(EI,ea,el):
    if k!='ret': t2=thunk(EI,t)
    print('  +%03x %s %s'%(o,k,('%#x'%t) if k=='ret' else '%08x %s'%(t2,eg.get(t2,'?'))))
