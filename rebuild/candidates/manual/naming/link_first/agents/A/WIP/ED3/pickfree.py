"""pickfree.py : R_ACTION / R_CTC rows of mine without a claim or change whose old and new text reach no H1 header"""
import csv,os,pickle,collections,subprocess,re
W=os.environ['W']; L=os.environ['L']; R=W+'/rebuild/candidates/manual/naming/link_first/name_risk/research/'
C,ent=pickle.load(open(L+'/incl.pkl','rb')); N=pickle.load(open(L+'/need.pkl','rb'))
E=list(csv.DictReader(open(R+'RS2/EDITS.tsv'),delimiter='\t')); own={r['row']:r for r in csv.DictReader(open(R+'editors/ROWS.tsv'),delimiter='\t')}
P={r['row']:r for r in csv.DictReader(open(R+'RS2/PROVEN.tsv'),delimiter='\t')}
out=[]
for e in E:
    a=e['new'][5:13] if e['new'].startswith('rows/') else None
    if not a or e['group'] not in('R_ACTION','R_CTC'): continue
    o=own.get(a,{})
    if o.get('editor')!='tables' or o['claim'] or o['changed'] or N.get(a) or C[a] or o['lists']!='RS2': continue
    p=W+'/rebuild/src/compiled/'+ent[a]['Source']; new=open(R+'RS2/rows/'+a+'.cpp',errors='replace').read()
    d=subprocess.run(['diff','--strip-trailing-cr',p,R+'RS2/rows/'+a+'.cpp'],capture_output=True,text=True).stdout
    out.append((int(e['closes'] or 0),a,e['group'],ent[a]['Source'],len([l for l in d.split('\n') if l[:1] in '<>' and l]),e['method'],P[a]['tables'].count('=right'),bool(re.search(r'#include "engine/(\w+)',new))))
out.sort(reverse=True); print(len(out),sum(o[0] for o in out)); 
for o in out[:70]: print(*o)
pickle.dump(out,open(L+'/free.pkl','wb'))
