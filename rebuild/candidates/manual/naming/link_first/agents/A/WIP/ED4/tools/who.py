"""who.py ADDR.. : editor list that holds each row, ROWS.tsv line, landed kit folder of mine, RS lists"""
import os,re,sys,glob,csv,collections
S=os.environ['S'];K=os.environ['KEEP'];W=os.environ['W']+'/'; csv.field_size_limit(10**9)
inf={os.path.basename(f)[:-4]:{l.split()[0].lower()[:8] for l in open(f,errors='replace') if l.strip()} for f in glob.glob(S+'/p7_inflight/*.txt')}
ow={l.split('\t')[0].lower():l.rstrip('\n').split('\t')[1:4] for l in open(W+'rebuild/candidates/manual/naming/link_first/name_risk/research/editors/ROWS.tsv')}
F=collections.defaultdict(list)
for f in glob.glob(K+'/*/rows.txt'):
    for a in open(f).read().split(): F[a].append(os.path.basename(os.path.dirname(f)))
G=collections.defaultdict(set)
for l in('RS2','RS3','RS5','RS6'):
    for r in csv.DictReader(open(S+'/research/%s/EDITS.tsv'%l,errors='replace'),delimiter='\t',quoting=3):
        m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',(r.get('file_or_row') or r.get('file') or '').strip())
        if m and m[1] in sys.argv: G[m[1]].add(l+':'+str(r.get('group')))
for a in sys.argv[1:]: print(a,'|',' '.join(e for e in inf if a in inf[e]) or 'no list','|',' '.join((ow.get(a) or ['-'])),'|',' '.join(F[a]),'|',' '.join(sorted(G[a])))
