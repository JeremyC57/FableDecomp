# egorcmp.py <retail exe> <ego_r exe> name:egorva:egorsize:retailva:retaillen ...  -> instruction-level similarity (addresses/branch targets masked)
import sys,subprocess,re,difflib,os,tempfile
sys.path.insert(0,os.path.dirname(__file__)); import pecut
def dis(img,a,n):
    b=pecut.cut(img,a,n); f=tempfile.NamedTemporaryFile(delete=False); f.write(b); f.close()
    o=subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel',f.name],capture_output=True,text=True).stdout; os.unlink(f.name)
    out=[]
    for l in o.splitlines():
        p=l.split('\t')
        if len(p)<3: continue
        t=re.sub(r'\s+',' ',p[2].strip())
        t=re.sub(r'^(j\w+|call|loop\w*) 0x[0-9a-f]+',r'\1 T',t)
        t=re.sub(r'0x[0-9a-f]{6,8}\b','ADDR',t)   # absolute addresses
        t=re.sub(r'(ds|fs):ADDR','ADDR',t)
        out.append(t)
    return out
R=pecut.load(sys.argv[1]); E=pecut.load(sys.argv[2])
for spec in sys.argv[3:]:
    nm,ev,es,rv,rl=spec.split(':'); a=dis(E,int(ev,16),int(es)); b=dis(R,int(rv,16),int(rl))
    sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
    print(f"{nm}\tegor {ev}+{es} ({len(a)} ins)\tretail {rv}+{rl} ({len(b)} ins)\tratio {sm.ratio():.3f}\tidentical {a==b}")
