# orec.py KIT...: ORACLE_EDITS.tsv lines for renamed rows whose candidate name (auto-re-candidates.tsv, the tracker's "catalog" column) has the stand-in shape of ns_tip.py's CAT_STANDIN; without them the pre-check stops on catalog_standin
import os,re,sys
L=os.environ['L'];os.chdir(L+'/ht')
RX=re.compile(r"(?:_[0-9a-fA-F]{8}(?![0-9a-fA-F])|FUN_|DAT_|::void |Unproven|Virtual\d+|\bT::)")
ls=open('rebuild/oracles/auto-re-candidates.tsv').read().splitlines();hd=ls[0].split('\t');C={re.sub('^0x','',l.split('\t')[0]).lower().zfill(8):dict(zip(hd,l.split('\t'))) for l in ls[1:]}
def nm(n):
    m=re.match(r'\?\?(_G|0|1)((?:\w+@)+)@',n)
    if m: c='::'.join(m[2].strip('@').split('@')[::-1]); s=c.split('::')[-1]; return c+'::'+{'0':s,'1':'~'+s,'_G':"`scalar deleting destructor'"}[m[1]]
    m=re.match(r'\?(\w+)@((?:\w+@)+)@',n)
    if m: return '::'.join(m[2].strip('@').split('@')[::-1])+'::'+m[1]
    return ''
HAND={}
f=L+'/tools/orec_names.tsv'
if os.path.exists(f): HAND=dict(l.rstrip('\n').split('\t') for l in open(f) if l.strip())
for K in sys.argv[1:]:
    p=f'{L}/in/{K}/ORACLE_EDITS.tsv';old=open(p).read().split('\n')[1:] if os.path.exists(p) else [];have={l.split('\t')[0] for l in old if l};out=[l for l in old if l]
    for l in open(f'{L}/in/{K}/HAND.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)<4 or q[0]!=q[3] or q[0] in have: continue
        c=C.get(q[0],{}).get('name','')
        if c and RX.search(c):
            n=HAND.get(q[0]) or nm(q[2]); print(K,q[0],c,'->',n or 'NO NAME: '+q[2][:100])
            if n: out.append(f'{q[0]}\tname\t{c}\t{n}')
    if out: open(p,'w').write('address\tfield\told\tnew\n'+'\n'.join(sorted(out))+'\n')
