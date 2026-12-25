"""rkout.py KITDIR RDIR... : for the rows named in OUT/HOME lines of rk2.txt: does a reader's patch exist, its state, kit and header"""
import sys,re,os,csv,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; csv.field_size_limit(10**8); inf={}
for r in ('R2','R3','R4','R5','R6'):
    d=S+'/r2/'+r
    for p in ('PLAN.tsv','PLAN_2.tsv','EXTRA_ROWS.tsv','PLAN_COMPILED.tsv','PLAN_REST.tsv'):
        if not os.path.exists(d+'/'+p): continue
        q=list(csv.reader(open(d+'/'+p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE)); h=q[0]
        for x in q[1:]:
            x=dict(zip(h,x)); inf.setdefault(x.get('row') or x.get('address'),[]).append('%s %s %s kit=%s hdr=%s first=%s patch=%s'%(r,p[:-4],x.get('state'),x.get('kit','-'),x.get('header_first','')[-60:],x.get('must_land_first','')[:40],os.path.basename(x.get('patch') or '-')))
seen=set()
for l in open(sys.argv[1]+'/rk2.txt'):
    if l[:4] not in('OUT ','HOME','HALF'): continue
    rows=re.findall(r'\b00[0-9a-f]{6}\b',l.split('|')[-1]) if l[:4]!='HOME' else [l.split()[1]]
    for a in rows:
        if a in seen: continue
        seen.add(a); print(l.split()[0],l.split()[1],a,' ## '.join(inf.get(a,['-'])))
