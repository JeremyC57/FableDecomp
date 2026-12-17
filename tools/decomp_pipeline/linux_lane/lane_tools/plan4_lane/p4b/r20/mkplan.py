import json,re,collections
S='/tmp/claude-0/s/998039617953/scratchpad'
r=json.load(open(S+'/census/out/census/_obj_rec.json'))
full={}
for l in open(S+'/wt_p4b20/ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    f=l.split('\t'); full.setdefault(f[0].replace('/','\\').split('\\')[-1].lower(),f[0])
pin={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('pin20.tsv')}
o=open('a/plan.tsv','w')
for l in open('pilot.tsv'):
    a,t=l.split(); p=pin[a]
    m=re.match(r'([0-9a-f]{8}):(\d+)-([0-9a-f]{8}):(\d+)',p[5]); lo,ilo,hi,ihi=m.groups()
    nph,nfree=p[3].split('/')
    # ordinal of T's dtor in the module
    k=[x for x in open(S+'/p4b/r20/scope20.tsv') if x.startswith(a)][0].rstrip('\n').split('\t')[4]
    ordn=re.search(re.escape(t)+r':fw(\d+)',k).group(1)
    o.write('\t'.join([a,t,full[p[2]],lo,ilo,hi,ihi,ordn,nph,nfree,r[lo]['pdb_spelling'],r[hi]['pdb_spelling']])+'\n')
