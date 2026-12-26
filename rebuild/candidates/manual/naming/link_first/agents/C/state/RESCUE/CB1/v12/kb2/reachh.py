import os,re,glob,collections,subprocess
inc='rebuild/include/'; H={'libpk/CDriverGroup.h','libpk/CScriptHost.h','libpk/CCustomDriver.h','libpk/PKCCustomDrivers.h','libpk/CSoundSystemVisitors.h','libpk/CBankProcessor.h','libpk/CLoadLog.h','libpk/CStreamSoundBank.h'}
o=subprocess.run(['grep','-rhoHE',r'#\s*include "[^"]+"','rebuild/src','rebuild/include'],capture_output=True,text=True).stdout
G=collections.defaultdict(set)
for l in o.splitlines():
    p,x=l.split(':',1); n=x.split('"')[1]
    if 'compiled/' in n: q='rebuild/src/compiled/'+n.split('compiled/')[1]
    else:
        q=inc+n
        if not os.path.exists(q): q=os.path.normpath(os.path.join(os.path.dirname(p),n))
    G[q].add(p)
R=collections.defaultdict(set)
for h in H:
    seen={inc+h}; st=[inc+h]
    while st:
        for p in G[st.pop()]:
            if p not in seen: seen.add(p); st.append(p)
    for p in seen:
        if p.startswith('rebuild/src'): R[p[-12:-4]].add(h)
sw={l[-12:-4] for l in subprocess.run(['grep','-rlwE','define FABLE_RETAIL_BANK_CLASS','rebuild/src'],capture_output=True,text=True).stdout.split()}
pt=set(open(os.environ['L']+'/pm/pt_C_BANK_CLASS_1.lst').read().split()); r=set(R)
print('reach',len(r),'switch',len(sw),'in BC1',len(r&pt),'outside',len(r-pt)); print(collections.Counter(tuple(sorted(R[a])) for a in r-pt).most_common(14)); print(*sorted(r-pt))
open(os.environ['L']+'/v12/kb2/reach.rows','w').write('\n'.join(sorted(r))+'\n')
D=collections.defaultdict(set)
for l in open(os.environ['L']+'/pm/bc2.tsv'):
    q=l.split('\t'); 
    if len(q)>2 and re.match(r'[0-9a-f]{8}$',q[0]): D[q[0]].add(q[1])
d=set(D); b2=set(l.split('\t')[1] for l in open(os.environ['L']+'/k/C_BANK_CLASS_2/HAND.tsv') if '\t' in l)
print('DIFF rows',len(d),'src',sum('src' in x for x in D.values()),'only test',sum(x=={'test'} for x in D.values()),'in BC1',len(d&pt),'outside',len(d-pt),'unwind',len([a for a in d if a[:3] in('012','011')]))
print(collections.Counter(tuple(sorted(x.split('/')[1] for x in R[a])) for a in d).most_common(12))
tab=set()
print('not in BC1:',*sorted(d-pt))
