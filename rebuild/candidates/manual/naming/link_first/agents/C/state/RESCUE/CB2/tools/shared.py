"""shared.py GOODA GOODB RDIR : old and new names that rows of both lists have in PLAN.tsv, and definitions/callers in patches: a name removed in one patch list and in the other"""
import sys,csv,os,re
csv.field_size_limit(10**8); A,B,R=sys.argv[1:]; P={}
for p in ('PLAN.tsv','PLAN_2.tsv','EXTRA_ROWS.tsv'):
    for q in csv.DictReader(open(R+'/'+p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE): P.setdefault(q.get('row') or q.get('address'),q)
def col(f):
    d={}
    for a in {l.split()[0] for l in open(f) if l.strip() and l[0]!='#'}:
        q=P.get(a,{})
        for c in ('old_names','new_names'):
            for n in re.split(r' \| | ; |\s+',q.get(c) or ''):
                if n[:1] in '?_@' and len(n)>3: d.setdefault((c,n),set()).add(a)
    return d
a,b=col(A),col(B)
for k in sorted(set(a)&set(b)): print(k[0],k[1][:200],'A',sorted(a[k]),'B',sorted(b[k]))
