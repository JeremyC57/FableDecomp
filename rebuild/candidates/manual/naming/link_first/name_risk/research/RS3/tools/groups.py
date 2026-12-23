"""groups.py: after final.py -- GROUPS.tsv, for_c/EDITS.tsv + for_c/C.diff, git apply --check of every diff, coverage curve; prints the numbers for REPORT.md"""
import sys; sys.argv=['final.py','-n']; exec(open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools/final.py').read().split("if __name__=='__main__' and '-n'")[0])
F=pickle.load(open('work/final.pkl','rb')); E=F['E']
claims={}
for l in open(G+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>4:
        for a in re.findall(r'\b0x([0-9A-Fa-f]{8})\b',q[2]): claims[a.lower()]=(q[1],q[4])
old={}; users=C.defaultdict(set)
users.update(pickle.load(open('work/callers.pkl','rb')))      # work/callers.py: objects that use an old name
allu=set().union(*users.values()) if users else set()
g=C.OrderedDict()
for e in E: g.setdefault(e[0],[]).append(e)
RISK={'1_HEADER':'none: only a combination of macros that was refused with #error until now','0_early':'none seen: compiled and equal','POINTERS':'inline member functions of the pointer class now belong to a template; compiled and equal','N_NAMES':'none in bytes; every caller of a renamed function has to change in the same kit'}
FIRST={'0_early':'B takes it','CHUNKEDFILE':'','N_NAMES':'nothing; best together with the group of the same class','F_CModeBase':'1_HEADER','F_other':'1_HEADER','F_misc':'1_HEADER','F_CAnimFilterBase':'1_HEADER'}
def cl(rows):
    k=C.Counter(claims[r][0] for r in rows if r in claims and claims[r][1].startswith('claim')); return ' '.join('%s:%d'%x for x in k.items()) or 'none'
out=[]
chunk=R('for_b/CHUNKEDFILE/EDITS.tsv')
def add(n,cs,es,files,rows,risk,claim,first): out.append([n,cs,es,files,rows,risk,claim,first])
B_=C.Counter()
for t,c in zip(R('SLOTS.tsv'),F['SC']):
    if c=='B': k_=F['cp'][(t['table'],t['object'])]; B_[k_[1] if k_[0]=='B' else 'B_PLANS']+=1
tB=C.Counter()
for t,c in zip(R('TABLES.tsv'),F['TC']):
    if c=='B': tB[next(k[1] for (x,o),k in F['cp'].items() if x==t['table'] and k[0]=='B')]+=1
add('0_early',B_['0_early']+tB['0_early'],len(g['0_early']),len({e[2] for e in g['0_early']}),10,RISK['0_early'],'B','nothing')
add('CHUNKEDFILE (for_b/CHUNKEDFILE)',B_['CHUNKEDFILE']+tB['CHUNKEDFILE'],len(chunk),80,79,'none seen: compiled and equal; 12 rows are also in plan K3_12','B','plan K3_12')
add('K1_20 (primitive managers)',B_['K1_20']+tB['K1_20'],0,0,0,'B writes these rows; findings in FOR_B.tsv','B','')
add('B_PLANS',B_['B_PLANS']+tB['B_PLANS'],0,0,0,'rows of other B plans, no edit here; findings and proven texts in FOR_B.tsv','B','')
def tot(n): return sum(int(e[7] or 0) for e in g[n])
auto=sorted([n for n in g if n!='0_early' and not n.startswith('H_') and n not in('NE4','LIBPK','N_NE4')],key=lambda n:-tot(n)/max(1,len({e[2] for e in g[n]})))
hand=sorted([n for n in g if n.startswith('H_') and n!='H_NE4'],key=lambda n:-tot(n))
for n in ['1_HEADER']+[x for x in auto if x!='1_HEADER']+['LIBPK']+hand+['NE4','H_NE4']+(['N_NE4'] if 'N_NE4' in g else []):
    es=g[n]; rows={e[5][2:].lower() for e in es if e[1]!='auto_header'}
    r=len({e[2] for e in es if e[1].startswith('auto')}) if n in('N_NAMES','N_NE4') else len({e[2] for e in es if e[1] in('auto_text','auto_thin','auto_respell')}) or len(rows)
    risk=RISK.get(n) or ('see the reason per line' if n.startswith('H_') else 'none seen: compiled and equal; '+str(sum('copy differs' in e[6] for e in es))+' rows with a differing copy (owner question 3)')
    add(n,tot(n),len(es),len({e[2] for e in es}),r,risk,cl(rows)+(' (range of NE4)' if 'NE4' in n else ''),FIRST.get(n) or ('NE4 has finished' if 'NE4' in n else 'nothing' if not n.startswith('H_') else 'the automatic groups'))
sc=C.Counter(F['SC']); tc=C.Counter(F['TC']); add('C (for_c/)',sc['C']+tc['C'],0,0,0,'account C edits these tables','C','')
with open('GROUPS.tsv','w') as f:
    f.write('order\tgroup\tcloses\tedits\tfiles_touched\trows_to_recompile\trisk\tclaimed_by\twhat_first\n'); [f.write('\t'.join(map(str,[i+1]+x))+'\n') for i,x in enumerate(out)]
s=sum(x[1] for x in out); op=sum(r[3] for r in F['OP']); print('closes over the groups',s,'open',op,'sum',s+op,'inputs',1148+2971)
# for_c
D=[];EC=[]
def show(p): return subprocess.run(['git','-C',G,'show','FullDecomp:'+p],capture_output=True).stdout.decode('utf-8','replace')
rows=sorted({o for (t,o),c in cp.items() if c[0]=='C'})
for o in rows:
    q=PR.get(o); r=P[o]
    if q and q['verdict'].startswith('proven') and 'new' in r and q['sha']==sha(o) and o not in BL and rel(o) not in changed:
        old_=show(rel(o)); new=r['new'].replace('\r\n','\n'); new=new.replace('\n','\r\n') if '\r\n' in old_ else new
        for l in difflib.unified_diff(old_.splitlines(True),new.splitlines(True),'a/'+rel(o),'b/'+rel(o)): D.append(l if l.endswith('\n') else l+'\n\\ No newline at end of file\n')
        EC.append(('C','auto_text',rel(o),'','',"0x"+o.upper(),'compiled: '+q['verdict']+' '+q['respell'],len(r['tabs'])))
    else: EC.append(('C','B' if o in BL else 'hand',path(o),'','',"0x"+o.upper(),(r.get('why') or (q or {}).get('why') or 'in a plan of B' if o in BL or r.get('why') or q else 'not compiled')[:250],0))
open('for_c/C.diff','w',newline='').write(''.join(D))
with open('for_c/EDITS.tsv','w') as f: f.write('group\tmethod\tfile_or_row\told\tnew\tretail_address\tevidence\tcloses\n'); [f.write('\t'.join(str(y).replace('\t',' ') for y in x)+'\n') for x in EC]
print('for C:',C.Counter(x[1] for x in EC))
for d in sorted(glob.glob('diffs/*.diff'))+['for_c/C.diff','for_b/CHUNKEDFILE/chunkedfile.diff','early/early.diff']:
    p=subprocess.run(['git','-C',G,'apply','--check',ME+d],capture_output=True,text=True); print(d,'applies' if not p.returncode else 'FAILS '+p.stderr[:200])
v=sorted((int(e[7] or 0) for e in E if e[1].startswith('auto') and e[0]!='0_early'),reverse=True); T_=sum(v); acc=0
for i,x in enumerate(v,1):
    acc+=x
    if i in(50,100,200,300,400,600,len(v)): print(i,'edits',round(100*acc/T_),'%')
print('auto total',T_,'verdicts',C.Counter(q['verdict'] for q in R('PROVEN.tsv'))); print('TABLES',dict(tc),'SLOTS',dict(sc))
