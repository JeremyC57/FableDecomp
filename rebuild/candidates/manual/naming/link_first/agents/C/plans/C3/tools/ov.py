#!/usr/bin/env python3
"""ov.py ROW [ROW..]: compile rows in the overlay tree tmp/ov (links into the worktree; edited files are real copies there), and compare each with its HEAD
object: the row's own function's bytes against retail (auto-re-candidates) and the names its relocations use. Prints name@offset->retail target."""
import sys,os,subprocess,re,struct,hashlib
S=os.environ['S']; D=S+'/research/C3'; W=os.environ['FABLE_ROOT']; O=D+'/tmp/ov'
sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
import census_pairs as CP
from objeq_rename import coff
ent={a.replace('0x',''):v for a,v in CP.catalog(W).items()}; rb={a.replace('0x',''):b for a,b in CP.retail_bytes(W).items()}
def cc(row,root):
    kv=ent[row]; o='%s/tmp/obj/%s.%s.obj'%(D,row,'ov' if root==O else 'head'); os.makedirs(D+'/tmp/obj',exist_ok=True)
    e=dict(os.environ,FABLE_ROOT=root); src=root+'/rebuild/src/compiled/'+kv['Source']
    fl=[f for f in kv.get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
    cpy=root+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
    r=subprocess.run(['nice','-n','15','timeout','60','python3','-I',cpy,src,o]+fl,capture_output=True,text=True,env=e)
    open(D+'/tmp/compiles.log','a').write(row+' '+root[-12:]+' %d\n'%r.returncode)
    return (o,r) 
def leaf(row,root):
    t=open(root+'/rebuild/src/compiled/'+ent[row]['Source'],encoding='utf-8',errors='replace').read(); m=re.search(r'^// Leaf:[ \t]*(\S+)',t,re.M); return m.group(1) if m else ''
def show(row,root=O):
    o,r=cc(row,root)
    if r.returncode or not os.path.exists(o): return print(row,'COMPILE FAIL',(r.stdout+r.stderr)[-900:])
    d=subprocess.run(['objdump','-dr','-M','intel',o],capture_output=True,text=True).stdout
    b=rb.get(row,b''); best=None; lf=leaf(row,root)
    for sec in re.split(r'\nDisassembly of section ',d)[1:]:
        for m in re.finditer(r'\n[0-9a-f]+ <([^\n]+)>:\n(.*?)(?=\n\n|\Z)',sec,re.S):
            nm,body=m.groups(); by=bytearray(); rel=[]
            base=None
            for l in body.split('\n'):
                q=re.match(r'\s*([0-9a-f]+):\t((?:[0-9a-f]{2} )+)',l)
                if q: 
                    a=int(q.group(1),16); base=a if base is None else base; by+=bytes.fromhex(q.group(2)); continue
                q=re.match(r'\s*([0-9a-f]+): (\w+)\s+(\S+)',l)
                if q: rel.append((int(q.group(1),16)-base,q.group(2),q.group(3)))
            c=bytes(by[:len(b)]); mask=set(i for x,_,_ in rel for i in range(x,x+4))
            same=len(c)==len(b) and all(c[i]==b[i] for i in range(len(b)) if i not in mask)
            if same and (nm==lf or not lf or best is None): 
                best=(nm,rel)
                if nm==lf: break
    if not best: return print(row,'NO FUNCTION EQUALS RETAIL (leaf %s)'%lf[:80])
    va=int(row,16); print(row,'EQUAL',best[0][:120])
    for off,k,s in best[1]:
        v=struct.unpack_from('<I',b,off)[0]; tg=(va+off+4+v)&0xffffffff if k=='DISP32' else v
        print('    +%x %s -> %08x'%(off,s[:150],tg))
if __name__=='__main__':
    root=W if sys.argv[1]=='head' else O
    for r in sys.argv[1:]:
        if r!='head': show(r,root)
