import sys,re,csv,collections
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
new=claims_of.newest(['/home/user/FableDecomp/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'])
held={k:v for k,v in new.items() if v[1] in 'AB' and v[4].strip()=='claimed'}
csv.field_size_limit(10**9)
for i in (2,3,5,6,7,4,1):
    f=f'/tmp/claude-0/s/912842151751/scratchpad/research/C{i}/EDITS.tsv'
    try: rows=list(csv.reader(open(f),delimiter='\t',quoting=csv.QUOTE_NONE))
    except OSError: print('C%d no EDITS yet'%i); continue
    n=0; items=collections.Counter()
    for r in rows[1:]:
        t=r[2] if len(r)>2 else ''
        ks=[claims_of.norm(x) for x in claims_of.ITEM.findall(t)]+['rebuild/include/'+x for x in re.findall(r'(?<![\w/])(?:engine|libpk|stlport)/[\w.]+\.h',t)]
        ks+= re.findall(r'_([0-9a-f]{8})(?:_test)?\.cpp',t)
        h=[k for k in set(ks) if k in held]
        if h: n+=1; [items.update([(k,held[k][1],held[k][5][:45])]) for k in h]
    print('C%d edits %d, on held items %d, distinct %d'%(i,len(rows)-1,n,len(items))); [print('    ',*k,c) for k,c in items.most_common(8)]
