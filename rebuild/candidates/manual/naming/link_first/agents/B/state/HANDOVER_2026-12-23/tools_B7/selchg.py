# selchg.py KDIR.. : homes of a kit whose own function changes selection 1 (NODUPLICATES) -> 2 (ANY), trial objects hh/ v no/: template / ??_G / class template member (README only) or MAY (needs the MAY list)
import sys,os,re,subprocess
sys.path.insert(0,'LANEROOT/p9_b7/tools2')
B='LANEROOT/p9_b7/'
def sel(o):
    # symbol -> selection
    r=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; sec={}; D={}
    for b in re.split(r'\n  Symbol \{',r)[1:]:
        n=re.search(r'Name: (.*)',b)[1].strip(); s=re.search(r'Section: \S+ \((-?\d+)\)',b); x=re.search(r'Selection: (\w+)',b)
        if not s: continue
        s=int(s[1])
        if x: sec[s]=x[1]
        elif s>0 and re.search(r'StorageClass: (External|Static)',b): D[n]=sec.get(s,'none')
    return D
def tmpl(n): return n.startswith('??$') or n.startswith(('??_G','??_E')) or re.match(r'\?+[^@]*?@\?\$|\?\?[^@]{0,3}\?\$',n) or '@?$' in n.split('@@')[0]
for k in sys.argv[1:]:
    self={}
    for f in (B+'hw/rebuild/oracles/self_symbols.tsv',):
        for l in open(f,encoding='utf-8'):
            q=l.split('\t')
            if len(q)>1: self[q[0]]=q[1]
    H={}
    for l in open(B+k+'/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[0]==q[3]: H[q[0]]=(q[1],q[2])
    for a in open(B+k+'/A.txt').read().split():
        o,n=B+k+'/hh/%s.obj'%a,B+k+'/no/%s.obj'%a
        if not (os.path.exists(o) and os.path.exists(n)): print(k,a,'no object'); continue
        z=re.search(r'^\s*// Leaf: (\S+)',open(B+k+'/p/%s.cpp'%a,errors='replace').read(),re.M); new=z[1] if z else ''
        so,sn=sel(o),sel(n); on,nn=H.get(a,(self.get(a,''),self.get(a,'')))
        if nn not in sn and new in sn: nn=new
        if on not in so: on=nn if nn in so else on
        x,y=so.get(on,'?'),sn.get(nn,'?')
        if x!=y or '?' in (x,y): print(k,a,x,'->',y,'template' if tmpl(nn) else 'MAY',nn[:170])
