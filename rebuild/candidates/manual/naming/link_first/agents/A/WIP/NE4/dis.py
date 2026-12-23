"""dis.py OBJ SYMBOL ADDR : side by side disassembly of the object's function and retail's, lines that differ (objdump)"""
import os,re,struct,subprocess,sys,tempfile
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rd(a,k):
    for _,vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
secs,sy=coff(sys.argv[1]); a=int(sys.argv[3],16); s=[v for v in sy.values() if v['name'].startswith(sys.argv[2]) and v['sec']>0]; assert s,[v['name'] for v in sy.values() if v['sec']>0]
s=s[0]; c=secs[s['sec']-1]; code=bytearray(c['raw'][s['value']:]); ret=bytearray(rd(a,int(sys.argv[4]) if len(sys.argv)>4 else len(code))); rel={}
for ra,si,ty in c['rel']:
    k=ra-s['value']
    if 0<=k<len(code): rel[k]=sy[si]['name']; code[k:k+4]=b'\0'*4
def dis(b,z=()):
    b=bytearray(b)
    f=tempfile.NamedTemporaryFile(delete=False,dir=os.environ['L']); f.write(b); f.close(); t=subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--no-show-raw-insn',f.name],capture_output=True,text=True).stdout
    return [re.sub(r'\s+',' ',l.split(':',1)[1]).strip()+'   '+' '.join(rel[k] for k in rel if z and int(l.split(':')[0],16)<=k<int(l.split(':')[0],16)+1) for l in t.splitlines() if re.match(r'\s+[0-9a-f]+:',l)]
print(s['name'],len(code),len(ret))
import difflib
N=lambda x:[re.sub(r'0x[0-9a-f]{6,}','ADDR',l) for l in x]
for l in difflib.unified_diff(N(dis(ret)),N(dis(code)),'retail','object',lineterm='',n=2): print(l)
