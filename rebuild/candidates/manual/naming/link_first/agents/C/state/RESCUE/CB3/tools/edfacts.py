# edfacts.py KIT: per row with a new own name: PDB sets that hold it (and the ??_E form), direct callers in Fable.exe, class tables that hold the address, landed parent, bytes
import os,sys,re,glob,struct,subprocess
L=os.environ['L']; os.chdir(os.environ['W']); sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/pk_all']; import pk_all as P
I=f'{L}/in/{sys.argv[1]}'; G='ghidra_out/'; N={k:{t for l in open(G+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1]=='?'} for k,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv'),('Ego_d','egod_carved_names.tsv'))}
H=[l.split('\t') for l in open(I+'/HAND.tsv').read().split('\n')[1:] if l]; S=[h for h in H if h[0]==h[3]]
b=open(os.environ['FABLE_EXE'],'rb').read(); ex=subprocess.run(['python3',L+'/tools/callers.py']+[h[0] for h in S],capture_output=True,text=True).stdout
C={}
for l in ex.split('\n'):
    m=re.match(r'0x([0-9a-f]+) (.*)',l)
    if m: C['%08x'%int(m[1],16)]=re.findall(r"'0x([0-9a-f]+)'",m[2])
for a,o,n,_ in S:
    src=open(f'{I}/src/{a}.cpp').read(); p=re.findall(r'\.\./src/compiled/\S+_([0-9a-f]{8})\.cpp',src)
    pd=[k for k in N if n in N[k]]; pe=[k for k in N if n.startswith('??_G') and n.replace('??_G','??_E',1) in N[k]]
    w=struct.pack('<I',int(a,16)); T=[]; i=b.find(w)
    while i>=0: T.append(i); i=b.find(w,i+1)
    print('\t'.join((a,p[0] if p else '-','+'.join(pd) or '-','+'.join(pe) or '-',' '.join(C.get(a,['?'])) or 'none',str(len(T)),o,n)))
