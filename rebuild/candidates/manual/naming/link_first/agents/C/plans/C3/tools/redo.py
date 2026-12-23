"""redo.py: forget the results of rows that are not PROVEN, that have uses without a script, or whose edits changed, so that final.py next runs them again"""
import os
T=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R=lambda p:[l for l in open(T+'/tmp/'+p)]
fu=R('fuses.tsv'); bad={l.split('\t')[0] for l in fu if l.split('\t')[3]=='no script'}
F=R('final.tsv'); keep=[l for l in F if l.split('\t')[1]=='PROVEN' and l.split('\t')[0] not in bad]; k={l.split('\t')[0] for l in keep}
old={}; 
for l in R('edits.tsv')[1:]: old.setdefault(l.split('\t')[0],set()).add(l)
if os.path.exists(T+'/tmp/edits.last'):
    o2={}
    for l in R('edits.last')[1:]: o2.setdefault(l.split('\t')[0],set()).add(l)
    k={a for a in k if old.get(a)==o2.get(a)}
none=[l for l in F if l.split('\t')[1]=='no edit' and l.split('\t')[0] not in bad]; k|={l.split('\t')[0] for l in none if not os.path.exists(T+'/tmp/edits.last') or old.get(l.split('\t')[0])==o2.get(l.split('\t')[0])}
open(T+'/tmp/final.tsv','w').writelines(l for l in F if l.split('\t')[0] in k); open(T+'/tmp/fuses.tsv','w').writelines(l for l in fu if l.split('\t')[0] in k)
open(T+'/tmp/edits.last','w').writelines(R('edits.tsv')); print('kept',len(k),'of',len(F))
