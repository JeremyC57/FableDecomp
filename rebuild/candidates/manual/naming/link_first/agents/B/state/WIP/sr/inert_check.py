"""inert_check.py : with every opt-in that is new in the merged headers undefined, is each changed header the same code as before? Comments and blank lines are ignored.
New opt-in = a FABLE_* macro tested in the merged tree and named nowhere in the landed include / src / tests trees."""
import re,os,subprocess
S='/opt/fable_lane'; B=S+'/wt_coord/rebuild/include/'; M=S+'/sr/merge/x/rebuild/include/'
def strip(t):
    t=re.sub(r'\\\n',' ',t.replace('\r','')); return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*',lambda m:m[0] if m[0][0] in '"\'' else ' ',t,flags=re.S)
ch=[os.path.relpath(os.path.join(d,f),M) for d,_,F in os.walk(M) for f in F]; ch=[f for f in ch if not os.path.exists(B+f) or open(B+f,'rb').read()!=open(M+f,'rb').read()]
names=set()
for f in ch: names|=set(re.findall(r'\bFABLE_\w+',strip(open(M+f,encoding='utf-8',errors='replace').read())))
old=set()
for f in ch:
    if os.path.exists(B+f): old|=set(re.findall(r'\bFABLE_\w+',open(B+f,encoding='utf-8',errors='replace').read()))
cand=names-old; open(S+'/sr/merge/cand.txt','w').write('\n'.join(cand)+'\n')
hit=set(subprocess.run(['grep','-rhowF','-f',S+'/sr/merge/cand.txt',B,S+'/wt_coord/rebuild/src',S+'/wt_coord/rebuild/tests'],capture_output=True,text=True,errors='replace').stdout.split())
new=cand-hit; print('changed',len(ch),'candidate names',len(cand),'already used elsewhere in landed code',sorted(x for x in hit if not x.endswith('_H')))
def norm(t):
    out=[]; st=[]   # st: [live before, state] state: None = kept conditional, else ('n',taken)
    for l in strip(t).split('\n'):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l); live=all(x[1] for x in st)
        if not m:
            if live and l.strip(): out.append(' '.join(l.split()))
            continue
        k,e=m[1],m[2].strip()
        def ev(k,e):   # -> True / False / simplified text
            if k in('ifdef','ifndef'): return (k=='ifndef') if e in new else f'{k} {e}'
            for n in new: e=re.sub(r'defined\s*\(?\s*%s\b\s*\)?'%n,'@0',e)
            if '@0' not in e: return 'if '+' '.join(e.split())
            p=e
            for _ in range(9): p=re.sub(r'!\s*@0','@1',p); p=re.sub(r'\(\s*@([01])\s*\)',r'@\1',p); p=re.sub(r'\|\|\s*@0|@0\s*\|\|','',p); p=re.sub(r'&&\s*@1|@1\s*&&','',p); p=re.sub(r'@0\s*&&\s*(!?\s*defined\s*\(\w+\)|\w+)|(!?\s*defined\s*\(\w+\)|\w+)\s*&&\s*@0','@0',p)
            p=' '.join(p.split()); p=re.sub(r'\(\s*(defined\s*\(\w+\))\s*\)',r'\1',p); p=re.sub(r'^\((defined\(\w+\))\)',r'\1',p)
            return True if p=='@1' else False if p=='@0' else 'if '+p
        if k in('if','ifdef','ifndef'):
            v=ev(k,e)
            if v is True or v is False: st.append(['n',v,v])
            else:
                if live: out.append('#'+v)
                st.append(['k',True,None])
        elif k=='elif':
            t0=st[-1]
            if t0[0]=='n':
                if t0[2]: t0[1]=False
                else:
                    v=ev('if',e)
                    if v is True or v is False: t0[1]=v; t0[2]=v
                    else: st[-1]=['k',True,None]; (out.append('#'+v) if all(x[1] for x in st[:-1]) else 0)
            else:
                v=ev('if',e)
                if v is False: t0[1]=False
                else:
                    t0[1]=True; (out.append('#el'+str(v)) if all(x[1] for x in st) else 0)
        elif k=='else':
            t0=st[-1]
            if t0[0]=='n': t0[1]=not t0[2]
            else: t0[1]=True; (out.append('#else') if all(x[1] for x in st) else 0)
        else:
            t0=st.pop()
            if t0[0]=='k' and all(x[1] for x in st): out.append('#endif')
    return ' '.join(re.sub(r'^#ifdef (\w+)$',r'#if defined(\1)',x) for x in out).replace(' ','')
bad=0; nw=0
for f in sorted(ch):
    if not os.path.exists(B+f): nw+=1; continue
    a,b=(norm(open(r+f,encoding='utf-8',errors='replace').read()) for r in (B,M))
    if a!=b:
        bad+=1; i=next((i for i,(x,y) in enumerate(zip(a,b)) if x!=y),min(len(a),len(b))); print('DIFFERS',f,'\n   old',a[max(0,i-50):i+110],'\n   new',b[max(0,i-50):i+110])
print('new headers',nw,'| existing headers',len(ch)-nw,'| not inert',bad)
