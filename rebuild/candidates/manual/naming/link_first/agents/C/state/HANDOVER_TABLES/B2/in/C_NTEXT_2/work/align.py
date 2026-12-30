"""align.py HEADDIR KITDIR: section alignment of the own function of every row, HEAD's object against the kit's, and what Fable.exe shows (address mod 16, bytes before the function)"""
import re,sys,struct,glob,os
B='SCRATCH/lanes/CD2/nt2/'; sys.path[:0]=[B+'../x5']; import fn
NM=dict(l.rstrip('\n').split('\t')[:2] for l in open(B+'names.tsv')); z=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',s); M=re.compile(r'^\s*#\s*pragma\s+optimize\s*\([^)]*\)',re.M)
def al(o,n):
    b=open(o,'rb').read(); ns,=struct.unpack_from('<H',b,2); sp,k=struct.unpack_from('<II',b,8); st=sp+18*k; i=0
    while i<k:
        x=b[sp+18*i:sp+18*i+18]; m=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); s,=struct.unpack_from('<h',x,12)
        if s>0 and z(m)==z(n): f,=struct.unpack_from('<I',b,20+40*(s-1)+36); return 1<<(((f>>20)&15)-1),struct.unpack_from('<I',b,20+40*(s-1)+16)[0]
        i+=1+x[17]
    return None,None
bad=ch=hd=0
print('row\tnew mode line\talignment HEAD\talignment kit\taddress mod 16\tbytes before in Fable.exe\tverdict')
for r in open(B+'rows.txt').read().split():
    new=[x for x in M.findall(open(B+f'src/{r}.cpp',encoding='latin-1').read())]; old=M.findall(open(B+f'head/{r}.cpp',encoding='latin-1').read())
    more=len(new)>len(old) or any(new.count(x)>old.count(x) for x in new); h,_=al(f'{sys.argv[1]}/{r}.obj',NM[r]); k,sz=al(f'{sys.argv[2]}/{r}.obj',NM[r]); v=int(r,16); pre=fn.rd(v-4,4)
    f=k is not None and v%k==0
    if k==h: w='same' if f else 'same, the address does not fit (as at HEAD)'; ch+=0; hd+=not f
    else: ch+=1; w=('%s, address %s'%('larger' if h and k and k>h else 'smaller','fits' if f else 'does not fit')); bad+=k is None or k<(h or 0) or not f
    print(r,'yes' if more else 'no',h,k,v%16,pre.hex(),w,sep='\t')
print('rows',len(open(B+'rows.txt').read().split()),'| alignment changed',ch,'| smaller than at HEAD, or changed and the address does not fit',bad,'| as at HEAD and the address does not fit',hd)
