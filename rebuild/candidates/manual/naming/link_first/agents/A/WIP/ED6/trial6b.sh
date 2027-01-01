#!/bin/bash
# trial6b.sh PART : step 6b (strongdef_check.py) on the stage w/PART before any build. Folder lanes/ED2/trialPART (mine, made new each time). Runs from the clean wt_ed2.
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; P=$1; D=$N/w/$P; T=$S/lanes/ED2/trial$P; X=$S/lanes/ED2/kit_C_ONE_$P
rm -rf "$S/lanes/ED2/trial${P:?}"; mkdir -p $T/kit/stage $T/out/own_head; cp -r $D/rebuild $T/kit/stage/; cp $D/rows $T/kit/rows.txt
for f in T3_ADD.tsv DIFFCOPY_OK.txt DIFFCOPY_REF.tsv; do [ -f $X/extra/$f ] && cp $X/extra/$f $T/kit/; [ -f $X/harmless/$f ] && cp $X/harmless/$f $T/kit/; done
python3 - $P $T <<'P'
import sys,os,re,glob,shutil,hashlib
S=os.environ['S']; N=os.environ['N']; p,t=sys.argv[1:3]; W=S+'/wt_ed2/'
leaf=lambda f: next((l[8:].split()[0] for l in open(f,encoding='latin1') if l.startswith('// Leaf:') and l[8:].split()),'')
hd={l.split('\t')[0].lower().replace('0x',''):l.split('\t')[1].strip() for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1') if '\t' in l}; o=[]; F=['path\tsha1']
for a in open(N+'/w/%s/rows'%p).read().split():
    f=glob.glob(N+'/w/%s/rebuild/src/compiled/*/*/*_%s.cpp'%(p,a))[0]; h=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; n=leaf(f); m=hd.get(a) or leaf(h)
    if n and n!=m: o.append('\t'.join((a,n,'RELOCATION_MATCH',n)))
    d=t+'/out/lv/%s/%s/%s/'%(a[:2],a[2:4],a); os.makedirs(d); shutil.copy(N+'/w/%s/on/obj/%s.obj'%(p,a),d); shutil.copy(N+'/w/%s/oh/obj/%s.obj'%(p,a),t+'/out/own_head/')
open(t+'/kit/SELF_SYMBOLS.tsv','w').write('address\tsymbol\tgrade\tleaf\n'+''.join(x+'\n' for x in o))
for r,_,fs in os.walk(t+'/kit/stage'):
    for x in fs: q=r+'/'+x; F.append(q[len(t+'/kit/stage/'):]+'\t'+hashlib.sha1(open(q,'rb').read()).hexdigest())
open(t+'/kit/FILES.tsv','w').write('\n'.join(F)+'\n'); open(t+'/kit/OWNERS.tsv','w').write('')
O=['thin\tparent']
for a in open(N+'/w/%s/rows'%p).read().split():
    s=open(glob.glob(N+'/w/%s/rebuild/src/compiled/*/*/*_%s.cpp'%(p,a))[0],encoding='latin1').read(); c=[l for l in re.sub(r'/\*.*?\*/','',s,flags=re.S).split('\n') if l.strip() and not l.strip().startswith('//')]
    m=len(c)==1 and re.match(r'\s*#\s*include\s*"\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"\s*$',c[0])
    if m: O.append(a+'\t'+m.group(1))
open(t+'/kit/OPTION_S.tsv','w').write('\n'.join(O)+'\n'); print('thin rows',O[1:])
print('trial kit:',len(o),'own names change')
P
cd $S/wt_ed2; git status --porcelain -- rebuild tools | head -2; CENSUS_CACHE=$S/census/cache nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/strongdef_check.py $T/kit $T/out $(cat $D/rows) 2>&1 | tail -12 | cut -c1-330
