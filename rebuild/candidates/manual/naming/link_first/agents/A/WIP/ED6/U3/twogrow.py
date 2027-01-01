"""twogrow.py : the two growth copies of 00a91640 that differ, beside Fable.exe -> logs/two_growth_copies.txt"""
import os,struct,sys,subprocess,difflib,capstone
S=os.environ['S']; E=open(next(p for p in (os.environ.get('FABLE_EXE','/none'),S+'/Fable.exe',S+'/wine/Fable.exe') if os.path.exists(p)),'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]; SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(n)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SEC:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
N={0x00bfea14:'_free',0x00bfee71:'_malloc'}
for va,sym in ((0xa97ab0,'?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DClothPrimitive'),(0xa97ce0,'?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DGroup2')):
    L=[]
    for i in capstone.Cs(3,4).disasm(rd(va,0x400),va):
        L.append('%x %s %s'%(i.address-va,i.mnemonic,(hex(int(i.op_str,16)) if i.mnemonic=='call' and i.op_str.startswith('0x') else hex(int(i.op_str,16)-va) if i.mnemonic[0]=='j' else i.op_str)))
        if i.mnemonic=='ret': break
    M=subprocess.run([sys.executable,'w/disas.py','w/USED3A/on/obj/00a91640.obj',sym],capture_output=True,text=True,env=dict(os.environ,S=S)).stdout.rstrip().split('\n')
    print('== %08x: Fable.exe (left) %d instructions, copy in 00a91640 (right) %d instructions'%(va,len(L),len(M)))
    for k in range(max(len(L),len(M))): print('%-52s | %s'%(L[k] if k<len(L) else '',M[k] if k<len(M) else ''))
