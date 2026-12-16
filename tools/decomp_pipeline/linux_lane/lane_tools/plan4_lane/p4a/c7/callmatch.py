# callmatch.py PROOF OUT : R11 independent placement for tier-B rows whose other PDB is silent: (a) VSLOT, the address in a vftable slot of the
# hint's class; (b) CALLMATCH (R8 method), an agree_pdb retail caller calls the address and the caller's FableWin (or Ego_r) proc calls the hint at
# the same position of the call sequence filtered to the names both lists know.
import json, re, struct, subprocess, bisect, sys, os, collections
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a10'
rec=json.load(open(S+'/p4a/trk6/rec.json'))
class PE:
    def __init__(s,p):
        s.p=p; d=s.d=open(p,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
        s.ib=struct.unpack_from('<I',d,pe+24+28)[0]; s.secs=[]
        for i in range(n):
            o=pe+24+so+i*40; s.secs.append((d[o:o+8].rstrip(b'\0'),struct.unpack_from('<I',d,o+12)[0],struct.unpack_from('<I',d,o+8)[0],struct.unpack_from('<I',d,o+20)[0],struct.unpack_from('<I',d,o+16)[0]))
    def rd(s,a,k):
        r=a-s.ib
        for nm,va,vs,raw,rs in s.secs:
            if va<=r<va+vs: return s.d[raw+r-va:raw+r-va+k]
    def res(s,t):
        for _ in range(4):
            b=s.rd(t,5)
            if b and b[0]==0xe9: t=t+5+struct.unpack_from('<i',b,1)[0]
            else: break
        return t
    def callers(s,t):
        out=[]
        for nm,va,vs,raw,rs in s.secs:
            if nm!=b'.text': continue
            b=s.d[raw:raw+min(vs,rs)]; i=b.find(b'\xe8')
            while i!=-1:
                if i+5<=len(b) and s.ib+va+i+5+struct.unpack_from('<i',b,i+1)[0]==t: out.append(s.ib+va+i)
                i=b.find(b'\xe8',i+1)
        return out
    def calls(s,a,b):
        o=subprocess.run(['objdump','-d','-M','intel','--start-address=%#x'%a,'--stop-address=%#x'%b,s.p],capture_output=True,text=True).stdout
        r=[]
        for l in o.splitlines():
            m=re.search(r'^\s*([0-9a-f]+):.*\scall\s+0x([0-9a-f]+)',l)
            if m: r.append((int(m.group(1),16),s.res(int(m.group(2),16))))
        return r
RET=PE(S+'/dl/game/Fable The Lost Chapters/Fable.exe'); FW=PE(S+'/pdb/debug tlc/FableWin.exe'); ER=PE(S+'/pdb/debug tlc/ego_r.exe')
def load(f):
    a2n={}; n2a=collections.defaultdict(list)
    for l in open(W+'/ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match(r'^[0-9a-f]{8}$',q[0]): x=int(q[0],16); a2n[x]=q[1]; n2a[q[1]].append(x)
    return a2n,n2a,sorted(a2n)
PF=load('fablewin_pdb_names.tsv'); PR=load('egor_pdb_names.tsv')
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cwd=os.getcwd(); os.chdir(W); cat=CP.catalog('.'); os.chdir(cwd)
ret=sorted(int(a,16) for a in cat if re.match(r'^[0-9a-f]{8}$',a))
def rname(t):
    r=rec.get('%08x'%t) or {}
    return r['names'][0] if r.get('names') and len(r['names'])==1 and r.get('status') in ('agree_pdb','agree_std','agree_proc') else None
def match(a,h,P,X):
    a2n,n2a,pa=P
    if h not in n2a: return None
    for s in RET.callers(a):
        i=bisect.bisect_right(ret,s)-1; c=ret[i]; cend=ret[i+1]
        cn=rname(c)
        if not cn or len(n2a.get(cn,[]))!=1: continue
        fc=n2a[cn][0]; fe=pa[bisect.bisect_right(pa,fc)]
        rs=[(x,(h if t==a else rname(t))) for x,t in RET.calls(c,cend)]
        fs=[a2n.get(t) for x,t in X.calls(fc,fe)]
        K=(set(n for _,n in rs if n) & set(n for n in fs if n)) | {h}
        rf=[n for x,n in rs if n in K]; ff=[n for n in fs if n in K]
        pos=[k for k,(x,n) in enumerate([(x,n) for x,n in rs if n in K]) if x==s]
        if not pos: continue
        p=pos[0]
        if p<len(ff) and ff[p]==h and ff[:p]==rf[:p]: return 'CALLMATCH %08x=%s pos %d/%d'%(c,cn[:60],p,len(rf))
    return None
L=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
o=open(sys.argv[2],'w'); o.write('\t'.join(L[0]+['independent_check'])+'\n')
for q in L[1:]:
    chk=''
    if q[2].startswith('B'):
        a=int(q[0],16); h=q[3]
        m=re.match(r'^\?\?[0-9_A-Z](\w+)@@|^\?\w+@(\w+)@@',h); cls=(m.group(1) or m.group(2)) if m else None
        if cls and any(x.split('@')[0]==cls for x in q[7].split(';') if x): chk='VSLOT '+q[7][:60]
        else:
            other=(PF,FW) if q[5]=='PLACED' else (PR,ER)
            chk=match(a,h,*other) or 'none'
    o.write('\t'.join(q+[chk])+'\n')
