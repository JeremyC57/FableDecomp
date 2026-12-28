"""wdata.py: the wrong-copy answers, one decision per row. load() -> WR {row: dict}, SRC {source file: dict(path, origin, rows)}, DIFF [(file, what)]"""
from conf import *
def lst(x):
    if not x:return []
    return x if isinstance(x,list) else [x]
RANK={'cured':0,'flag-only':0,'cured-by-host':1,'cured-by-names':2,'not-wrong':3,'partly':4,'pair':5,'open':6}
LOOK=lambda b:bool(re.match(r'S\d|R\d|FIX',b))          # second looks and repairs
NEWTHIN={}
def load():
    SX,_=index();T=thin();H=hosts();A=C.OrderedDict();DIFF=[]
    for g,dr in W_SRC:
        for f in sorted(glob.glob(g)):
            for d in jl(f):
                r=d.get('row','')
                if not re.fullmatch('[0-9a-f]{8}',r):print('  no row in',f,str(d)[:80]);continue
                d['b']=os.path.basename(f)[:-6];d['dir']=dr
                if r in A:                                                          # DECISIONS.md 41: the better proved answer wins; between equal ones the later look, then the later file
                    o=A[r];new=(d['b'].startswith('FIX'),-RANK.get(d['kind'],4),LOOK(d['b']))>=(o['b'].startswith('FIX'),-RANK.get(o['kind'],4),LOOK(o['b']))
                    DIFF.append((r,'answered twice: %s (%s), %s (%s); used: %s'%(o['b'],o['kind'],d['b'],d['kind'],(d if new else o)['b'])))
                    if not new:continue
                A[r]=d
    for r,x in DECIDED.items():
        if r in A and not A[r]['b'].startswith('FIX') or r not in A and 'b' in x:A[r]={**A.get(r,{'row':r}),**x}
    BAD={}
    for g in OWNLOG:
        for f in sorted(glob.glob(g)):
            for l in open(f,errors='replace'):
                m=re.match(r'([0-9a-f]{8}) (BAD|NOHOME)\b(.*)',l)
                if m:BAD.setdefault((m[1],m[2]),[]).append(m[3].strip())
    M={}
    for m in MECH:
        if os.path.exists(m+'result.jsonl'):
            for d in jl(m+'result.jsonl'):
                d['dir']=m
                if d['row'] not in M or d['after']<M[d['row']]['after']:M[d['row']]=d
    n0=C.Counter();
    for l in open(W_ALL):n0[l.split('\t')[0]]+=1
    batch={}
    for f in glob.glob(W_IN+'*.tsv'):
        for l in open(f):batch.setdefault(l.split('\t')[0],os.path.basename(f)[:-4])
    WR={};cand=C.defaultdict(list)                                                  # source file -> [(priority, path, origin, row)]
    def own(d):
        """draft of the row's own source"""
        if not d.get('draft'):return None
        n=os.path.basename(d['draft'])
        for p in(d['dir']+'mended/'+n,d['draft'] if d['draft'].startswith('/') else '',d['dir']+n,*[q+n for q in FALLBACK_DRAFTS]):
            if p and os.path.isfile(p):return p
    def hostdraft(h,d):
        """draft of a host: the copy in the overlay the thin rows were tested with, else owner_HOST.cpp, else the host's own draft"""
        o=[]
        for d1 in lst(d.get('inc')):
            q=(d1 if d1.startswith('/') else d['dir']+os.path.basename(d1.rstrip('/'))).rstrip('/')
            q=q[:-len('/include')] if q.endswith('/include') else q+'/tu'
            o+=[p for p in glob.glob(q+'/src/compiled/*/*/*_%s.cpp'%h)]
        o+=[p for p in(d['dir']+'mended/%s.cpp'%h,d['dir']+'owner_%s.cpp'%h) if os.path.isfile(p)]
        return o[0] if o else None
    for r in sorted(set(n0)|set(A)):
        d=A.get(r);w=dict(row=r,n=n0.get(r,0),kind=None,later=None,flags=None,host=None,eff=1,grp='-',needs=[],hdr=[],names=[],src=SX.get(r),how=None,by='agent',cure='');WR[r]=w
        if not w['src']:w['later']='no source in the tree';continue
        if r in KITCURE:w['later']='done by %s: the text of that kit has the right copies'%KITCURE[r];continue
        if d and (r,'BAD') in BAD and not d['b'].startswith('FIX'):w['later']='open: owncheck.py: a wrong call target in the draft, being mended: '+BAD[r,'BAD'][0][:200];w['kind']='open';continue
        w['nohome']=[] if d and d['b'].startswith('FIX') else BAD.get((r,'NOHOME'),[])
        if d:
            w.update(kind=d['kind'],eff=int(d.get('effort') or 2),grp=d.get('grp') or '-',cure=str(d.get('cure','')),b=d['b'],left=str(d.get('left','')))
            w['hdr']=lst(d.get('hdr'));w['needs']=[x for q in lst(d.get('needs')) for x in re.findall(r'(?<![0-9A-Za-z])([0-9a-f]{8})(?![0-9A-Za-z])',str(q))];w['ask']=[str(q) for q in lst(d.get('needs')) if len(re.sub(r'(0x)?[0-9a-fA-F]{8}|\W|_','',str(q)))>8];w['names']=[x for q in lst(d.get('names')) for x in re.findall('[0-9a-f]{8}',str(q))]
            if d.get('flags') is not None:w['flags']=str(d['flags']).strip()                  # '' = no flags at all: check.py proves the row that way
            k=d['kind']
            if k in('open','pair','not-wrong'):w['later']={'open':'open: ','pair':'pair: ','not-wrong':'not wrong: '}[k]+str(d.get('left') or d.get('cure') or '')[:200];continue
            if r in T and not(d['b'].startswith('FIX') and k=='cured' and own(d)):   # a thin row is never changed: its host is (a repair with an own draft takes the row out of its host)
                h=str(d.get('host') or T[r][0]).lower();w['host']=h;p=hostdraft(h,d)
                if not p and h in A and own(A[h]) and A[h]['kind'] not in('open','pair'):p=own(A[h])
                if p and SX.get(h):cand[SX[h]].append((2,p,'host draft '+d['b'],r));w['files']=[SX[h]]
                elif k in('cured','cured-by-host','partly'):w['later']='the draft of its host %s is missing'%h;continue
                else:w['files']=[SX[h]] if SX.get(h) else [];w['how']=w['cure']
                if SX.get(h) and T.get(h):DIFF.append((h,'host is a thin row itself'))
                continue
            p=own(d);w['files']=[w['src']]
            if k=='cured-by-host':                                                  # not in THIN_HOSTS but answered as one
                h=str(d.get('host')).lower();w['host']=h;p=hostdraft(h,d)
                if p and SX.get(h):cand[SX[h]].append((2,p,'host draft '+d['b'],r));w['files']=[SX[h]]
                else:w['later']='the draft of its host %s is missing'%h
                continue
            if p:cand[w['src']].append((0 if '/mended/' in p else 1,p,('mended ' if '/mended/' in p else 'draft ')+d['b'],r))
            elif k=='flag-only':pass
            elif k in('cured','cured-by-names','partly'):w['later']='draft missing: '+str(d.get('draft'))
            else:w['how']=w['cure']                                                   # wrong-name / home-wrong without a text
            continue
        m=M.get(r)
        if m and m['steps'] and (m['after']==0 or m['after']<m['before'] and all(x[0] in PAIR for x in m['left'])):
            if r in T:w['later']='thin row in the script run';continue
            w.update(kind='scripted' if m['after']==0 else 'scripted, partly',by='script',grp=re.sub(r'0[0-9a-f]{7}','',m['steps'][0])[:40],files=[w['src']],cure=' ; '.join(m['steps']),b='mech')
            if m['flags'] is not None:w['flags']=m['flags']
            cand[w['src']].append((3,m['dir']+r+'.cpp','script',r));continue
        if m and m['left'] and all(x[0] in PAIR for x in m['left']):w['later']='pair: only copies of cookbook 15 are left, nothing to cure'
        elif m:w['later']='PENDING: the script does not cure it, no answer of an agent yet (batch %s)'%batch.get(r,'-')
        elif r in batch:w['later']='PENDING: batch %s not answered yet'%batch[r]
        elif all(l in PAIR for l in homes().get(r,())):w['later']='pair: only copies of cookbook 15'
        else:w['later']='PENDING: not tried yet (machine 2 or not given out)'
    for r in A:
        if (r,'BAD') in BAD and not A[r]['b'].startswith('FIX'):cand.pop(WR[r]['src'],None)
    SRC={}
    for f,v in cand.items():
        v.sort(key=lambda x:x[0]);tx={}
        for q in v:tx.setdefault(rd(q[1]),[]).append(q)
        p=v[0];SRC[f]=dict(path=p[1],origin=p[2],rows=sorted({q[3] for q in v}))
        if len(tx)>1:DIFF.append((f,'%d different drafts: %s; used: %s'%(len(tx),' | '.join(','.join(sorted({q[1].replace(CP,'') for q in x})) for x in tx.values()),p[1].replace(CP,''))))
    # drafts that turn their row into a thin row (#include of another row's source): the host's draft must come before or together
    NEWTHIN.clear()
    for f,v in SRC.items():
        for h in re.findall(r'^\s*#\s*include\s+"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',rd(v['path']),re.M):
            a=fa(f)
            if h==a or h in T.get(a,()):continue
            NEWTHIN[a]=h
            for r in v['rows']:
                w=WR[r];x=WR.get(h);hd=[p for g,dr in W_SRC for p in(dr+'mended/%s.cpp'%h,dr+h+'.cpp') if os.path.isfile(p)]
                if x and x['later'] and hd and SX.get(h) not in SRC:w['later']='PENDING: its draft stands on the changed host %s, which has a draft (%s) but no answer yet'%(h,os.path.relpath(hd[0],CP))
                elif x and not x['later'] and h not in w['needs']:w['needs'].append(h)
    for f in [f for f,v in SRC.items() if all(WR[r]['later'] for r in v['rows'])]:del SRC[f]
    return WR,SRC,DIFF
@functools.lru_cache(None)
def homes():
    h=C.defaultdict(set)
    for l in open(W_ALL):
        q=l.split('\t');h[q[0]].add(q[1])
    return h
def newflags(r,f):
    """catalog line for changed flags: (row, field, old, new) or None"""
    old=flagsnow().get(r,{}).get('CompilerFlags') or '-';b='/O2 /Oy /W3';x=[q for q in f.split() if q not in('/O2','/Oy','/W3','none')];new=(b+' '+' '.join(x)).strip() if x else b if old!='-' else '-'
    return None if new==old or [q for q in old.split() if q not in('/O2','/Oy','/W3','-','none')]==x else (r,'CompilerFlags',old,new)
if __name__=='__main__':
    WR,SRC,DIFF=load();print(len(WR),'rows',C.Counter((w['kind'] if not w['later'] else 'LATER '+w['later'].split(':')[0]) for w in WR.values()));print(len(SRC),'sources with a draft',C.Counter(v['origin'].split()[0] for v in SRC.values()))
    for x in DIFF:print(' ',x)
    print([ (r,w['later']) for r,w in WR.items() if w['later'] and 'missing' in w['later']])
    for r,w in WR.items():
        if w['how'] and not w['later']:print(r,w['kind'],w['how'][:300],w['files'])
    print([newflags(r,w['flags']) for r,w in WR.items() if w['flags'] and not w['later']][:6])
