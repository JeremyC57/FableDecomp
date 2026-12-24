"""rkpatch.py KITDIR RDIR : the patches of the kit's rows: PLAN's patch column (a patch can hold several rows, each once), else patches/<row>.patch. Stops if a group patch touches a row that is not in the kit"""
import sys,os,csv,re
K,R=sys.argv[1:]; csv.field_size_limit(10**8); rows=open(K+'/all.txt').read().split(); P={}
for p in ('PLAN.tsv','PLAN_2.tsv','EXTRA_ROWS.tsv'):
    if os.path.exists(R+'/'+p):
        for q in csv.DictReader(open(R+'/'+p),delimiter='\t',quoting=csv.QUOTE_NONE):
            if q.get('patch') and q['patch'] not in('-',''): P.setdefault(q['row'],q['patch'])
seen=[]; bad=0
for a in rows:
    o=K+'/patches/'+a+'.patch'      # my corrected text of a reader's patch goes first
    if os.path.exists(o):
        if o not in seen: seen.append(o)
        continue
    f=R+'/'+P[a] if a in P and os.path.exists(R+'/'+P[a]) else R+'/patches/'+a+'.patch'
    if not os.path.exists(f): print('no patch',a,file=sys.stderr); bad=1; continue
    if f not in seen: seen.append(f)
seen+=[K+'/patches/'+a+'.test.patch' for a in rows if os.path.exists(K+'/patches/'+a+'.test.patch')]   # tests that follow a name (et/ROW.cpp, mkt.py)
for f in seen:
    t=open(f,encoding='utf-8',errors='surrogateescape').read()
    if not f.startswith(K+'/patches/'):   # a file with a corrected patch of its own leaves the reader's group patch
        t=''.join(d for d in re.split(r'(?m)^(?=diff --git )',t) if not (re.match(r'diff --git a/\S*_([0-9a-f]{8})\.cpp ',d) and os.path.exists(K+'/patches/'+re.match(r'diff --git a/\S*_([0-9a-f]{8})\.cpp ',d)[1]+'.patch')))
        if 'diff --git' not in t: continue
    for m in re.findall(r'^diff --git a/(\S+)',t,re.M):
        r=re.findall(r'_([0-9a-f]{8})(?:_test)?\.cpp$',m)
        if not r or r[0] not in rows: print('outside',os.path.basename(f),m,file=sys.stderr); bad=1
    sys.stdout.buffer.write((t if t.endswith('\n') else t+'\n').encode('utf-8','surrogateescape'))
sys.exit(bad)
