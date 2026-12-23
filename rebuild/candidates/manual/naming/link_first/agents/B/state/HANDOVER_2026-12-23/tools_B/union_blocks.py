"""union_blocks.py BASE OUT LANE... : lanes that only insert whole blocks into BASE: put every distinct block at its place, in lane order. Prints a line for anything that is not a pure insertion."""
import sys,difflib,re
base=open(sys.argv[1]).read().split('\n'); ins={}; seen=set()
for p in sorted(sys.argv[3:],key=lambda x:int(re.search(r'_(\d+)\.h$',x)[1])):
    L=open(p).read().split('\n')
    for t,a,b,c,d in difflib.SequenceMatcher(None,base,L,autojunk=False).get_opcodes():
        if t=='equal': continue
        blk=L[c:d]
        if t!='insert' : print(p.split('/')[-1],'NOT A PURE INSERTION at base line',a+1,t); continue
        # rotate so a block starts at its own #if and ends at its #endif
        while blk and base[a-1:a]==blk[-1:] and not blk[0].startswith(('#if','//')) : blk=[blk[-1]]+blk[:-1]; a-=1
        g=next((re.sub(r'\s','',x) for x in blk if x.strip().startswith('#if')),None)   # the block's own guard: a second block under the same guard is the same device
        if blk not in ins.setdefault(a,[]) and g not in seen: ins[a].append(blk)
        if g and 'FABLE_RETAIL' in g: seen.add(g)
out=[]
for i in range(len(base)+1):
    for blk in ins.get(i,[]): out+=blk
    if i<len(base): out.append(base[i])
open(sys.argv[2],'w').write('\n'.join(out))
d=0
for n,l in enumerate(out,1):
    if re.match(r'\s*#\s*if',l): d+=1
    elif re.match(r'\s*#\s*endif',l): d-=1
    if d<0: print('unbalanced #endif at line',n); break
if d>0: print('unclosed #if',d)
