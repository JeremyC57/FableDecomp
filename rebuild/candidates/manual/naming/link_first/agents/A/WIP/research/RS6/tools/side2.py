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
for o,x in zip(db,sd):
    if o['a'] in new and x['side']=='use': x.update(target=new[o['a']],why='a PDB name set has this function (class and name) with this signature; the landed name is in none',rowchg=True)
    if x['side']=='row': new.setdefault(o['a'],x['target'])
json.dump(sd,open(ME+'/work/side.json','w')); json.dump(new,open(ME+'/work/selfnew.json','w'))
S1=dict(slf); old={S1[a]:(a,t) for a,t in new.items() if a in S1 and S1[a]!=t and len(own[S1[a]])==1}
fo=collections.defaultdict(list); us=collections.Counter()
for l in open(LK+'/lp4/coff.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1]=='U' and p[2] in old and p[0]!=old[p[2]][0]: fo[p[0]].append([p[2],old[p[2]][1]]); us[old[p[2]][0]]+=1
json.dump(fo,open(ME+'/work/follow.json','w')); print(c,'rows renamed',len(new),'of them with callers that use the old name',len(us),'uses',sum(us.values()),'objects',len(fo)); print(us.most_common(10))
