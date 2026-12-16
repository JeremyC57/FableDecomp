import os,re,sys,datetime
S=sys.argv[1]; K=sys.argv[2]
log=open(S+'/landq.txt').read().splitlines()+open(S+'/landq.log').read().splitlines()
st={};dur={}
day=0;last=None
for l in open(S+'/landq.log'):
    m=re.match(r'(\d\d):(\d\d):(\d\d) (\S+) (start|landed|\S+)',l)
    if not m: continue
    t=int(m[1])*3600+int(m[2])*60+int(m[3])
    if last is not None and t<last-3600: day+=1
    last=t; T=day*86400+t
    if m[5]=='start': st[m[4]]=T
    elif m[5]=='landed' and m[4] in st: dur[m[4]]=(T-st[m[4]])/60.0; st[m[4]+'_end']=T
print("kit\trows\towners\tmoves\tland_min\tt3_add")
for k in sorted(os.listdir(K)):
    d=os.path.join(K,k)
    if not os.path.isdir(d): continue
    def n(f,hdr=True):
        p=os.path.join(d,f)
        if not os.path.exists(p): return ''
        ls=[x for x in open(p,errors='replace').read().splitlines() if x.strip() and not x.startswith('#')]
        return len(ls)
    rows=n('rows.txt') or n('ROWS.txt'); own=n('OWNERS.tsv'); mv=max(0,(n('EXPECTED_MOVES.tsv') or 1)-1); t3=n('T3_ADD.tsv')
    print(f"{k}\t{rows}\t{own}\t{mv}\t{dur.get(k,''):.4}\t{t3}" if k in dur else f"{k}\t{rows}\t{own}\t{mv}\t\t{t3}")
