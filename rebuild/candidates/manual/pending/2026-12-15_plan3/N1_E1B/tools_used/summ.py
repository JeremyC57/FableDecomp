import json,glob,collections,sys
R=[json.loads(l) for f in sorted(glob.glob(sys.argv[1]+'/screen_*.tsv')) for l in open(f)]
c=collections.Counter()
def why(r):
    w=[]
    if not r.get('leafeq','').startswith('BYTES_EQ'): w.append('leaf:'+r.get('leafeq','?')[:12])
    m=r.get('map',[])
    if m==['RELOC_SHAPE']: w.append('relocshape')
    elif len(m)>2: w.append('map%d'%len(m))
    if r['parent_status']!='agree_pdb': w.append('parent:'+r['parent_status'])
    if r['parent_thin']=='y': w.append('parent_thin')
    if r['g_table']!='-': w.append('g_in_table')
    if r['old_self_binders']!='-': w.append('oldbinders')
    if r['head_n_spell']!='1': w.append('nspell'+r['head_n_spell'])
    if r.get('pk_nohome_stop'): w.append('nhstop')
    if r.get('pk_neq'): w.append('neq')
    return w
for r in R:
    w=why(r); r['why']=w
    for x in w: c[x]+=1
    if not w: c['CLEAN']+=1
print(len(R),dict(c))
mp=collections.Counter(len(r.get('map',[])) for r in R if r.get('map')!=['RELOC_SHAPE']); print('map sizes',sorted(mp.items()))
json.dump(R,open(sys.argv[1]+'/all.json','w'))
