"""hneed.py: which wanted members have a shared header that does not declare them -> need.pkl {symbol: (header, switch)} and the headers with one switch per member (off by default) in t/hdr"""
from onename import *
from onename2 import isns,htext,comps,alltypes,tparams
T_=pickle.load(open(HERE+'todo.pkl','rb')); GR=pickle.load(open(HERE+('gr_all.pkl' if os.path.exists(HERE+'gr_all.pkl') else 'gr_l1.pkl'),'rb')); W_=sorted({q[3] for q in T_ if GR.get(q[1],(0,))[0] not in(1,2)}); dem.load(W_)
def conds(t,p):
    """switches that must be on for place p of a header"""
    st=[]; o=[]
    for z in re.finditer(r'(?m)^[ \t]*#[ \t]*(ifdef|ifndef|if|else|elif|endif|error)\b([^\n]*)',mask(t)):
        if z.start()>p: break
        k,x=z[1],z[2].strip()
        if k in('ifdef','ifndef','if'): st.append([k,x,False])
        elif k in('else','elif') and st: st[-1][2]=True
        elif k=='endif' and st: st.pop()
        elif k=='error' and st and st[-1][0]=='ifndef' and not st[-1][2]: o.append(st[-1][1].split()[0])
    for k,x,e in st:
        if not e and k=='ifdef' or e and k=='ifndef': o.append(x.split()[0])
        elif not e and k=='if': o+=re.findall(r'defined\s*\(?\s*(\w+)',x)[:1]
    return [x for x in dict.fromkeys(o) if x.startswith('FABLE_')]
shutil.rmtree(HERE+'t/hdr',ignore_errors=True); H={}; N={}; c=collections.Counter()
for w in W_:
    n=dem.split(w)
    if not n or n['data'] or not n['acc'] or '<' in ''.join(n['q'][:-1]) or n['args'] is None: continue
    nc=n['q'][:-1]; nm=n['q'][-1]
    if len(nc)>1 and isns(nc[0]): cand=['_'.join(nc[:2]),nc[1]]
    else: cand=[nc[0]]
    f=[('%s/%s.h'%(d,x)) for x in cand for d in('engine','libpk') if htext('%s/%s.h'%(d,x))[0]]
    if not f: c['no header']+=1; continue
    h=f[0]; t=H.get(h) or htext(h)[1]; cc=[q for q in classes(t) if q[0]==nc[-1]]
    if not cc: c['class not in its header']+=1; continue
    b=cc[-1] if len(cc)==1 else max(cc,key=lambda q:q[4]-q[3]); body=mask(t)[b[3]:b[4]]
    seen_=bool(re.search(r'(?<![\w])%s\s*\('%re.escape(base(nm)),body)) and nm!=nc[-1]; wrap=[]
    if seen_:
        for d in decls(t,base(nm),nc[-1]):
            x_=t[d[0]:d[4]]; l0=mask(t).rfind('\n',0,d[0])+1; l1=t.find('\n',d[4])
            if 'virtual' in x_ or mask(t)[d[4]-1]!=';' or mask(t)[l0:d[0]].strip() or mask(t)[d[4]:l1].strip(): wrap=None; break
            if len(tsplit(mask(t)[d[2]+1:d[3]]))==(0 if n['args']==['void'] else len(n['args'])): wrap.append((l0,l1+1))
        if wrap is None: c['declared, virtual or shares a line']+=1; continue
    if '(' in ''.join(n['args'])+n['ret'] or '`' in ''.join(n['args'])+n['ret']+nm or '<' in nm: c['not by script']+=1; continue
    sw='FABLE_RETAIL_%s_%s_ONE'%('_'.join(nc).upper(),re.sub(r'\W','D',nm).upper()); k=2
    while sw in t: sw=re.sub(r'\d*$','',sw)+str(k); k+=1
    args=[] if n['args']==['void'] else n['args']
    dc='%s%s %s(%s)%s;'%(n['st'],cpp(n['ret']),nm,', '.join(cpp(x) for x in args),' const' if 'const' in n['const'] else '')
    fw=[]; ok=True
    for kk,q in alltypes(n['ret']+' '+' '.join(args)):
        C=comps(q)
        if '`' in q: ok=False; continue
        if not all(isns(x) for x,_ in C[:-1]) or kk=='enum':
            if not re.search(r'\b(class|struct|enum)\s+%s\b'%C[-1][0],mask(t)): ok=False
            continue
        d='%s %s;'%(kk,C[-1][0]) if C[-1][1] is None else 'template <%s> %s %s;'%(tparams(C[-1][1]),kk,C[-1][0])
        if C[-1][0]==nc[-1] and len(C)==1: continue
        for x,_ in reversed(C[:-1]): d='namespace %s { %s }'%(x,d)
        fw.append(d)
    if not ok: c['type has to be declared by hand']+=1; continue
    n0=len(t)
    for l0,l1 in sorted(wrap,reverse=True): t=t[:l0]+'#ifndef %s\n'%sw+t[l0:l1]+'#endif\n'+t[l1:]
    cc=[q for q in classes(t) if q[0]==nc[-1] and not cls_at(t,q[2])] or [q for q in classes(t) if q[0]==nc[-1]]; b=cc[0]
    # forward declarations before the outermost item
    import onename3
    s0,ns=onename3.item(t,b[2]+1); 
    x=t
    for q in reversed(cc): x=x[:q[4]].rstrip()+'\n#ifdef %s\n%s:\n    %s\n#endif\n'%(sw,n['acc'],dc.strip())+x[q[4]:]
    if fw:
        z=re.search(r'(?m)^[ \t]*(class|struct|namespace|enum|template|typedef|#[ \t]*include)\b',mask(x)); i=z.start() if z else s0
        x=x[:i]+'#ifdef %s\n%s\n#endif\n'%(sw,'\n'.join(dict.fromkeys(fw)))+x[i:]
    H[h]=x; N[w]=(h,sw,seen_,conds(t,cc[0][2])); c['other form stands: replaced under a switch' if seen_ else 'added']+=1
NT={}
for w in sorted({q[3] for q in T_}):
    for kk,q in alltypes(dem.dem(w)):
        C=comps(q)
        if len(C)<2 or kk=='enum' or '`' in q or q in NT or any(x[1] for x in C) or isns(C[-2][0]): continue
        ou=[x for x,_ in C[:-1]]; cand=['_'.join(ou[:2]),ou[-1]] if isns(ou[0]) else [ou[0]]
        f=[('%s/%s.h'%(d,x)) for x in cand for d in('engine','libpk') if htext('%s/%s.h'%(d,x))[0]]
        if not f: continue
        h=f[0]; t=H.get(h) or htext(h)[1]; cc=[z for z in classes(t) if z[0]==ou[-1]]
        if not cc: c['nested: outer class not in its header']+=1; continue
        sw='FABLE_RETAIL_%s_%s_ONE'%('_'.join(ou).upper(),C[-1][0].upper()); defs=conds(t,cc[0][2]); x=t
        for z in reversed(cc): x=x[:z[4]].rstrip()+'\n#ifdef %s\npublic:\n    %s %s;\n#endif\n'%(sw,kk,C[-1][0])+x[z[4]:]
        H[h]=x; NT[q]=(h,sw,defs); c['nested type']+=1
pickle.dump(NT,open(HERE+'needt.pkl','wb'))
for h,x in H.items():
    p=HERE+'t/hdr/rebuild/include/'+h; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(x)
pickle.dump(N,open(HERE+'need.pkl','wb')); print(c,'headers',len(H))
