"""scan3.py LIST OUT : every function copy in the objects of LIST that has a home in Fable.exe (self_symbols, reloc_bindings, Leaf lines), compared as scan.py does it; PAIRS.tsv gives the December word.
OUT.tsv: home row function December part state used chain size text  (equal and unused copies are only counted, but every pair of PAIRS.tsv gets its line); columns named as in SCAN.tsv so that the other scripts read it"""
import sys,os,csv; X=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); import scan; from scan import *
PP=collections.defaultdict(dict)
for r in csv.DictReader(open(L7+'PAIRS.tsv',encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE): PP[r['row']][r['home'],ah(r['function'])]=(r['December'],r['part'],r['function'])
out=['\t'.join(('home','row','function_RS4','December','part','name_now','state','used_now','chain','size','text','listed'))]; cn=collections.Counter(); nohome=collections.Counter(); OD=os.environ.get('ODIR',L7+'w/used/obj')
for a in open(X[0]).read().split():
    p=OD+'/%s.obj'%a
    if not os.path.exists(p): cn['NO OBJECT']+=1; [out.append('\t'.join((h,a,f,*v[:2],'','no object','','','','','y'))) for (h,g),v in PP[a].items() for f in(v[2],)]; continue
    o=Ob(p); own=LEAF.get(a)
    if own not in o.fn: own=next((x for x,(k,v,c) in o.fn.items() if c==2 and len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs'),None)
    s=o.reach(own) if own in o.fn else {}; done=set()
    for n in o.fn:
        H=sorted(T.get(n,())); k=o.fn[n][0]
        if not H:
            if k in s and n!=own: nohome['used without a home']+=1
            continue
        if n==own and a in H: continue
        L=[h for h in H if (h,n) in PP[a]]; us='no own function' if own not in o.fn else 'no'; ch=''
        if k in s:
            c=[]; j=k
            while j is not None: c.append(o.name(j)[:60]); j=s[j]
            us='by the row' if len(c)==2 else 'through others'; ch=' <- '.join(c[1:])
        R=[(h,)+compare(o,n,h) for h in H]; eq=[x for x in R if x[1]=='equal']; best=eq[0] if eq else next((x for x in R if x[0] in L),sorted(R,key=lambda x:(x[1]=='differs',x[0]))[0]); cn[best[1],us,'listed' if L else 'not listed']+=1
        for h in (L or ([best[0]] if best[1]!='equal' and us!='no' else [])):
            d=PP[a].get((h,n),('not listed','-',n)); done.add((h,n)); out.append('\t'.join((h,a,n,d[0],d[1],'same',best[1],us,ch,str(len(o.code(n)[0])),best[2].replace('\t',' ')[:900],'y' if L else 'n')))
    for (h,n),v in PP[a].items():
        if (h,n) not in done: out.append('\t'.join((h,a,v[2],v[0],v[1],'','gone' if n not in o.fn else 'no home now','','','','','y')))
open(X[1],'w',encoding='latin1',errors='replace').write('\n'.join(out)+'\n'); [print(n,*k if isinstance(k,tuple) else [k]) for k,n in cn.most_common()]; print(dict(nohome))
