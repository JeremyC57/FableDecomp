"""closure.py: after all patches, does each new name exist on its row, and does no caller keep a name that its row gives up"""
import csv; from load import *; import runall as RA
E=[l.rstrip('\n').split('\t') for l in open(ME+'/EDITS.tsv')][1:]; A=[t for t in E if t[1]=='auto_respell']; row=lambda t:t[2][-12:-4]
ren={row(t):(t[3],t[4],t[0]) for t in A if RA.slf.get(row(t))==t[3]}; g={(row(t),t[3]):t[0] for t in A}
adr={}; sib={}
for o,x in zip(RA.db,RA.sd): adr[o['x'],x['target']]=o['a']; sib[o['a']]=x.get('sib')
c=collections.Counter(); bad=[]
for t in A:
    if row(t) in ren and ren[row(t)][0]==t[3]: continue
    a=adr.get((t[3],t[4])) or t[5].split()[0].lower().replace('0x','')
    if t[4]==RA.slf.get(a) and a not in ren: c['row has it today']+=1
    elif a in ren and ren[a][1]==t[4]: c['row gets it '+('in the same group' if ren[a][2]==t[0] else 'in ANOTHER group')]+=1; ren[a][2]!=t[0] and bad.append(('other group',t[0],row(t),a,t[4],ren[a][2]))
    elif sib.get(a): c['row gets it from '+sib[a]]+=1; bad.append(('sibling '+sib[a],t[0],row(t),a,t[4],''))
    else: c['row has another name']+=1; bad.append(('row lacks it',t[0],row(t),a,t[4],RA.slf.get(a)))
for u,L in json.load(open(ME+'/work/follow.json')).items():
    for x,n in L:
        for a,r in ren.items():
            if r[0]==x: ok=(u,x) in g; c['caller follows' if ok else 'caller LEFT']+=1; ok or bad.append(('caller left',r[2],u,a,x,r[1]))
print(c); json.dump(bad,open(ME+'/work/closure.json','w')); [print(b) for b in [b for b in bad if not b[0].startswith('sib')][:14]]
