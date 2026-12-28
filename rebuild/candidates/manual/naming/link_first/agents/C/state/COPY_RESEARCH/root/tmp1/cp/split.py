"""split.py : makes in/CNN.tsv (row, home, bytes, used by, difference, symbol) from the finished slices, in address order, as soon as a batch is full. Run again and again; ends with DONE when the count is complete."""
import glob,os,re,collections,sys,json
C='/tmp/claude-0/s/912842151751/scratchpad/tmp1/cps/';CP='/tmp/claude-0/s/912842151751/scratchpad/tmp1/cp/';ROWS=int(os.environ.get('CPROWS','100'))
fin=[];sl=sorted(glob.glob(C+'sl/*.txt'));full=True;top='00000000'
for f in sl:
    o=f[:-4]+'.out'
    if os.path.exists(o) and 'READ ALL' in open(o).read()[-200:]: fin.append(o);top=open(f).read().split()[-1]
    else: full=False;break
R=collections.defaultdict(list)
for o in glob.glob(C+'sl_random/sl/*.out')+fin:
    for l in open(o):
        q=l.rstrip('\n').split('\t')
        if len(q)>5 and q[4].startswith('USED') and (q[0]<=top or full): R[q[0]].append(q)
src={}
st=json.load(open(CP+'in/state.json')) if os.path.exists(CP+'in/state.json') else {'n':0,'last':'00000000'}
rows=sorted(r for r in R if r>st['last'])
# a batch ends only between two rows whose sources do not hang together (same 64 KB block of addresses is kept whole where possible)
while len(rows)>=ROWS*1.25 or (full and rows):
    k=ROWS if len(rows)>=ROWS*1.25 else len(rows)
    while k<len(rows) and k<ROWS*1.25 and rows[k][:5]==rows[k-1][:5]: k+=1
    st['n']+=1;b=rows[:k];rows=rows[k:];p=CP+'in/C%02d.tsv'%st['n']
    open(p+'.t','w').write(''.join('\t'.join(q)+'\n' for r in b for q in sorted(R[r],key=lambda q:q[1])));os.replace(p+'.t',p);st['last']=b[-1];print('C%02d'%st['n'],len(b),'rows',sum(len(R[r]) for r in b),'copies',b[0],b[-1])
json.dump(st,open(CP+'in/state.json','w'))
if full and not rows: open(CP+'in/DONE','w').write(str(st['n']));print('DONE',st['n'])
