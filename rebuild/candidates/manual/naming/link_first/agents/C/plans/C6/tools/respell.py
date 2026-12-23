"""respell.py : compile check of the simple name edits. Accepts when every function of the object is unchanged except that relocations (and symbols) old -> new. diffs_names/<addr>.diff, tmp/respell.tsv"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from probe import *
os.makedirs(ME+'/diffs_names',exist_ok=True)
tok=lambda s:re.split(r'[@?$]+',s)
def edit(t,o,n):
    if 'GetWorkspaceSize' in o: return re.sub(r'static long GetWorkspaceSize\(','static unsigned long __fastcall GetRequiredWorkspaceSize(',t).replace('CACompressor(GetWorkspaceSize())','CACompressor(GetRequiredWorkspaceSize())')
    if not re.match(r'\?+[0-9_A-Za-z]',o): return None
    a,b=tok(o),tok(n)
    if len(a)!=len(b): return None
    d=[(x,y) for x,y in zip(a,b) if x!=y]; fn=re.match(r'\?+([0-9_A-Za-z]\w*)',o)[1]; m=re.match(r'\?\?0(\w+)@@',o); fn=m[1] if m else fn
    if len(d)==1 and d[0][0][1:]==d[0][1][1:] and d[0][0][0] in 'AIQ' and len(d[0][0])>2:
        new={'A':'private:','I':'protected:','Q':'public:'}[d[0][1][0]]; old={'A':'private:','I':'protected:','Q':'public:'}[d[0][0][0]]
        m=re.search(r'(?m)^[ \t]*(?:virtual\s+|static\s+)?(?!return\b)[\w:]+[\w:<>*& ]*[\s*&]'+re.escape(fn)+r'\s*\([^;{}]*\)\s*(?:const\s*)?;[^\n]*\n',t) or re.search(r'(?m)^[ \t]*'+re.escape(fn)+r'\s*\(\s*\)\s*;[^\n]*\n',t)
        if m: return t[:m.start()]+new+'\n'+m[0]+old+'\n'+t[m.end():]
        return None
    if len(d)==1 and d[0] in(('V','U'),('U','V')):
        x=re.search(r'[@?$]'+'V'+r'\?\$(\w+)',o) ; w=[z for z in re.findall(r'V\?\$(\w+)',o) if 'U?$'+z in n]
        if not w: return None
        return re.sub(r'\bclass(\s+'+w[0]+r'\b)',r'struct\1',t)
    if len(d)==1 and re.fullmatch(r'0?\w+',d[0][0]):
        return re.sub(r'\b'+re.escape(d[0][0].lstrip('0'))+r'\b',d[0][1].lstrip('0'),t)
    return None
g=open(ME+'/tmp/respell.tsv','w'); seen=set()
mut='--mutate' in sys.argv
for l in open(ME+'/EDITS.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if q[1]!='auto_respell' or (q[2],q[3]) in seen: continue
    seen.add((q[2],q[3])); a=re.findall(r'(00[0-9a-f]{6})',q[2])[-1]; t=source(a); t2=edit(t,q[3],q[4])
    if not t2 or t2==t: g.write('\t'.join([a,q[3],q[4],'no simple text edit'])+'\n'); continue
    e=build(a,'try',src=t2,force=True); r='compile: '+(re.findall(r'error C\d+:[^\n]*',e) or [e[-80:]])[0].strip()[:120] if e else ''
    if not e:
        B=funcs(opath(a)); N=funcs(opath(a,'try')); mp=lambda s:s.replace(q[3],q[4] if not mut else q[4]+'x'); bad=[]
        for m,f in B.items():
            f.rel=[(x[0],x[1],mp(x[2]),x[3]) for x in f.rel]
            k=m if m in N else mp(m)
            if k not in N or verdict(N[k],f)!='EQ': bad.append(m)
        extra=[m for m in N if m not in B and m not in map(mp,B)]
        r='proven' if not bad and not extra else 'others change: '+' '.join((bad+extra)[:3])[:150]
        if r=='proven' and not mut:
            p='rebuild/src/compiled/'+CAT[a][0]; open(ME+'/diffs_names/%s.diff'%a,'w').write(''.join(x if x.endswith('\n') else x+'\n\\ No newline at end of file\n' for x in difflib.unified_diff(t.splitlines(True),t2.splitlines(True),'a/'+p,'b/'+p)))
    g.write('\t'.join([a,q[3],q[4],r])+'\n')
