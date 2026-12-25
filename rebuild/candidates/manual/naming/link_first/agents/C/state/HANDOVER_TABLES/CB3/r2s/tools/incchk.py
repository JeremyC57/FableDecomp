"""incchk.py <from> <to>: rows that include a changed shared header and get no edit of their own: cl with the changed headers; own function equal to retail,
no right table made wrong. work/inc/<addr>.pkl"""
import sys,os,pickle,clp,ct
R=clp.R; inc=pickle.load(open(R+'incl.pkl','rb'))
def rows():
    s=set()
    for h in os.listdir(R+'ov/engine'):
        if h!='CTCDriverBase.h': s|=set(inc.get('engine/'+h,()))
    P=pickle.load(open(R+'pick.pkl','rb')); s={a for a in s if a not in P or P[a][1] is None}
    return sorted(a for a in s if a in clp.ROW and ct.path(a) and clp.SELF.get(a))
def same(a):
    """the row preprocesses to the same text with the old and the new headers: nothing to compile"""
    import subprocess,re
    p=ct.path(a); o=[]
    for i in ([R+'ov'],[]):
        r=subprocess.run(ct.BASE[:-6]+['-E','-P']+['-D'+f[2:] for f in ct.FL.get(a,[]) if f.startswith('/D')]+['-I'+clp.S+'/wine/vc71rtm/include']+['-I'+x for x in i]+['-I'+clp.W+'/rebuild/include','-I'+os.path.dirname(p),p],capture_output=True,text=True,errors='replace')
        if r.returncode and ' error: ' in r.stderr: return False
        o.append(re.sub(r'\s+',' ',r.stdout))
    return o[0]==o[1]
if __name__=='__main__':
    os.makedirs(R+'inc',exist_ok=True); L=rows(); T0=os.path.getmtime(R+'chain4.sh') if os.path.exists(R+'chain4.sh') else 0
    if len(sys.argv)<2: print(len(L)); sys.exit()
    k=0
    for a in L[int(sys.argv[1]):int(sys.argv[2])]:
        q=R+'inc/'+a+'.pkl'
        if os.path.exists(q) and os.path.getmtime(q)>T0: k+=1; continue
        t=open(ct.path(a),encoding='utf-8',errors='surrogateescape',newline='').read(); z=clp.judge(a,t,'inc'); pickle.dump(z,open(q,'wb')); ok=z['rc']==0 and z['own'].startswith('same')
        if not ok and same(a): z=dict(rc=0,own='same: preprocesses to the same text',tabs={},msg=''); pickle.dump(z,open(q,'wb')); ok=True
        k+=ok
        if not ok: print(a,z['rc'],z['own'],z['msg'][-160:])
        try: os.remove(R+'cl/'+a+'.inc.obj'); os.remove(R+'cl/'+a+'.inc.cpp')
        except OSError: pass
    print(sys.argv[1],k,flush=True)
