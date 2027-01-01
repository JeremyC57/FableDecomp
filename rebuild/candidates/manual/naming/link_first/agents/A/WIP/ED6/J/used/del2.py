"""del2.py : of the functions of del1.py: copies (not the row's own) that give memory back with fewer destructor calls than Fable.exe at the home; and the ones without a home"""
import sys,os; a0=sys.argv; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from show import *
DT=lambda n: bool(re.match(r'(\{[^}]*\})?(\?\?1|\?\?_G|\?\?_E|\?\?_D)',n)); hc={}; A=[]; B=[]; cn=collections.Counter()
def homecalls(h):
    if h not in hc:
        x=side_exe(int(h,16)); c=[t for _,m,t in x if m=='call']; j=[t for _,m,t in x if m=='jmp']; hc[h]=(sum(DT(t) for t in c+j),sum(('ptr [' in t or re.match(r'e[a-ds][xip]$',t) is not None) for t in c+j),c+[t for t in j if '?' in t])
    return hc[h]
for k in '01':
    for l in open('w/J/del/F.'+k,encoding='latin1'):
        f,h,sz,ind,calls,rows=l.rstrip('\n').split('\t'); rows=rows.split(); ot=[r for r in rows if r[-1]!='*']; cn['functions']+=1
        if not ot: cn['only the own function']+=1; continue
        cn['copies']+=1; c=calls.split(' '); nd=sum(DT(x) for x in c); ho=sorted(T.get(f,()))
        if ho:
            try: r=[homecalls(x) for x in ho]
            except Exception as e: cn['home not read']+=1; print('not read',f[:80],ho,repr(e)[:80]); continue
            if all(nd+int(ind)<a+b for a,b,_ in r): A.append((f,ho[0],nd,int(ind),r[0][0],r[0][1],calls,' '.join(r[0][2]),ot)); cn['fewer']+=1
            else: cn['not fewer']+=1
        else: cn['no home']+=1; B.append((f,h,nd,int(ind),calls,ot))
print(dict(cn),sum(len(x[-1]) for x in A))
open('w/J/del/A.tsv','w').write(''.join('\t'.join(map(str,x[:-1]))+'\t'+' '.join(x[-1])+'\n' for x in A)); open('w/J/del/B.tsv','w').write(''.join('\t'.join(map(str,x[:-1]))+'\t'+' '.join(x[-1])+'\n' for x in B))
