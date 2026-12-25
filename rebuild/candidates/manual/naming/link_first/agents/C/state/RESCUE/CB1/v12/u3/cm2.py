import re,sys,textwrap,os
sys.path.insert(0,os.environ['L']+'/v12/u3'); from cm import items,F,D
DR=re.compile(r'stand-in|modelled|header debt|flattened|flat |declared here|Plan phase|generated|[Nn]o (?:header|engine header|shared header|generated)|local (?:C[A-Z]|model|class|struct|view|std)|Dinkumware|polymorphic|\bmodels?\b|PAVCPlayerGui|EEventType|v0\d|novtable|placeholder|PDB layout|descriptive|NF\d+|declarations? only|this row',re.I)
WK=re.compile(r'header|landed as|local|was |VC6|namespace|namespace-less|shared|engine/|class ',re.I)
def split(s): return re.split(r'(?<=[a-z0-9\)`\'"\]])\. (?=[A-Z`(?0])',s)
def build(a,log=None):
    out=[]
    for it in items(a):
        if it[0].startswith('// Leaf') or it[0].startswith('// Flags'): 
            if it[0].startswith('// Flags'): out.append(it[0])
            continue
        s=' '.join(re.sub(r'^//\s*','',x).strip() for x in it); s=re.sub(r'\s+',' ',s)
        if it[0].startswith('// Retail-asm'): out+=it; continue
        parts=split(s); keep=[]; m=re.match(r'^([A-Z][\w /-]{1,40}(?: \([^)]*\))?: )',s); lab=m.group(1) if m else ''
        for p in parts:
            if DR.search(p):
                cl=re.split(r'(; | -- |, so (?=the |`))',p); k2=[]; 
                for i in range(0,len(cl),2):
                    if not DR.search(cl[i]) and (i==0 or k2): k2.append((cl[i-1] if i else '')+cl[i])
                    elif i==0: break
                p2=''.join(k2)
                if p2.count('(')!=p2.count(')') or len(p2)<40: p2=''
                if p2: keep.append(p2)
                if log is not None: log.append('DROP '+p[:330])
            else:
                keep.append(p)
                if log is not None and WK.search(p): log.append('weak '+p[:260])
        if not keep: continue
        k='. '.join(x.rstrip('.') for x in keep)+'.'
        if lab and not k.startswith(lab): k=lab+k
        w=textwrap.wrap(k,150,break_long_words=False,break_on_hyphens=False); out+=['// '+w[0]]+['//   '+x for x in w[1:]]
    return out
if __name__=='__main__':
    for a in sys.argv[1:]:
        if a not in F: continue
        lg=[]; build(a,lg); print('=====',a); print('\n'.join(lg))
