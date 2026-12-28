"""stlrules.py : library (STLport) names of all addresses that break a rule which the great majority of landed names keeps:
access letter per class template + member, class key of every std template, number of template arguments of iterators, member templates of _Rb_tree (owner decision D1).
Writes out/order/STL_SUPPLEMENT.tsv (address, rule, now, what is wrong, in_workset, rows that use it)"""
import pickle,re,collections,os
S='/tmp/claude-0/s/912842151751/scratchpad/tmp1/';P,H=pickle.load(open(S+'na/P.pkl','rb'));IT=pickle.load(open(S+'ws/items.pkl','rb'))
N=collections.defaultdict(set)   # name -> addresses
for a,s in H.items():
    if s: N[s].add(a)
for a,d in P.items():
    for s in d: N[s].add(a)
std=[s for s in N if '@std@@' in s]
acc=collections.defaultdict(lambda:collections.defaultdict(list));key=collections.defaultdict(lambda:collections.defaultdict(set))
for s in std:
    m=re.match(r'\?(?:\?\$)?(\w+)@(?:.*?@)??\?\$(\w+)@.*?@std@@([A-Z])([A-Z]?)',s)
    m2=re.match(r'\?(_?\w+)@\?\$(\w+)@.*@std@@([A-Z])[ABE]?',s)
    # member of a std class template: ?name@?$cls@args@std@@<access>
    x=re.match(r'\?(\w+)@\?\$(vector|list|_List_base|_Rb_tree|map|set|multimap|multiset|deque|_Deque_base|_Vector_base|hashtable|hash_map|basic_string|_String_base|_Slist_base|slist)@',s)
    if x:
        # access letter: after the class's closing "@std@@" at template depth 0
        d=0;i=s.index('?$')
        j=None;k=i
        # walk: find positions of '@std@@' and take the first one after which a valid access+cv+cc follows and that closes the outer template
        for q in re.finditer(r'@(?:std|2|3|4|5|6|7|8|9|1)@@([A-Z])([ABCD])([EGIA])',s):
            j=q
            pre=s[:q.start()]
            if pre.endswith('@') or True:
                acc[(x.group(2),x.group(1))][q.group(1)+q.group(2)+q.group(3)].append(s);break
    for q in re.finditer(r'([VUT])\?\$(\w+)@',s): key[q.group(2)][q.group(1)].add(s)
bad=[]
L={'Q':'public','I':'protected','A':'private'}
print('--- access letters with a minority')
for (c,f),v in sorted(acc.items()):
    t=collections.Counter()
    v={k:l for k,l in v.items() if k[0] in 'QIA'}
    for k,l in v.items(): t[k[0]]+=len(l)
    if len(t)>1:
        top,n=t.most_common(1)[0];tot=sum(t.values())
        print(c,f,dict(t))
        if n>=4*(tot-n):
            for k,l in v.items():
                if k[0]!=top: bad+=[(s,'access of %s::%s is %s in %d of %d names'%(c,f,L.get(top,top),n,tot)) for s in l]
print('--- class keys with a minority')
for t,v in sorted(key.items()):
    if len(v)>1:
        c={k:len(x) for k,x in v.items()};top=max(c,key=c.get);print(t,c)
        if c[top]>=8*(sum(c.values())-c[top]):
            for k,x in v.items():
                if k!=top: bad+=[(s,'class key of %s is %s in %d of %d names'%(t,top,c[top],sum(c.values()))) for s in x]
for s in std:
    if re.match(r'\?find@\?\$_Rb_tree@',s) or re.match(r'\?_M_find@\?\$_Rb_tree@',s): bad.append((s,'member template of _Rb_tree (owner decision D1, EXTRA_RULES line 176)'))
DK=r'_Insert_n|_Ufill|_Xlen|_Xran|_Buynode|_Buyheadnode|_Tidy|_Destroy|_Lbound|_Ubound|_Erase|_Buy|_Clear|_Insert|_Splice|_Incsize|_Freenode|_Copy|_Grow|_Growmap|_Eos|_Lrotate|_Rrotate|_Init'
for s in std:
    if re.match(r'\?(?:%s)@\?\$(?:vector|list|_Tree|map|set|deque|basic_string|_Rb_tree|_List_base)@'%DK,s) or re.match(r'\?\?\$(?:_For_each|_Uninit_copy|_Uninit_fill_n|_Uninitialized_copy|_Destroy_range|_Copy_opt|_Copy_backward_opt|_Fill_n|_Median|_Insertion_sort|_Unguarded_partition|_Allocate|_Construct_n|_Sort|_Adjust_heap|_Push_heap|_Pop_heap|_Make_heap|_Sort_heap|_Distance)@',s): bad.append((s,'name of the Dinkumware library (PDB builds), retail has STLport'))
os.makedirs(S+'ws/out/order',exist_ok=True);R=collections.defaultdict(list)
for s,w in bad:
    for a in N[s]: R[(a,s)].append(w)
with open(S+'ws/out/order/STL_SUPPLEMENT.tsv','w') as o:
    o.write('address\tin_workset\town_name\tusers\tname\trule\n')
    for (a,s),w in sorted(R.items()): o.write('\t'.join([a,'yes' if a in IT else 'no','yes' if H.get(a)==s else 'no',' '.join(sorted(P.get(a,{}).get(s,{}))[:40]),s,'; '.join(sorted(set(w)))])+'\n')
A={a for a,_ in R};print('names',len(R),'addresses',len(A),'not in the workset',len(A-set(IT)));print(collections.Counter(w.split(' in ')[0].split(' (')[0] for v in R.values() for w in set(v)).most_common(40))
