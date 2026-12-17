import csv,collections,glob,hashlib,os,sys,re
S=os.environ['S']; R=os.getcwd()
fam=sys.argv[1]; files=sys.argv[2:]
op={}
for r in csv.DictReader(open(S+'/p4b/open_now/OPEN.tsv'),delimiter='\t'): op[r['target']]=r
res=set(l.split('\t')[0].lower() for l in open('rebuild/candidates/manual/naming/plan5/RESERVED.tsv'))
tb=collections.defaultdict(set); want=set()
rows=[r for f in files for r in csv.DictReader(open(f),delimiter='\t') if r['address'] in op]
want={r['address'] for r in rows}
for r in csv.reader(open('rebuild/oracles/reloc_bindings.tsv'),delimiter='\t'):
    if len(r)>1 and r[1] in want: tb[r[1]].add(r[0])
c=collections.Counter(); out=open(S+'/p4b/r21/scope_%s.tsv'%fam,'w')
for r in rows:
    a=r['address']; o=op[a]; src=o['source']
    p=glob.glob('rebuild/src/*/'+src) if src else []
    self=''; grade=''
    if p:
        h=hashlib.sha1(open(p[0],'rb').read()).hexdigest(); cp='%s/census/cache/%s.%s.tsv'%(S,a,h)
        if os.path.exists(cp):
            l=open(cp).readline().rstrip('\n').split('\t'); grade=l[1]; self=l[4] if len(l)>4 else ''
        else: grade='nocache'
    else: grade='nosrc'
    t=tb[a]; others=t-{self}
    if a in res: k='reserved'
    elif grade in('nocache','nosrc'): k=grade
    elif not self: k='noself_'+grade
    elif self in t and len(t)==1: k='A_self_eq_table_only'
    elif self in t: k='B_self_in_table_plus%d'%len(others)
    else: k='C_self_not_in_table_%d'%len(t)
    c[(r['kind'],k)]+=1
    out.write('\t'.join([a,r['group'],r['kind'],k,grade,self]+sorted(t))+'\n')
for k,v in sorted(c.items()): print(k,v)
