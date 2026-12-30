"""loc.py: README table of the local classes that stay although an engine header has the name; the reasons are the measured tries of 29 December (lc/)"""
import sys,re,subprocess
R=[l.rstrip('\n').split('\t') for l in open('stay.tsv') if l.strip()]
C=open('classes_left.tsv').read().split('\n')          # lc/count.py: ROW<TAB>CLASS of every local class with a shared header in src
have={tuple(l.split('\t')) for l in C if l}; say=set()
for r,c,_ in R:
    for x in c.split(): say.add((r,x))
I=[l.rstrip('\n').split('\t') for l in open('stay_inner.tsv') if l.strip()]     # classes that a header of another name holds (other.py lists them)
assert have==say,('in src, not in stay.tsv',sorted(have-say),'in stay.tsv, not in src',sorted(say-have))
out=['| Row | Class that stays | Why |','|---|---|---|']
for r,c,_ in I:
    for x in c.split():
        assert re.search(r'^\s*(class|struct) %s\b'%x,open(f'src/{r}.cpp',encoding='latin-1').read(),re.M),(r,x); say.add((r,x))
R=sorted(R+I,key=lambda x:x[0])
for r,c,w in R: out.append(f'| 0x{r.upper()} | {", ".join("`%s`"%x for x in c.split())} | {w} |')
open('loc.md.txt','w').write('\n'.join(out)+'\n'); print(len({r for r,_,_ in R}),'rows',len(say),'classes stay')
