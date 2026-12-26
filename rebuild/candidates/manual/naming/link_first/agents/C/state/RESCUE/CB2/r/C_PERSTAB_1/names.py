import re,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_1/'
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
EQ=dict(re.findall(r'(?m)^([0-9a-f]{8}) EQUAL (\S+)','\n'.join(open(R+f).read() for f in ('t1','t2','t3','t4','t5','t6','t7','t8') if __import__('os').path.exists(R+f))))
h=[];n=[]
for a in open(R+'in.txt').read().split():
    t=open(R+'e/%s.cpp'%a).read(); m=re.search(r'^// Leaf:\s*(\?\S+)',t,re.M); s=m[1] if m else None
    if a in EQ and s!=EQ[a]: print('LEAF',a,s and s[:80],'object',EQ[a][:120])
    s=EQ.get(a,s); n.append((a,s)); o=SS.get(a,'?')
    if o!=s: h.append((a,o,s,a))
open(R+'HAND0.tsv','w').write(''.join('\t'.join(map(str,x))+'\n' for x in h)); open(R+'new_names.tsv','w').write(''.join('%s\t%s\n'%x for x in n)); print(len(n),len(h))
for x in h: print(x[0],x[1][:90],'->',x[2][:90])
