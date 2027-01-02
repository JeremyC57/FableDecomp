"""copies7.py KIT OBJDIR : retail's copies stay (owner, 2 January 2027). For every thin row: each function that its own file defines at the head and that goes with the kit, and the addresses at which its name stands in Fable.exe."""
import sys,os; KIT,FR=sys.argv[1:3]; os.environ['LIB']='1'; sys.argv=['x','w/UN/ctl']; exec(open('w/J/unitgen.py').read().replace("SRC_=open('w/J/dbltab.py').read()","SRC_=open('w/J/dbltab.py').read().replace(\"for k,p in (\",\"for k,p in (('fresh','%s/%%s.obj'%%u),\")"%FR))
G=[l.rstrip('\n').split('\t') for l in open('w/UN/%s.pick.tsv'%KIT)]; n=s=0; bad=[]; N=set(); shared=[]; none=[]; rows=0; noadr=set(); L=[]
for g in G:
    U=[g[0]]+g[1].split(); o=ob(g[0]); h=collections.defaultdict(list)
    for a in U:
        f=own_(o,a); rows+=1; (h[f].append(a) if f and compare(o,f,a)[0]=='equal' else none.append(a))
    shared+=[x for x in h.values() if len(x)>1]
    for a in g[1].split():
        for f in goes(a):
            n+=1; N.add(f); k=sorted(addresses(f)); s+=syms(OP[a])[0][f][0] in(0,1); noadr|={f} if not k else set(); L.append((a,f,' '.join(k) or '-')); bad+=[(a,f,k)] if len(k)>1 else []
print('%d rows; rows without a function of their own in the unit, equal to Fable.exe: %d; rows that share one: %d'%(rows,len(none),len(shared)))
print('functions that go out of the thin files: %d definitions (%d strong) of %d names; names that stand at two or more addresses in Fable.exe: %d; names without an address: %d'%(n,s,len(N),len({b[1] for b in bad}),len(noadr)))
for b in bad+none+shared: print('BAD',b)
for l in L: print(*l,sep='\t')
