"""desc.py: kit name lines -> k/KIT/DESCRIPTIVE.tsv and names.tsv (spec lines)"""
import os,re,glob,subprocess
L=os.environ['L']; D=L+'/v12/pk4/'; H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]; K='C_PKTABLES_4'
Q=[l.rstrip('\n').split('\t') for l in open(D+'hand2.tsv')]; S=[(q[0],q[1],q[2]) for q in Q if q[0]==q[3] and q[1]!=q[2] and q[0]<'01200000']
DN={l.split('\t')[0].replace('0x','').lower():l.split('\t')[1] for l in open(H+'/rebuild/oracles/descriptive_names.tsv',encoding='utf-8') if '\t' in l}
und=subprocess.run(['python3','-c','1'])
SDK={'CSalBufferBase':'SalBufferBase.obj','CSalBuffer':'SalBuffer.obj','CCodaRefCounter':'RefCounter','CSalOpenALBuffer':'SalOpenALBuffer.obj'}
def dem(n):
    m=re.match(r'\?\?([01]|_G|_E)(\?\$PKCOneShotQueue@[VU](\w+)@@|\w+)@(LHA@)?@',n)
    if m:
        c='PKCOneShotQueue<%s>'%m[3] if m[3] else ('LHA::' if m[4] else '')+m[2]; b='PKCOneShotQueue' if m[3] else m[2]
        return c,{'0':b,'1':'~'+b,'_G':"`scalar deleting destructor'",'_E':"`vector deleting destructor'"}[m[1]]
    m=re.match(r'\?(\w+)@(\?\$PKCOneShotQueue@[VU](\w+)@@|\w+)@(LHA@)?@',n)
    if m: return ('PKCOneShotQueue<%s>'%m[3] if m[3] else m[2]),m[1]
    m=re.match(r'\?(\w+)@@Y',n); return 'global',m[1]
de=['action\taddress\tsymbol\tbasis\tnote']; sp=[]
tab={}
for f in glob.glob(L+'/v12/kt/C_PKTABLES_4.new.txt'):
    for l in open(f):
        m=re.match(r'\s+(\d+) \w+ ([0-9a-f]{8}) ',l)
        if 'retail 012' in l: t=re.search(r'retail (\w+)',l)[1]
        elif m: tab.setdefault(m[2],set()).add('slot %s of table 0x%s'%(m[1],t.upper()))
for a,o,n in S:
    c,f=dem(n); base=c.split('<')[0]
    s=open(D+'src/%s.cpp'%a).read(); w=[l for l in s.split('\n') if l.startswith('//') and not re.match(r'// (Leaf|Flags|Naming|Retail|Name|Thin|TU|Option|Table|Identity)',l)]
    role=(re.sub(r'^// ','',w[0]) if w else ''); role=role.split(' -- ',1)[-1]; role=re.sub(r'\s+',' ',role)[:150].rstrip()
    if re.search(r'Vtable|CVtable_|_[0-9a-f]{8}|vtable \(0x|Unproven',role) or 'Thin row' in role: role=f+' of '+c
    sl=', '.join(sorted(tab.get(a,())))
    if base in SDK or n.startswith('?Coda'): b,x='one-source:gamecoda-sdk','GameCODA SDK 2.10 CODAApi.lib, %s: %s'%(SDK.get(base,'CODA buffer functions'),n)
    elif c=='LHA::CAllocator': b,x='best-evidence:pdb-type-record+vtable-slot','class LHA::CAllocator with its three virtual functions in the type records of Ego_r.pdb and FableWin.pdb, RTTI .?AVCAllocator@LHA@@'
    elif base=='CDefaultAllocator' and f in('Malloc','Free'): b,x='best-evidence:pdb-type-record+vtable-slot','%s is a virtual function of the base LHA::CAllocator in Ego_r.pdb and FableWin.pdb; the class name is descriptive (libpk, no PDB or RTTI)'%f
    else: b,x='style','libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d'
    x+='; '+(sl+'; ' if sl else '')+role
    old=DN.get(a)
    de.append('\t'.join(('replace' if old else 'add',a,n,b,x+('; was:'+old if old else ''))))
    sp.append('\t'.join((a,c,f,x[:230]+'; the compiled name of the row is '+n)))
for a in DN:   # a line of HEAD whose symbol the kit keeps
    pass
open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w').write('\n'.join(de)+'\n'); open(D+'names.tsv','w').write('\n'.join(sp)+'\n'); print(len(de)-1,'lines')
