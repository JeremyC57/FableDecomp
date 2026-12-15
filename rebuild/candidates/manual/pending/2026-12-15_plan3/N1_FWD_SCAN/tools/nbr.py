# nbr.py TARGET UNL_REFS : unlisted jmp bodies to TARGET with their manifest neighbours
import bisect,sys,re
R='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_names5/rebuild/'
man={}
for l in open(R+'manifest/functions.tsv'):
    p=l.split('\t')
    if re.fullmatch(r'[0-9a-f]{8}',p[0]): man[int(p[0],16)]=p[2]+'::'+p[1]
ks=sorted(man)
for l in open(sys.argv[2]):
    p=l.rstrip('\n').split('\t')
    if sys.argv[1]!='all' and p[1]!=sys.argv[1]: continue
    a=int(p[0],16); i=bisect.bisect_left(ks,a); b=ks[i-1]; n=ks[i] if i<len(ks) else 0
    print(p[0],'->',p[1],'refs',p[5],p[6],p[7],'| prev %08x %s | next %08x %s'%(b,man[b][:55],n,man.get(n,'')[:55]))
