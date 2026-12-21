import sys,os,re,pickle,collections,subprocess,json
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import coff
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
ent,rec,rev=pickle.load(open(S+'/fz2/work/idx.pkl','rb'))
op=[l.rstrip('\n').split('\t') for l in open(S+'/fz2/work/open37.tsv')]
exe=coff.Exe(S+'/dl/game/Fable The Lost Chapters/Fable.exe')
OBJ=S+'/fz2/probe/obj/'
_o={}
PAR={}
for l in open(S+'/fz2/probe/rows.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1]=='thin': PAR[q[0]]=q[4].split(',')[0]
def obj(a):
    a=PAR.get(a,a)
    if a not in _o:
        p=OBJ+a+'.obj'
        _o[a]=coff.Obj(p) if os.path.exists(p) else None
    return _o[a]
def srctext(a):
    try: return open(S+'/fz2/tree/rebuild/src/compiled/'+rec[a]['src'],errors='replace').read()
    except Exception: return ''
def strip(t):
    t=re.sub(r'//[^\n]*','',t); t=re.sub(r'/\*.*?\*/','',t,flags=re.S); return t
def names_of(sym):
    """scope identifiers of a decorated name (outermost class etc.), crude"""
    m=re.match(r'^\?\??(?:\$)?([A-Za-z_0-9]+)',sym)
    ids=re.findall(r'[A-Za-z_]\w*',sym.split('@@')[0])
    return ids
def local_decl(a,sym):
    """is the spelling's own scope declared in the row text (row-local model / extern) rather than a header?"""
    t=strip(srctext(a))
    ids=names_of(sym)
    if not ids: return '?'
    if '@std@@' in sym or sym.startswith('??$') and 'std@@' in sym:
        return 'local' if re.search(r'\bnamespace\s+std\b',t) else 'header'
    # class scope: second id for members ?m@C@@ ; for free ?f@@Y
    m=re.match(r'^\?\?[0-9A-Z_]\w?\??\$?([A-Za-z_]\w*)',sym) or None
    parts=sym.split('@@')[0].lstrip('?').split('@')
    free = re.match(r'^\?[A-Za-z_]\w*@@Y',sym) is not None
    if free:
        fn=parts[0]
        return 'local' if re.search(r'\b'+re.escape(fn)+r'\s*\(',t) and re.search(r'(?m)^[^\n=]*\b'+re.escape(fn)+r'\s*\([^;{]*\)\s*;',t) else 'header'
    cls=[p for p in parts if p and not p.startswith('$')]
    c=cls[-1] if cls else ''
    c=re.sub(r'^\?\$','',c)
    cands=[re.sub(r'^\?*\$?','',p) for p in parts[1:]] or [re.sub(r'^\?*\$?_?[0-9A-Z]?','',parts[0])]
    for c in cands:
        c=re.match(r'[A-Za-z_]\w*',c)
        if c and re.search(r'\b(?:class|struct)\s+'+re.escape(c.group(0))+r'\b[^;{]*\{',t): return 'local'
    return 'header'
out=[]
for a,g,tags,st,sym in op:
    if not st.startswith('split'): continue
    r=rec.get(a); bs=rev.get(a,[])
    binders=sorted(set(b for b,s in bs))
    if len(binders)>20: out.append(dict(addr=a,g=g,st=st,skip='many_binders',nb=len(binders))); continue
    to=obj(a)
    selfsym=r['self']; sf=to.func(selfsym) if to else None
    if not sf:
        out.append(dict(addr=a,g=g,st=st,skip='no_self_obj',self=selfsym,nb=len(binders))); continue
    n=len(sf[1]); ret=exe.read(int(a,16),n)
    d=dict(addr=a,g=g,st=st,tags=tags,thin=(a in PAR),self=selfsym,self_sel=sf[0],size=n,self_local=local_decl(a,selfsym),grade=r['grade'],nb=len(binders),b=[])
    spell=collections.Counter(s for b,s in bs)
    d['spellings']=dict(spell)
    for b,s in sorted(set(bs)):
        bo=obj(b)
        e=dict(b=b,sym=s,same=(s==selfsym))
        if not bo: e['k']='noobj'
        else:
            f=bo.func(s)
            if f is None:
                e['k']='undef' if s in bo.undef else 'absent'
            else:
                sel,raw,rels=f
                e['k']='strong' if sel in (0,1) else 'pickany'
                e['n']=len(raw)
                e['ident']= (len(raw)==n and coff.mask(raw,rels)==coff.mask(ret,rels))
                if e['ident']:
                    # reloc target names equal to self's own?
                    e['relsame']= [x[2] for x in rels]==[x[2] if x[2]!=selfsym else s for x in sf[2]]
            e['decl']=local_decl(b,s)
        d['b'].append(e)
    out.append(d)
json.dump(out,open(S+'/fz2/work/binders.json','w'))
print(len(out))
