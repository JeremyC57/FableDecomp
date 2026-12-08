# aitri.py <addr>...: per CAIStateGroup Alloc: vftable (from the Alloc's vtable store, via RTTI end), each slot's tracker status (rec.json) where not agree_*
import os,sys,struct,json,re,subprocess
W=os.environ['W']; E=open(os.environ['FABLE_EXE'],'rb').read(); rec=json.load(open(os.environ['A']+'/trk/rec.json'))
pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[]
for i in range(ns):
    q=so+40*i; vsz,va_,rs,rp=struct.unpack_from('<IIII',E,q+8); SEC.append((E[q:q+8].rstrip(b'\0'),va_+0x400000,rs,rp))
def rd(va):
    for n,v,rs,rp in SEC:
        if v<=va<v+rs: return struct.unpack_from('<I',E,rp+va-v)[0]
def sec(va):
    for n,v,rs,rp in SEC:
        if v<=va<v+rs: return n
for a in sys.argv[1:]:
    d=subprocess.run(['objdump','-d','-M','intel','--start-address=0x'+a,'--stop-address=0x%x'%(int(a,16)+60),os.environ['FABLE_EXE']],capture_output=True,text=True).stdout
    m=re.findall(r'mov\s+DWORD PTR \[(?:esi|eax)\],0x([0-9a-f]+)',d); c=re.findall(r'call\s+0x([0-9a-f]+)',d)
    if not m: print(a,'NOVT',c); continue
    vt=int(m[0],16); bad=[]
    for i in range(80):
        x=rd(vt+4*i)
        if i>0 and (sec(x)!=b'.text' or rd(vt+4*i)==None): break
        if i>0 and sec(rd(vt+4*i-4+4) or 0)!=b'.text': break
        # stop at next COL: dword before a vftable points to .rdata (COL)
        if i>0 and sec(rd(vt+4*i+0) or 0)!=b'.text': break
        r=rec.get('%08x'%x,{}); st=r.get('status','NONE')
        if not st.startswith('agree'): bad.append('%d:%08x:%s:%s'%(i,x,st,(r.get('self_leaf') or '')[:60]))
        if sec(rd(vt+4*i+4) or 0)!=b'.text': n=i+1; break
    print(a,'vt=%08x'%vt,'calls='+','.join(c[:3]),'n=%d'%(i+1),'BAD' if bad else 'CLEAN',' '.join(bad)[:400])
