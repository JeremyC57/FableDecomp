import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
from decor import parse
ent=CP.catalog(W)
def words(X):
    """(namespace/class path outer..inner template-base words, function word)"""
    m=re.match(r'\?(\?_?[0-9A-Z](?!\w)|\?_?[0-9A-Z]|\?\$\?\d|\?\$\w+|\w+)(@?)',X)
    if not m: return '',X   # C name
    f=m[1].replace('?$','')
    if f.startswith('?'): r=X[1+len(f):]
    else: r=X[m.end():]
    if '?$' in X[:3]:   # template function: skip args
        try:
            from decor import piece; r=X[piece(X,1):]
        except Exception: pass
    m=re.match(r'\?\$(\w+)@|(\w+)@',r); c=(m[1] or m[2]) if m and not r.startswith('@') else ''
    return c,f
def srctext(p,seen=None):
    """row text with the row sources it includes"""
    seen=seen if seen is not None else set()
    if p in seen or not os.path.exists(p): return ''
    seen.add(p); t=open(p,errors='replace').read()
    for q in re.findall(r'^[ \t]*#[ \t]*include[ \t]*"[^"\n]*?(src/compiled/[^"\n]+)"',t,re.M): t+='\n'+srctext(W+'/rebuild/'+q,seen)
    return t
if __name__=='__main__':
    R=tsv(T+'/tmp/decide.tsv'); E=entries(); k=C.Counter(); ex=C.defaultdict(list); thin=0
    for r in R:
        if r['dir']!='use': continue
        e=E[int(r['i'])]; c,f=words(e['X'])
        for a in e['callers']:
            t0=open(src(ent,a),errors='replace').read(); t=srctext(src(ent,a)); code=re.sub(r'//[^\n]*','',t)
            loc=bool(re.search(r'\b(class|struct)\s+%s\b[^;{>]*\{'%re.escape(c),code)) if c else None
            has=bool(re.search(r'\b%s\b'%re.escape(f),code)) if not f.startswith('?') else None
            kk=('cls_local' if loc else 'free' if loc is None else 'cls_elsewhere', 'fn_in_text' if has else 'special' if has is None else 'fn_not_in_text','thin' if t!=t0 else '')
            k[kk]+=1; ex[kk].append((a,e['X'][:90]))
    for x,v in k.most_common(): print(v,x,ex[x][:3])
