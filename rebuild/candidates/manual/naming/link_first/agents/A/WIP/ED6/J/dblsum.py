import collections,re
T=[l.rstrip('\n').split('\t') for l in open('w/J/DBL.tsv',encoding='latin1')][1:]; c=collections.Counter(); U=collections.defaultdict(set); HF=collections.Counter(); HU=collections.defaultdict(set); k2=collections.Counter(); fam=collections.Counter()
for f,h,st,kind,cure,p,use,us in T:
    L=re.findall(r'([0-9a-f]{8})=(.*?)(?= [0-9a-f]{8}=|$)',us); cp=[a for a,b in L if not b.startswith('home')]; hm=any(b.startswith('home') for a,b in L); ow=any(b.endswith('own row') and not b.startswith('home') for a,b in L)
    c[cure,use,'a copy is the row itself' if ow else '']+=1; U[cure]|=set(cp); k2[cure,'home strong' if hm else 'home not strong']+=1
    if cure.startswith('shared'):
        x=p.split()[1]; HF[x]+=1; HU[x]|=set(cp); fam['template' if '??$' in f or '?$' in f else 'destructor' if f.startswith('??1') else 'constructor' if f.startswith('??0') else 'other']+=1
for k,v in sorted(c.items()): print(v,*k,sep=' | ')
print(); [print(v,*k,sep=' | ') for k,v in sorted(k2.items())]; print(); [print(len(v),'units with a copy |',k) for k,v in U.items()]; print(fam); print([(k,v,len(HU[k])) for k,v in HF.most_common(25)],len(HF))
print('units per function',sorted(collections.Counter(t[7].count('=') for t in T).items()))
for w in ('origin not known','name has no address','declaration in place','one unit for some'): print(w); [print('   ',t[0][:100],t[1],t[5][:70],t[7][:110]) for t in T if t[4].startswith(w)]
