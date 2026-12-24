# leafchk.py KIT : each "// Leaf: ?..." line of the kit stage against the row's own symbol in SELF_SYMBOLS.tsv
import sys,re,os
X='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/'+sys.argv[1]; own={}
for l in open(X+'/SELF_SYMBOLS.tsv'):
    r=l.rstrip('\n').split('\t')
    if len(r)>1: own[r[0]]=r[1]
n=b=0
for d,_,fs in os.walk(X+'/stage/rebuild/src'):
    for f in fs:
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if not m: continue
        t=open(d+'/'+f,encoding='utf-8',errors='replace').read()
        for q in re.findall(r'(?im)^\s*// ?leaf:? *(\?\S+)',t):
            n+=1
            if q.rstrip('.,;')!=own.get(m[1]): b+=1; print(m[1],'LEAF',q[:200],'OWN',own.get(m[1],'')[:200])
print('leaf lines',n,'different',b)
