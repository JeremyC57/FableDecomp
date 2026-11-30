import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from common import *
import fam_base
r=rec(); I=tsv(W+'/INVENTORY.tsv'); B={x['target']:x for x in I}
o=[]
def T(title,hdr,rows):
    o.append('\n**'+title+'**\n'); o.append('| '+' | '.join(hdr)+' |'); o.append('|'+'|'.join(['---']+['---:']*(len(hdr)-1))+'|')
    for x in rows: o.append('| '+' | '.join(str(y) for y in x)+' |')
cats=sorted({x['category'] for x in I})
sts=['split_fixable','rtti_identified','rtti_conflict','split_pdb_multi','standin','split_unknown']
rows=[]
for c in cats:
    X=[x for x in I if x['category']==c]
    rows.append([c]+[sum(1 for x in X if x['status']==s) for s in sts]+[len(X)])
rows.append(['**total**']+[sum(1 for x in I if x['status']==s) for s in sts]+[len(I)])
T('Category x status (sums to the open total)',['category']+sts+['total'],rows)
f=lambda X,p:sum(1 for x in X if p(x))
rows=[]
for c in cats:
    X=[x for x in I if x['category']==c]
    rows.append([c,len(X),f(X,lambda x:x['has_pdb_target']!='n'),f(X,lambda x:x['landed']=='n'),f(X,lambda x:x['t3']),f(X,lambda x:x['hold']),f(X,lambda x:x['debt']),f(X,lambda x:x['header']),f(X,lambda x:x['row_includes_header']=='y'),f(X,lambda x:x['hdr_declares']=='y'),f(X,lambda x:x['in_flight']=='NF527'),f(X,lambda x:x['in_flight']=='NF526'),f(X,lambda x:x['slot_other']),len({e for x in X for e in x['edit_rows'].split(',') if e})])
rows.append(['**total**']+[sum(z[i] for z in rows) for i in range(1,13)]+[len({e for x in I for e in x['edit_rows'].split(',') if e})])
T('Category x overlay flags',['category','n','PDB target','unlanded','T3 line on address','HOLDS','debt class','target class has header','row includes it','header text declares member','in flight NF527 (candidates)','in flight NF526','in HP27 slot sandbox','distinct edit rows'],rows)
# A1 by census screen
c=collections.Counter()
for x in I:
    if x['category'].startswith('A1'):
        s=x['t1_census'] or 'not_in_census'
        k='needs_port' if 'needs_port' in s else ('hdr_unincluded' if 'hdr_unincluded' in s else ('held_t3' if 'held_t3' in s else s.split('|')[0]))
        c[(x['category'],k)]+=1
ks=sorted({k for _,k in c}); T('T1 categories x NF522 census screen (worst binder verdict)',['category']+ks,[[a]+[c[(a,k)] for k in ks] for a in sorted({a for a,_ in c})]+[['**total**']+[sum(v for (a,kk),v in c.items() if kk==k) for k in ks]])
# hdr_declares calibration
H=tsv("/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r29/HEADER_LANE_SCREEN_hp30.tsv")
c=collections.Counter((x['declared'],B[x['target']]['hdr_declares'] or '-') for x in H if x['target'] in B)
ks=sorted({k for _,k in c}); T('Calibration: my header text grep (columns) v HP30 compiled verdict (rows), open targets only',['HP30']+ks,[[a]+[c[(a,k)] for k in ks] for a in sorted({a for a,_ in c})])
# no-PDB tail
SENS=re.compile(r'_[0-9a-fA-F]{6,8}\b|_Methods\b|_Calls\b|_Retail\b|Slot\d+|@v\d\d@|Unknown|Stub|Thunk|@[TSM]@@|^\?[MF]@|CVtable|CElement\d|SElement\d|list_T_|CRetail')
rows=[]
for c_ in cats:
    X=[x for x in I if x['category']==c_ and x['has_pdb_target']=='n']
    if not X: continue
    rows.append([c_,len(X),f(X,lambda x:x['status']=='standin'),f(X,lambda x:x['status']=='split_unknown'),f(X,lambda x:x['status']=='split_unknown' and x['sensible_spelling']=='y'),f(X,lambda x:x['status']=='split_unknown' and x['sensible_spelling']=='y' and x['self_leaf'] and SENS.search(x['self_leaf']) is None)])
rows.append(['**total**']+[sum(z[i] for z in rows) for i in range(1,6)])
T('No-PDB tail',['category','n','standin (one spelling, marker)','split_unknown','of those: a spelling with no stand-in marker exists','of those: that spelling is the self (callers-only unify)'],rows)
# T3 stale
S=tsv(W+'/T3_STALE_CANDIDATES.tsv')
c=collections.Counter(re.sub(r'\?.*','',x['unit'])[:22].strip() for x in S)
T('T3 lines with no open address and no open binder (424), by unit kind',['unit kind','lines'],c.most_common(14))
# edit rows concentration
RW=tsv(W+'/ROWS.tsv')
n=[int(x['n_pdb_target']) for x in RW if int(x['n_pdb_target'])>0]
T('Edit rows that close PDB-target addresses',['edit rows','addresses','rows closing >=5','rows closing 2-4','rows closing 1'],[[len(n),sum(n),sum(1 for z in n if z>=5),sum(1 for z in n if 2<=z<5),sum(1 for z in n if z==1)]])
# headers
P_=[x for x in I if x['has_pdb_target']=='y' and x['header']]
h=collections.Counter(x['header'] for x in P_); s=sorted(h.values(),reverse=True)
T('PDB-target open addresses by target-class header',['headers','addresses','top 10','top 50','top 100','top 300','headers with 1'],[[len(h),sum(s),sum(s[:10]),sum(s[:50]),sum(s[:100]),sum(s[:300]),sum(1 for z in s if z==1)]])
open(W+'/tables.md','w').write('\n'.join(o)+'\n')
