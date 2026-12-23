"""side.py: which side of each pair is right -> work/side.json
 target = the name that every use shall have; side: use (callers change), row (the landed row takes the used name), B (account B's plan has the address or
 closes it), hash (the two names differ only by the per-file number of an anonymous namespace), shared (several rows have the row's name)"""
import json,glob,subprocess,sys,importlib.util
from kinds import *
sys.path.insert(0,W+'/tools/decomp_pipeline'); import naming_status as NS
def rows_b():
    r=set(); new={}
    for p in glob.glob(S+'/research/B_plans/lines/*.tsv'):
        for q in tsv(p):
            r.add(q[0].lower())
            if len(q)>4 and q[1]=='self' and q[4].startswith(('?','_','@')): new[q[0].lower()]=(q[4],os.path.basename(p)[:-4])
    for q in tsv(S+'/research/B_plans/FINISHED.tsv'):
        if q[5]: new.setdefault(q[0].lower(),(q[5],q[1]))
    return r,new
def canon_std(s):
    """an STLport instance spelled the way STLport spells it: containers with their allocator, algorithms as templates of namespace std"""
    if '@std@@' not in s: return False
    if re.search(r'\?\$(vector|list|deque|set|map|multimap|multiset|_Rb_tree|_List_base|_Vector_base|_Deque_base)@',s) and '?$allocator@' not in s: return False
    if 'U?$allocator' in s or 'U?$vector@' in s or 'U?$list@' in s or 'U?$map@' in s or 'U?$_List_base' in s: return False
    if NS.STANDIN.search(s): return False
    d=parse(s)
    if d['st']=='free': return s.startswith('??$')
    return bool(re.search(r'@(vector|list|deque|set|map|multimap|multiset|_Rb_tree|_List_base|_Vector_base|_Deque_base|pair|_Rb_global|_Rb_tree_base_iterator|_Rb_tree_iterator|_List_iterator|_List_iterator_base|_Deque_iterator|_Deque_iterator_base|allocator|basic_string)@',s.replace('?$','@')))
def score(s,r):
    # STLport instances: retail links STLport, the PDBs are Dinkumware builds, so a PDB name is no better than the STLport form (EXTRA_RULES 712)
    if canon_std(s): return 3
    if r=='pdb': return 4 if '@std@@' not in s else 2.9
    if r=='descriptive': return 2
    if s.startswith(('??_G','??_E','??1','??0','??4')) and r!='standin': return 2.5
    return 0 if r=='standin' else 1
nohash=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
if __name__=='__main__':
    db=json.load(open(ME+'/work/db.json')); br,bn=rows_b(); rec=json.load(open(ME+'/work/rec.json'))
    by=collections.defaultdict(list)
    for i,o in enumerate(db): by[o['a']].append(i)
    out=[None]*len(db)
    for a,L in by.items():
        row=db[L[0]]['row']; rp=db[L[0]]['rp']; sp=score(row,rp); tgt=row; why='the landed name stands'
        if a in bn: tgt=bn[a][0]; why='B settles it ('+bn[a][1]+')'
        else:
            c=[]
            for i in L:
                o=db[i]; s=score(o['x'],o['rx'])
                if s>max(sp,2) and not (s==2.5 and row.startswith('??')): c.append((s,len(o['users'])+len(o['defs']),o['x']))
            if c:
                top=max(x[0] for x in c); t=sorted({nohash(x[2]) for x in c if x[0]==top})
                # a destructor of a derived class that only stands for its base is no name of the base's function
                if len(t)==1: tgt=[x[2] for x in c if x[0]==top][0]; why={4:'only the used name is in a PDB name set',2.9:'only the used name is in a PDB name set (type of namespace std in it)',3:'only the used name is an STLport instance',2.5:'compiler function; the row has a helper name'}[top]
                else:
                    pn=(rec.get(a,{}) or {}).get('pdb_spelling','')
                    if pn in t: tgt=pn; why='tracker: PDB spelling, several used names have one'
                    else: why='several used names are proven: '+str(len(t))+'; '; tgt=None
        for i in L:
            o=db[i]; s='use'
            if tgt is None: s='open_multi'
            elif nohash(o['x'])==nohash(o['row']) : s='hash'
            elif o['shared']>1 and tgt==row: s='shared'
            elif a in bn and nohash(o['x'])==nohash(tgt): s='B'
            elif tgt!=row and nohash(o['x'])==nohash(tgt): s='row'
            elif not a: s='open_noaddr'
            out[i]=dict(side=s,target=tgt or '',why=why,rowchg=(tgt is not None and tgt!=row),b=a in bn)
    json.dump(out,open(ME+'/work/side.json','w'))
    print(collections.Counter(x['side'] for x in out)); print(collections.Counter(x['why'][:45] for x in out).most_common())
    ub=sum(1 for o,x in zip(db,out) if x['side']=='use' and set(o['users']+list(o['defs']))<=br); print('use side, all user rows in B lines',ub, 'some',sum(1 for o,x in zip(db,out) if x['side']=='use' and set(o['users']+list(o['defs']))&br))
    print('row side with other row in B',sum(1 for o,x in zip(db,out) if x['side']=='row' and o['a'] in br))
    print('row addresses to change',len({o['a'] for o,x in zip(db,out) if x['side']=='row'}))
