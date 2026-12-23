"""side2.py: after side.py: rows that take a PDB name no caller spells exactly (pdbq.py), and every row that still uses the old name of a row that is renamed
 -> work/side.json (targets), work/selfnew.json {row: new name}, work/follow.json {row: [[old, new]]} (uses that are right today and must follow the row)"""
from kinds import *
db=json.load(open(ME+'/work/db.json')); sd=json.load(open(ME+'/work/side.json')); Q=json.load(open(ME+'/work/pdbq.json'))
slf=[(r[0],r[1]) for r in tsv(LK+'/lp4/self.tsv',False)]; own=collections.defaultdict(set)
for a,s in slf: own[s].add(a)
new={}; c=collections.Counter()
for a,q in Q.items():
    if len(q['cand'])!=1: c['several PDB signatures']+=1; continue
    t=q['cand'][0]
    if own.get(t,set())-{a}: c['the PDB name is landed at another address']+=1; q['taken']=sorted(own[t]); continue
    new[a]=t; c['row takes the PDB name']+=1
json.dump(Q,open(ME+'/work/pdbq.json','w'),indent=1)
# several used names are proven for one row: the form that STLport's own source has (hand decision, one line each)
PICK={'00463f3c':r'\?\?\$TransferVector@','004d0590':r'\?\?\$__adjust_heap@','004d04f0':r'\?\?\$__adjust_heap@','00776750':r'\?\?\$__push_heap@','004ebdf1':r'\?\?\$_Construct@VCCardPositionsDef@@V1@@std','004e9c39':r'\?\?\$_Construct@VCShopItemDef@@V1@@std','00515250':r'\?\?\$__destroy_aux@.*__false_type@0@@Z$'}
PDBN=dict(new); G=collections.defaultdict(list)
for o,x in zip(db,sd):
    if x['side'] in('open_multi','shared'): G[(o['a'],x['side'])].append((o,x))
rk={'pdb':0,'std':1,'descriptive':2,'plain':3,'standin':4}
for (a,s),L in G.items():
    if s=='open_multi':
        L2=[o['x'] for o,_ in L if a in PICK and re.match(PICK[a],o['x'])]
        if len(L2)!=1: continue
        t=L2[0]; why='several used names are STLport instances; this is the form of the STLport source'
    else:
        L2=[o for o,_ in L if not own.get(o['x'],set())-{a}]
        if any(o['x'].startswith('??1') for o in L2): L2=[o for o in L2 if o['x'].startswith('??1')]
        if not L2: c['shared name, no free name']+=1; continue
        if L[0][0]['rp'] in('pdb','std') and min(rk.get(o['rx'],5) for o in L2)>1: c['shared name is a proven one, the used names are not']+=1; continue
        t=min(L2,key=lambda o:(rk.get(o['rx'],5),-len(o['need']),'Vtable' in o['x'],o['x']))['x']; why='%d rows have the landed name; this one takes the name its callers use'%L[0][0]['shared']
    c[s+' decided']+=1; new[a]=t
    for o,x in L: x.update(target=t,why=why,rowchg=True,side='row' if o['x']==t else 'use')
for o,x in zip(db,sd):
    if o['a'] in PDBN and x['side']=='use': x.update(target=PDBN[o['a']],why='a PDB name set has this function (class and name) with this signature; the landed name is in none',rowchg=True)
    if x['side']=='row': new.setdefault(o['a'],x['target'])
# names that RS1 to RS5 give: theirs stand, one address one name
OT=json.load(open(ME+'/work/others.json'))['names'] if os.path.exists(ME+'/work/others.json') else {}
S1_=dict(slf); by_=collections.defaultdict(list)
for o,x in zip(db,sd): by_[o['a']].append((o,x))
for a,ns in OT.items():
    if a not in by_ or in_c(a): continue
    self_={n:v for n,v in ns.items() if any(' self' in w for w in v)}; t0=new.get(a) or S1_.get(a)
    cand=self_ or {n:v for n,v in ns.items() if n!=S1_.get(a)}
    if len(ns)==1 and t0 in ns and not self_: continue
    if len(cand)>1:
        new.pop(a,None); c['siblings disagree']+=1
        for o,x in by_[a]:
            if x['side'] in('use','row','shared','open_multi'): x.update(side='siblings',target='',why='; '.join('%s: %s'%(', '.join(v),n) for n,v in cand.items()))
        continue
    if not cand: continue
    n,v=next(iter(cand.items())); who=sorted({w.split()[0] for w in v})
    if not self_ and n!=t0:
        new.pop(a,None); c['a sibling uses another name']+=1
        for o,x in by_[a]:
            if x['side'] in('use','row','shared','open_multi'): x.update(side='siblings',target='',why='%s calls it %s; the landed name is %s'%(', '.join(who),n,S1_.get(a)))
        continue
    if self_:
        c['renamed by a sibling']+=1; new.pop(a,None)
        for o,x in by_[a]:
            if x['side'] in('use','row','shared','open_multi'): x.update(target=n,why='%s renames the row (its EDITS.tsv)'%', '.join(who),rowchg=True,side='row' if o['x']==n else 'use',sib=', '.join(who))
json.dump(sd,open(ME+'/work/side.json','w')); json.dump(new,open(ME+'/work/selfnew.json','w'))
S1=dict(slf); old={S1[a]:(a,t) for a,t in new.items() if a in S1 and S1[a]!=t and len(own[S1[a]])==1}
fo=collections.defaultdict(list); us=collections.Counter()
for l in open(LK+'/lp4/coff.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1]=='U' and p[2] in old and p[0]!=old[p[2]][0]: fo[p[0]].append([p[2],old[p[2]][1]]); us[old[p[2]][0]]+=1
json.dump(fo,open(ME+'/work/follow.json','w')); print(c,'rows renamed',len(new),'of them with callers that use the old name',len(us),'uses',sum(us.values()),'objects',len(fo)); print(us.most_common(10))
