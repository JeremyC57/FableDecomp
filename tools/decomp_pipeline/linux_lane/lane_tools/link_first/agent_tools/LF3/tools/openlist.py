# openlist.py : rebuild my open group-1 list at head. self = landed Leaf, else probe self. Output $S/p9_lf3/open.tsv
import os,re,glob,collections
S=os.environ['S']; LP=os.environ['LP']
selfs=dict(l.rstrip('\n').split('\t')[:2] for l in open(LP+'/self.tsv') if '\t' in l)
leaf={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=os.path.basename(f)[-12:-4]
    if not re.fullmatch(r'[0-9a-f]{8}',a): continue
    t=open(f,errors='replace').read(3000)
    m=re.search(r'(?m)^// Leaf: (\S+)',t)
    if m and m.group(1).startswith(('?','_','@')): leaf[a]=m.group(1)
cur={}
for a in set(selfs)|set(leaf): cur[a]=leaf.get(a) or selfs.get(a)
by=collections.defaultdict(list)
for a,s in cur.items(): by[s].append(a)
ns={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/p9_lf3/ns/NAMES.tsv')}
ev={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/p9_lf1/w/survey_all.tsv')}
mp={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/p9_lf1/w/g1_evid.tsv')}
out=[]; c=collections.Counter()
for l in open(S+'/p9_lf3/g1_lf3.tsv'):
    a=l.split('\t')[0]; s=cur.get(a,'?'); n=len(by.get(s,[]))
    st=ns.get(a,['']*4)[3]; r=ev.get(a,['']*5); m=mp.get(a,['']*7)
    state='open' if n>1 else 'unique'
    c[(state,st)]+=1
    out.append([a,state,str(n),st,s,ns.get(a,['','?'])[1],r[3],r[4],m[5],m[6]])
open(S+'/p9_lf3/open.tsv','w').write('addr\tstate\tn_def\tstatus\tself\ttracker\trefs\tdup\tmap_tier\tmap_name\n'+''.join('\t'.join(x)+'\n' for x in out))
for k,v in sorted(c.items(),key=lambda x:-x[1]): print(v,k)
