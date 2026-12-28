src=open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/na/an4.py').read().replace("exec(open(","exec(open(",1)
import io,contextlib
exec(src.replace('pr=builtins.print','pr=lambda *a,**k:None'))
D=W+'/'+os.environ['D']+'/'
def w(n,h,L):
    open(D+n,'w').write(h+'\n'+''.join('\t'.join(map(str,x))+'\n' for x in L))
def cat(t):
    h=self_[t];eh=ev(h,t);u=[s for s in P[t] if s!=h];best=[s for s in u if ev(s,t) in('pdb','lib')]
    return 1 if eh in('pdb','lib','pdb-placed') else 2 if best else 3 if eh=='std' else 4 if eh=='desc' else 5
L=collections.defaultdict(list)
for t in sorted(bad):
    for s,c in sorted(P[t].items()):
        if s!=self_[t]: L[cat(t)].append((t,ev(self_[t],t),self_[t],ev(s,t),s,len(c),','.join(sorted(c)[:6])))
for k,n in {1:'1_FIX_USERS',2:'2_FIX_HOME',3:'3_STL_USERS',4:'4_FOLLOW_BEST_GUESS',5:'5_DECIDE'}.items(): w(n+'.tsv','address\thome_evidence\thome_name\tused_evidence\tused_name\tusing_rows\tfirst_six_rows',L[k])
w('6_DATA.tsv','address\tevidence\tname\tusing_rows\tfirst_six_rows',[(t,ev(s,t),s,len(c),','.join(sorted(c)[:6])) for t in sorted(D2) for s,c in sorted(P[t].items())])
w('8_PLACEHOLDERS.tsv','address\tkind\tname\tusing_rows',[(t,'function' if t in R else 'data',s,len(P.get(t,{}).get(s,()))) for t,s in sorted(pl)])
nr=set(near);w('9_NO_SOURCE.tsv','address\tkind\tname\tpdb_has_same_class_and_name',[(t,'function' if t in R else 'data',s,'yes' if (t,s) in nr else '') for t,s in sorted(rest)])
w('11_SHARED_NAMES.tsv','name\tevidence\trows',[(s,ev(s,sorted(v)[0]),','.join(sorted(v))) for s,v in sorted(sh.items())]+[(s,'used for several addresses',','.join(sorted(v))) for s,v in sorted(vt.items())])
