# badslots.py KIT : wrong slots of the own class tables in the Alloc objects (r/KIT/vt6/now_*), with the home's name -> r/KIT/bad.tsv (class, header, Alloc row, slot, address, bound name, home name, kind)
import re,sys,os,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; R=S+'lanes/CB2/r/%s/'%K; out=[]
for l in open(R+'classes.tsv'):
    c=l.rstrip('\n').split('\t'); nm='CAIStateGroup_'+c[5]; f=R+'vt6/now_%s.txt'%c[1]
    if not os.path.exists(f): print('no vt6',c[1]); continue
    cur=''
    for x in open(f):
        m=re.match(r'\S+\.obj (\?\?_7\S+) retail',x)
        if m: cur=m[1]; continue
        m=re.match(r'\s+(\d+) (BAD|\S*NO\S*) (\w+) (\S+)(?: want (\S+))?',x)
        if m and m[2]!='OK':
            w=m[5] or ''; ok=re.match(r'\?\w+@%s@@[MU][AB]E'%re.escape(nm),w)
            out.append((nm,cur,c[1],m[1],m[3],m[4],w,'declare' if ok else 'HOME NAME'))
open(R+'bad.tsv','w').write('\n'.join('\t'.join(x) for x in out)+'\n')
cl=sorted({x[0] for x in out}); hn=[x for x in out if x[7]!='declare']
print(K,'classes with wrong slots',len(cl),'slots',len(out),'homes with another name',len({x[4] for x in hn}))
for x in hn: print('  ',x[0][14:],'slot',x[3],x[4],x[5][:70],'| home',x[6][:110])
