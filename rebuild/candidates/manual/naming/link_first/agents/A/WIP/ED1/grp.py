"""grp.py GROUP [all] : RS5 edits of a group for rows of mine: address, lists, old -> new, evidence, whether the row changed since the snapshot; skips rows of kits 1 to 3"""
import csv,os,re,sys,subprocess
S=os.environ['S']; K=os.environ['KEEP']; mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}
RW={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('rebuild/candidates/manual/naming/link_first/name_risk/research/editors/ROWS.tsv')}
done=set()
for k in os.listdir(K):
    if os.path.exists(K+'/%s/rows.txt'%k): done|=set(open(K+'/%s/rows.txt'%k).read().split())
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')}
for r in csv.DictReader(open(S+'/research/RS5/EDITS.tsv'),delimiter='\t',quoting=3):
    if r['group']!=sys.argv[1]: continue
    m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',r['file_or_row']); a=m[1] if m else ''
    if a not in mine or a in done: continue
    if len(sys.argv)<3 and RW.get(a,['']*3)[2]!='RS5': continue
    print('\t'.join((a,RW.get(a,['']*3)[2],r['method'],r['old'][:150],'->',r['new'][:230],r['evidence'][:260],r['ready_file'])))
