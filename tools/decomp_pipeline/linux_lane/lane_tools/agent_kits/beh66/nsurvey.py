import os,re,subprocess,glob
W=os.environ['W']; EXE=os.environ['FABLE_EXE']
P='/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv'
for l in open(P):
    r=l.rstrip('\n').split('\t')
    if not r[2].startswith('NScript'): continue
    a,n,full,ctor,hdr=r[0],int(r[1]),r[2],r[6],r[11]; cls=full.split('::')[-1]
    landed=bool(glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp'))
    dis=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{a}',f'--stop-address=0x{int(a,16)+n:x}',EXE],capture_output=True,text=True).stdout
    ins=[x.split('\t')[-1].strip() for x in dis.splitlines() if re.match(r'\s+[0-9a-f]+:\t',x)]
    shape='call' if any(i.startswith('call') and i.endswith(ctor.lstrip('0')) for i in ins) and not any('DWORD PTR [esi]' in i for i in ins) else 'inlvt'
    cf=glob.glob(f'{W}/rebuild/src/compiled/{ctor[:2]}/{ctor[2:4]}/*_{ctor}.cpp')
    ss=[x.split('\t')[1] for x in open(W+'/rebuild/oracles/self_symbols.tsv') if x.startswith(ctor+'\t')]
    hinfo=''
    if hdr:
        t=open(f'{W}/rebuild/include/{hdr}').read()
        hinfo=('Alloc' if re.search(r'CScriptBase\s*\*\s*\w*\s*Alloc',t) else '-')+'/'+('ctor' if re.search(cls+r'\s*\(\s*(class\s+)?CScriptDataBase',t) else '-')
    print(a,n,cls,shape,'landed' if landed else '',ctor,ss[0] if ss else '?',hdr or 'NOHDR',hinfo)
