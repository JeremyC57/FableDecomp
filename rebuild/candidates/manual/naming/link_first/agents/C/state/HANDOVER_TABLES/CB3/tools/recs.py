# recs.py KIT: record lines of renamed rows: Module and candidate name that keep the old class, descriptive lines to delete; writes CATALOG_EDITS, ORACLE_EDITS, DESCRIPTIVE into in/KIT
import os,re,sys,subprocess
sys.path.insert(0,os.environ['N']); os.chdir(os.environ['W']); import census_pairs as CP; L=os.environ['L']; I=L+'/in/'+sys.argv[1]
ent=CP.catalog('.'); new={}
for l in open(I+'/HAND.tsv').read().splitlines()[1:]:
    c=l.split('\t')
    if c[0]==c[3]: new[c[0]]=(c[1],c[2])
f='rebuild/oracles/auto-re-candidates.tsv'
ls=open(f).read().splitlines(); hd=ls[0].split('\t'); C={re.sub('^0x','',l.split('\t')[0]).lower().zfill(8):dict(zip(hd,l.split('\t'))) for l in ls[1:]}
desc={}
for l in open('rebuild/oracles/descriptive_names.tsv'):
    c=l.rstrip('\n').split('\t'); desc.setdefault(c[0],[]).append(c)
def nm(n):
    if '?$CIntelligentPointer@$$CBVCThing' in n: return 'CIntelligentPointer<const CThing>','CIntelligentPointer<const CThing>::CIntelligentPointer<const CThing>'
    if 'CParticleUpdateParamCallback@KK' in n:
        c='NParticleEngine::CParticleUpdateParamCallback<unsigned long, unsigned long>'; return c,c+'::'+("`scalar deleting destructor'" if n[2:4]=='_G' else 'CParticleUpdateParamCallback<unsigned long, unsigned long>')
    m=re.match(r'\?\?(_G|0|1)((?:\w+@)+)@',n)
    if m:
        c='::'.join(m[2].strip('@').split('@')[::-1]); s=c.split('::')[-1]; return c,c+'::'+{'0':s,'1':'~'+s,'_G':"`scalar deleting destructor'"}[m[1]]
    m=re.match(r'\?+(\w+)@((?:\w+@)+)@',n); c='::'.join(m[2].strip('@').split('@')[::-1]); return c,c+'::'+m[1]
ce,oe,de=[],[],[]
for r,(o,n) in new.items():
    cl,q=nm(n); M=ent[r].get('Module',''); c=C.get(r,{}).get('name','')
    if M!=cl: ce.append((r,'Module',M,cl))
    if c and c!=q: oe.append((r,'name',c,q))
    for d in desc.get(r,[]):
        if d[1]!=n: de.append(('delete',r,d[1],'both PDBs name the function','was:'+d[1]))
for f,h,x in(('CATALOG_EDITS','address\tfield\told\tnew',ce),('ORACLE_EDITS','address\tfield\told\tnew',oe),('DESCRIPTIVE','action\taddress\tsymbol\tbasis\tnote',de)):
    print('==',f); [print(*y,sep='\t') for y in x]
    if x: open(f'{I}/{f}.tsv','w').write(h+'\n'+''.join('\t'.join(y)+'\n' for y in x))
