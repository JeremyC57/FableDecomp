# one list of all faulty tables: per table the rows that are right in slots and length, and those that are not
import csv,glob,os,collections
S=os.environ['S']; D='rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/'
hold=collections.defaultdict(set)
for f in glob.glob(S+'/tabsweep/out_*.tsv'):
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if p[4]!='NOADDR': hold[(p[2],p[1])].add(p[0])
sl=collections.defaultdict(set); ln=collections.defaultdict(set); info={}
for r in csv.DictReader(open(D+'SLOTS.tsv'),delimiter='\t'): sl[(r['table'],r['name'])]|=set(r['rows'].split(','))
for r in csv.DictReader(open(D+'LENGTH.tsv'),delimiter='\t'):
    k=(r['table'],r['name']); info[k]=(r['kind'],r['slots_fable_exe'],r['slots_ours'])
    ln[k]|=set(r['rows'].split(','))
O=[]
for k,H in hold.items():
    bad=sl[k]|ln[k]
    if not bad: continue
    good=sorted(H-bad); i=info.get(k,('','',''))
    O.append(('B' if good else 'A','slots+length' if sl[k] and ln[k] else 'slots' if sl[k] else i[0],k[0],k[1],i[1],i[2],len(H),len(bad),','.join(good[:6]),','.join(sorted(bad))))
O.sort(key=lambda r:(r[0],-r[7],r[2]))
with open(D+'ALL_FAULTY.tsv','w') as q: q.write('class\tfault\ttable\tname\tslots_fable_exe\tslots_ours\trows_holding_it\trows_wrong\tright_rows\twrong_rows\n'); q.writelines('\t'.join(map(str,r))+'\n' for r in O)
c=collections.Counter((r[0],r[1]) for r in O); print(dict(c)); print('A',sum(r[0]=='A' for r in O),'B',sum(r[0]=='B' for r in O),'without fault',len(hold)-len(O),'all',len(hold),'rows',len({a for r in O for a in r[9].split(',')}))
