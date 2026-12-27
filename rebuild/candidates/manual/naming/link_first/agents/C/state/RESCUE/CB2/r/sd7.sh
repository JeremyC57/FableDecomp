# sd7.sh KIT : sd6.sh on the objects that copychk.sh picked (r/KIT/cc/new, cc/head): a pick-any copy of a strong home outside the kit = CLASH, the thing step 6b stops on. Runs in go.sh after copychk; result r/KIT/sd7.out.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; K=$1; R=$L/r/$K; D=$R/sd7; export FABLE_ROOT=$S/wt_cb2_h W=$S/wt_cb2_h; cd $W
mkdir -p $D; hb=$(git rev-parse HEAD); [ "$(cat $D/BASE 2>/dev/null)" = "$hb" ] || { rm -rf "${L:?}/r/${K:?}/sd7/out"; echo $hb > $D/BASE; }   # 2026-12-26: landed objects of an older base are not taken over (00987f10 after C_PRIMTAB_2)
mkdir -p $D/kit $D/out/lv $D/out/own_head
python3 - $K <<'P'
import sys,re,os,shutil
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; K=sys.argv[1]; R=L+'r/'+K+'/'; D=R+'sd7/'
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
    if '@' not in n and not n.startswith('_$E'): n=E.get(a,'')
    if n.startswith('_$E') or E.get(a,'').startswith('_$E'): n=n if n.startswith('_$E') else E[a]   # atexit destructor of a static
    elif '@' not in n: miss.append(a); continue
    s.append('%s\t%s\tRELOCATION_MATCH\t%s'%(a,n,n)); f.append('%s\t-\t1\t-\treplace\t-'%F[a])
    c=[l for l in t.splitlines() if l.strip() and not l.strip().startswith('//')]; p=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',c[0]) if len(c)==1 else None
    ob=R+'cc/new/%s.obj'%a
    if p:
        o.append('%s\t%s'%(a,p[1])); 
        pass
    d=D+'out/lv/%s/%s/%s/'%(a[:2],a[2:4],a); os.makedirs(d,exist_ok=True)
    if os.path.exists(ob): shutil.copy(ob,d+a+'.obj')
    else: miss.append(a+' (no object)')
    if os.path.exists(R+'cc/head/%s.obj'%a): shutil.copy(R+'cc/head/%s.obj'%a,D+'out/own_head/%s.obj'%a)
for n,x in (('SELF_SYMBOLS',s),('OPTION_S',o),('FILES',f)): open(D+'kit/%s.tsv'%n,'w').write('\n'.join(x)+'\n')
print(K,'rows',len(rows),'left out',miss)
P
if [ -d $R/inc ]; then ih=$(cd $R/inc; find . -type f | sort | xargs sha1sum | sha1sum | cut -c1-12); [ "$(cat $D/INC 2>/dev/null)" = $ih ] || { rm -rf "${L:?}/r/${K:?}/sd7/out/sd"; echo $ih > $D/INC; }; export FABLE_HDR_OVERLAY=$R/inc; fi   # 2026-12-27, C_FILLINSERT_1: outside objects are read with the kit's headers, as in the gate
CENSUS_CACHE=${CENSUS_CACHE:-$S/census/cache} GATE_JOBS=1 ORPHAN_JOBS=1 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/strongdef_check.py $D/kit $D/out $(cat $R/in.txt) > $D/out.txt 2>&1
grep -vE "^warning" $D/out.txt | grep -E "clashes|new-self|0x" | cut -c1-330 | tail -40; grep "^CLASH" $D/out/STRONGDEF.txt | cut -c1-260; echo SD7 $K clashes $(grep -c "^CLASH" $D/out/STRONGDEF.txt) $(grep -c "strong-definition pre-check" $D/out.txt)
