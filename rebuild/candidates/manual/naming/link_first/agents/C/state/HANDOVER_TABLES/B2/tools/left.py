import glob,collections,sys
H='rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/'; B=H+'B2/'
R=[l.rstrip('\n').split('\t') for l in open(H+'ROWS.tsv')][1:]; done=set()
for f in glob.glob(B+'kits/*/rows.txt')+glob.glob(B+'in/*/rows.txt'): done|=set(open(f).read().split())
done|={'004ddaed','004ded6f','004e0122','004e1261'}   # C_CTCLIST_1
T=[]
for r in R:
    w=[x for x in r[8].split(',') if x and x not in done]
    if w: T.append((r[0],r[1],r[4],r[5],r[6],r[7],','.join(r[8].split(',')),len(w)))
c=collections.Counter((t[0],t[1],t[2]) for t in T)
for k in sorted(c): print(*k,c[k])
print(len(T),'tables',len({x for t in T for x in t[6].split(',')}),'rows')
if len(sys.argv)>1: [print(*t,sep='\t') for t in T if (t[0],t[1])==tuple(sys.argv[1:3])]
