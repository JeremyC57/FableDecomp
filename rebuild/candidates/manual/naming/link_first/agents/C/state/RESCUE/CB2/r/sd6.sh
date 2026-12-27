# sd6.sh KIT : A's strongdef_check.py (gate step 6b) on the trial objects of r/KIT, in wt_cb2_h. Result r/KIT/sd6/out.txt. Run it through tq.txt ("! bash ../sd6.sh KIT").
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; K=$1; R=$L/r/$K; D=$R/sd6; export FABLE_ROOT=$S/wt_cb2_h W=$S/wt_cb2_h; cd $W
mkdir -p $D/kit $D/out/lv $D/out/own_head
python3 - $K <<'P'
import sys,re,os,shutil
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; K=sys.argv[1]; R=L+'r/'+K+'/'; D=R+'sd6/'
rows=open(R+'in.txt').read().split(); H={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); H.setdefault(q[0],q[1] if len(q)>1 else '')
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
H.update({_a:_n for _a,(_o,_n) in hand0.own(R).items()})
F={re.search(r'([0-9a-f]{8})\.cpp',l)[1]:l.strip() for l in open(L+'r/files.txt') if re.search(r'([0-9a-f]{8})\.cpp',l)}
E=dict(re.findall(r'(?m)^([0-9a-f]{8}) EQUAL (\S+)',open(R+'try.out',errors='replace').read())) if os.path.exists(R+'try.out') else {}
s=[];o=['thin\tparent'];f=['staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1']; miss=[]
for a in rows:
    t=open(R+'e/%s.cpp'%a,encoding='latin-1').read(); m=re.search(r'^// Leaf:\s*(\S+)',t,re.M)
    n=H.get(a) or (m[1] if m else '')
    if '@' not in n: n=E.get(a,'')
    if '@' not in n: miss.append(a); continue
    s.append('%s\t%s\tRELOCATION_MATCH\t%s'%(a,n,n)); f.append('%s\t-\t1\t-\treplace\t-'%F[a])
    c=[l for l in t.splitlines() if l.strip() and not l.strip().startswith('//')]; p=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',c[0]) if len(c)==1 else None
    ob=R+'e/%s.obj'%a
    if p:
        o.append('%s\t%s'%(a,p[1])); 
        if os.path.exists(R+'e/%s.obj'%p[1]): ob=R+'e/%s.obj'%p[1]
    d=D+'out/lv/%s/%s/%s/'%(a[:2],a[2:4],a); os.makedirs(d,exist_ok=True)
    if os.path.exists(ob): shutil.copy(ob,d+a+'.obj')
    else: miss.append(a+' (no object)')
    if os.path.exists(R+'cmp/%s.head.obj'%a): shutil.copy(R+'cmp/%s.head.obj'%a,D+'out/own_head/%s.obj'%a)
for n,x in (('SELF_SYMBOLS',s),('OPTION_S',o),('FILES',f)): open(D+'kit/%s.tsv'%n,'w').write('\n'.join(x)+'\n')
print(K,'rows',len(rows),'left out',miss)
P
CENSUS_CACHE=${CENSUS_CACHE:-$S/census/cache} GATE_JOBS=1 ORPHAN_JOBS=1 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/strongdef_check.py $D/kit $D/out $(cat $R/in.txt) > $D/out.txt 2>&1
grep -vE "^warning" $D/out.txt | grep -E "clashes|new-self|0x" | cut -c1-330 | tail -40; echo SD6_DONE $K
