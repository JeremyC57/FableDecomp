import os,sys,csv,collections as C
S=os.environ['S'];sys.path.insert(0,S+'/names'); import copies as K
O=S+'/lanes/LK2/out4/'; D=S+'/wt_coord/rebuild/candidates/manual/naming/link_first/name_risk/'; os.makedirs(D,exist_ok=True)
R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
def w(f,h,rows):
    with open(D+f,'w') as g: g.write('\t'.join(h)+'\n'); g.writelines('\t'.join(map(str,r))+'\n' for r in rows)
    print(f,len(rows))
own={l.split('\t')[0]:l.split('\t') for l in open(S+'/lanes/LK2/lp4/rows.tsv',errors='replace')}
fl=lambda a:(own.get(a) or ['']*5)[3]
m=R(S+'/names/moved2.tsv'); cls=lambda n:n.split('@')[1] if '@' in n else n
g=C.defaultdict(lambda:[0,set(),set()])
for r in m:
    if r['kind']=='class table': x=g[cls(r['name_used'])]; x[0]+=1; x[1].add(r['in']); x[2].add((r['name_used'],r['retail']))
w('TABLES_BY_CLASS.tsv',['class_named_in_the_slots','wrong_slots','class_tables','function_pairs','tables'],[(k,v[0],len(v[1]),len(v[2]),' '.join(sorted(v[1])[:12])) for k,v in sorted(g.items(),key=lambda x:-x[1][0])])
g=C.defaultdict(set)
for r in m:
    if r['kind']!='class table': g[(r['kind'],r['name_used'],r['name_of_retail_row'],r['retail'],r['why'])].add(r['object'])
w('CALLS.tsv',['where','name_used','name_of_the_retail_row','retail_address','why','rows'],[k+(' '.join(sorted(v)),) for k,v in sorted(g.items(),key=lambda x:(x[0][0]!='code of the row',-len(x[1])))])
g=C.defaultdict(lambda:C.Counter()); o=C.defaultdict(list)
for r in R(S+'/names/copies.tsv'):
    if r['verdict']!='equal': k=(r['name'],r['home']); g[k][r['verdict'] if fl(r['object'])==fl(r['home']) else 'other flags']+=1; o[k].append(r['object'])
w('COPIES.tsv',['function','landed_row','copies_with_other_bytes','copies_with_other_names_inside','copies_in_rows_with_other_flags','some_rows_that_have_one'],[(k[0],k[1],v['other bytes'],v['same bytes, other names'],v['other flags'],' '.join(o[k][:8])) for k,v in sorted(g.items(),key=lambda x:-sum(x[1].values()))])
out=[]
for r in R(O+'cut/shared.tsv'):
    h={}
    for a in r['rows'].split():
        K.need[a].add(r['name'])
        for n,ob,x,t,l,cc in K.one(a):
            if n==r['name']: h[a]=(x,t)
    v='same code' if len(set(h.values()))==1 else 'same bytes, other callees' if len({x[0] for x in h.values()})==1 else 'different code'
    out.append((r['name'],v,len(h),r['rows']))
w('SHARED.tsv',['name','rows_compared','rows_count','rows'],sorted(out,key=lambda x:(x[1]!='different code',x[1]=='same code',-x[2])))
