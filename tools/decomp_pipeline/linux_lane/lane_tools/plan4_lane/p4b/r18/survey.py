import re,sys,os,collections
sys.path.insert(0,'tools/decomp_pipeline'); import msvc_demangle as D
rows=[l.rstrip('\n').split('\t') for l in open('../p4b/r17/c6_uc.tsv')]
c=collections.Counter()
for f in rows:
    a=f[0]; tgt=f[12]; src='rebuild/src/compiled/'+f[10]
    t=open(src,encoding='utf-8',errors='replace').read()
    mm=re.search(r'^// Leaf:\s*(\S+)',t,re.M); lf=mm.group(1) if mm else 'NOLEAF'
    try: dm=D.demangle(tgt)
    except Exception as e: dm='?'+str(e)
    m=re.match(r'\?\?\$__uninitialized_copy@(.*?)@std@@YI',tgt)
    tag='true' if '__true_type' in tgt else 'false'
    # T = first template arg pointee
    targs=m.group(1) if m else '?'
    mt=re.match(r'P[AB]([UV])(.+?)@@',targs)
    T=None; kind='?'
    if mt: kind=mt.group(2); kind=mt.group(1); T=mt.group(2)
    tparts=T.split('@') if T else []
    qual='::'.join(reversed([p for p in tparts if p])) if T and not T.startswith('?$') else (T or targs)
    hdr=''
    if T and not T.startswith('?$'):
        top=[p for p in tparts if p][-1]
        if os.path.exists('rebuild/include/engine/%s.h'%top): hdr='engine/%s.h'%top
    ok = lf==tgt
    ph = bool(re.search(r'SElement|Unproven',t))
    fl=''
    print('\t'.join([a,'ok' if ok else 'bad',tag,kind,qual[:60],hdr,'ph' if ph else '',str(len(t)),f[11]]))
