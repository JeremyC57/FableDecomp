"""sigfix.py OUT.tsv FILE.. : puts the right text of a sigcmt.py list into the files (a draft folder's), where the old text stands whole in one comment line; the rest is printed."""
import sys,re
F={re.search(r'([0-9a-f]{8})\.cpp$',f)[1]:f for f in sys.argv[2:]}
n=0
for l in open(sys.argv[1]).read().split('\n')[1:]:
    if not l: continue
    a,ln,k,o,w=l.split('\t'); f=F.get(a)
    if not f: continue
    t=open(f,encoding='latin-1').read().split('\n'); i=int(ln)-1
    if t[i].startswith('//') and t[i].count(o)==1:
        t[i]=t[i].replace(o,w); open(f,'w',encoding='latin-1').write('\n'.join(t)); n+=1
    else: print('BY HAND',a,ln,o)
print('sigfix: %d changed'%n)
