"""tplrow.py [addr..]: rows whose wrong tables belong to the CPersistContext_Transferable... templates: the generic base gets FableWin.pdb's pure functions,
the template the private overriders. cl decides; work/fix2/<addr>.pkl (mode 'template')"""
import sys,re,pickle,ct,clp,edit,rowfix2 as F
G={'CPersistContext_TransferableComponentGenericType':[('void','TransferOut','CPersistContext &, CCharString &'),('void','TransferIn','CPersistContext &, CStringParser &')],
 'CPersistContext_TransferableVectorGenericType':[('long','Size',''),('void','Resize','long'),('void','TransferOut','CPersistContext &, CCharString &, long'),('void','TransferIn','CPersistContext &, CStringParser &, long')],
 'CPersistContext_TransferableSubComponentGenericType':[('void','Transfer','CPersistContext &'),('bool','AreDefaultValsApplied',''),('void','SetDefaulValsApplied','bool')],
 'CPersistContext_TransferableVectorOfSubComponentsGenericType':[('long','Size',''),('void','Resize','long'),('bool','AreDefaultValsApplied','long'),('void','SetDefaultValsApplied','long, bool'),('void','Transfer','CPersistContext &, long')]}
def body(t,c,L,pure):
    f=edit.find(t,c)
    if not f: return t
    a,o,e=f; s,it=edit.items(t,o,e); n=t; dfl='private' if t[a:a+5]=='class' else 'public'; keep=[]
    for x in reversed(it):
        if x[0]=='member' and re.search(r'\bvirtual\b',s[x[1]:x[2]].split('(')[0]):
            if x[4]=='body':
                nm=edit.fname(s[x[1]:x[2]]); 
                if nm in [z[1] for z in L]: keep.append(nm); continue
            le=n.find('\n',x[2]); q=le if re.match(r'\s*//',n[x[2]:le]) else x[2]; n=n[:x[1]].rstrip(' ')+n[q:]
    b='\n'+('public:' if pure else 'private:')+'\n'+''.join('    virtual %s %s(%s)%s;\n'%(r,m,p,' = 0' if pure else '') for r,m,p in L if m not in keep)+dfl+':'
    return n[:o+1]+b+n[o+1:]
def make(o):
    t=open(ct.path(o),encoding='utf-8',errors='surrogateescape',newline='').read(); cr='\r\n' in t; t=t.replace('\r\n','\n'); hit=False
    for g,L in G.items():
        d=g[:-11]
        if re.search(r'\b(class|struct)\s+'+d+r'\b',t):
            hit=True
            if not re.search(r'\b(class|struct)\s+'+g+r'\b[^;]*\{',t):       # the template stands alone: give it its base
                m=re.search(r'template\s*<[^>]*>\s*(class|struct)\s+'+d+r'\b',t)
                if not m: continue
                t=t[:m.start()]+'class '+g+' {\n};\n'+t[m.start():]; f=edit.find(t,d); h=t[f[0]:f[1]]
                if ':' not in h: t=t[:f[1]].rstrip()+' : public '+g+' '+t[f[1]:]
            t=body(t,d,L,False); t=body(t,g,L,True)
            m=re.search(r'^(template[^\n]*\n)?[^\n]*\b(class|struct)\s+'+g+r'\b[^;\n]*\{',t,re.M); t=t[:m.start()]+'class CPersistContext; class CStringParser; class CCharString;\n'+t[m.start():]
    if not hit: return dict(ok=False,text=None,why='no template class in the source',notes=[])
    z=clp.judge(o,t,'tpl'); ok=clp.good(z)
    return dict(ok=ok,text=t,why='' if ok else 'cl '+z['msg'][-200:]+' '+z['own']+' '+str({k:v for k,v in z['tabs'].items() if v!='right'})[:300],notes=['template'],cl=z,mode='template',crlf=cr)
if __name__=='__main__':
    L=sys.argv[1:] or sorted(o for o,z in F.EM.items() if any(v!='right' and 'CPersistContext_Transferable' in t for t,v in z.items()))
    for o in L:
        z=make(o); print(o,z['ok'],z['why'][:300])
        if z['ok'] or not __import__('os').path.exists(F.R+'fix2/'+o+'.pkl'): pickle.dump(z,open(F.R+'fix2/'+o+'.pkl','wb'))
