"""seq.py HOME:ROW : order of calls and string literals, Fable.exe v copy"""
import sys,os,csv,re,difflib; PA=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
def st(a):
    b=rd(a,64); z=b.split(b'\0')[0]; return z.decode('latin1') if len(z)>1 and all(31<c<127 for c in z) else b.decode('utf-16le','replace').split('\0')[0]
SK=re.compile(r'\?\?[01]CCharString|\?\?[01]CWideString|CCountedPointer')
def sq(L,o=None):
    r=[]
    for p,m,t in L:
        if m=='call': 
            if not SK.search(t): r.append('call '+re.sub(r'\{\w+\}','',t))
        for h in re.findall(r'L(012[0-9a-f]{5})',t): r.append('"'+st(int(h,16))+'"')
        for h in re.findall(r'(\?\?_C@_[^ }\]]+)',t):
            k=next((n for n in o.def_ if n.startswith(h)),None)
            if k: sc,v=o.def_[k]; b=o.sec[sc][1][v:]; z=b.split(b'\0')[0]; r.append('"'+(z.decode('latin1') if len(z)>1 else b.decode('utf-16le','replace').split('\0')[0])+'"')
    return r
for q in PA:
    h,a=q.split(':'); o=Ob(L7+'w/used/obj/%s.obj'%a); R=[r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['home']==h and r['row']==a]
    for r in R:
        n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']; x,y=sq(side_exe(int(h,16))),sq(side_obj(o,n),o); print('####',h,a,n[:100],len(x),len(y))
        for tg,i1,i2,j1,j2 in difflib.SequenceMatcher(None,x,y,autojunk=False).get_opcodes():
            if tg=='equal': print('  = %d'%(i2-i1)); continue
            for k in range(max(i2-i1,j2-j1)): print(' R %-75s| C %s'%(x[i1+k][:75] if i1+k<i2 else '',y[j1+k][:75] if j1+k<j2 else ''))
