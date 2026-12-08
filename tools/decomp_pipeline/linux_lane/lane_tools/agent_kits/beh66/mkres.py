# mkres.py <run> <reason prefix>: SELF_SYMBOLS.tsv + RESULTS.tsv from rows/ Leaf lines, rec.json old self, and work/<run>/vland_new.log verdicts
import sys,re,json,os
R=sys.argv[1]; why=sys.argv[2]; n=os.path.basename(R.rstrip('/')); A=os.environ['A']
rec=json.load(open(f'{A}/trk/rec.json'))
v={}
for l in open(f'{A}/work/{n}/vland_new.log'):
    m=re.match(r'^([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH|DIFFER\S*|LEAF_MISMATCH\S*|\S+)\s+(PASS|FAIL\S*)',l)
    if m and 'WARN' not in l: v[m.group(1)]=(m.group(2),m.group(3))
ss=['address\tsymbol\tstatus\tleaf_given']; rs=['address\tverdict\told\tnew\treason']
for a in [x.strip() for x in open(f'{R}/rows.txt') if x.strip()]:
    new=re.search(r'^// Leaf: (\S+)',open(f'{R}/rows/{a}.cpp').read(),re.M).group(1); old=rec[a]['self_leaf']
    st,t=v.get(a,('NONE','NONE')); ok=st in('MATCH','RELOCATION_MATCH') and t=='PASS'
    ss.append(f'{a}\t{new}\t{st}\t{new}')
    rs.append(f'{a}\t{"ACCEPT" if ok else "REJECT"}\t{old}\t{new}\t{why}; {st} + test {t} (strict leaf, strict headers)')
open(f'{R}/SELF_SYMBOLS.tsv','w').write('\n'.join(ss)+'\n'); open(f'{R}/RESULTS.tsv','w').write('\n'.join(rs)+'\n')
print(sum(1 for r in rs[1:] if '\tACCEPT\t' in r),'ACCEPT of',len(rs)-1)
