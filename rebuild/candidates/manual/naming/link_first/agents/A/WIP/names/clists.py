import csv,os,sys,re,pickle,collections as C
S=os.environ['S'];sys.path.insert(0,S+'/names'); import claims
D=S+'/wt_coord/rebuild/candidates/manual/naming/link_first/agents/C/lists/'; os.makedirs(D,exist_ok=True)
R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
inr=lambda a:0x980000<=int(a,16)<0xC00000 or 0xCD0000<=int(a,16)<0xF40000
part=lambda a:'script' if int(a,16)>=0xCD0000 else 'engine'
cl=claims.newest(S+'/wt_coord/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'); held={a:v[0] for a,v in cl.items() if v[1]=='claimed'}
def w(f,h,rows):
    rows=list(rows)
    with open(D+f,'w') as g: g.write('\t'.join(h)+'\n'); g.writelines('\t'.join(map(str,r))+'\n' for r in rows)
    print(f,len(rows),os.path.getsize(D+f)//1024,'KB')
    return rows
al=R(S+'/research/RS6/ALIASES.tsv'); user=pickle.load(open(S+'/names/alias_users.pkl','rb')); out=[]
for r in al:
    h=(r['row'].split() or [''])[0]
    if h and inr(h):
        u=sorted(user.get(r['name_used'],())); x=[a for a in u+[h] if a in held]
        out.append((part(h),h,r['name_of_the_landed_row'],r['name_used'],len(u),' '.join(u[:30]),sum(not inr(a) for a in u),' '.join('%s:%s'%(held[a],a) for a in x[:6])))
o=w('SPELLINGS.tsv',['part','landed_row','name_of_the_landed_row','name_used','callers','rows_that_use_it','callers_outside_the_range','held'],sorted(out)); print(C.Counter(r[0] for r in o),'free',sum(not r[7] for r in o))
g=C.defaultdict(list)
for r in R(S+'/names/copies.tsv'):
    if r['verdict']!='equal' and inr(r['object']): g[(part(r['object']),r['name'],r['home'])].append((r['object'],r['verdict']))
o=w('COPIES.tsv',['part','function','landed_row','copies_with_other_bytes','copies_with_other_names_inside','rows_that_hold_one','held'],[(k[0],k[1],k[2],sum(v[1]=='other bytes' for v in x),sum(v[1]!='other bytes' for v in x),' '.join(sorted(v[0] for v in x)),' '.join('%s:%s'%(held[a],a) for a in [k[2]]+[v[0] for v in x] if a in held)[:200]) for k,x in sorted(g.items(),key=lambda t:(t[0][0]!='script',-len(t[1])))])
print(C.Counter(r[0] for r in o),sum(r[3]+r[4] for r in o),'copies')
T=[];n=set()
for i in(1,2,3):
    for r in R(S+'/research/RS%d/TABLES.tsv'%i):
        a=r['closest_object'];
        if a and inr(a): T.append((part(a),r['table'],r['retail_address'],r['retail_slots'],a,r['verdict'],r['first_wrong_slot'],r['classes_named_wrongly'],'%s:%s'%(held[a],a) if a in held else '')); n.add(r['table'])
o=w('TABLES.tsv',['part','table','retail_address','retail_slots','closest_object','verdict','first_wrong_slot','classes_named_wrongly','held'],sorted(T)); print(C.Counter(r[0] for r in o))
sl=C.defaultdict(set)
for i in(1,2,3):
    for r in R(S+'/research/RS%d/SLOTS.tsv'%i):
        if r['table'] in n: sl[(r['table'],r['offset'],r['name_used'],r['name_of_the_retail_row'],r['retail_address'])].add(r['object'])
w('SLOTS.tsv',['table','offset','name_used','name_of_the_retail_row','retail_address','objects'],[k+(' '.join(sorted(v)[:6]),) for k,v in sorted(sl.items())])
hr=[(a,held[a]) for a in sorted(held) if inr(a)]; w('HELD.tsv',['address','account'],hr)
