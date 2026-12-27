"""edits.py ADDR.. | -f FILE : all research entries (RS2 RS3 RS5 RS6) of the rows"""
import csv,os,re,collections,sys
csv.field_size_limit(10**9); S=os.environ['S']
A=[l.split()[0] for l in open(sys.argv[2])] if sys.argv[1]=='-f' else sys.argv[1:]
D=collections.defaultdict(list)
for l in('RS2','RS3','RS5','RS6'):
    for r in csv.DictReader(open(S+'/research/%s/EDITS.tsv'%l,errors='replace'),delimiter='\t',quoting=3):
        m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',(r.get('file_or_row') or '').strip())
        if m and m[1] in A: D[m[1]].append((l,r))
for a in A:
    print('##',a)
    for l,r in D[a]: print('  ',l,r['group'],r.get('method') or r.get('action') or '','|',(r.get('old') or '')[:110],'->',(r.get('new') or '')[:130],r.get('retail_address') or '')
