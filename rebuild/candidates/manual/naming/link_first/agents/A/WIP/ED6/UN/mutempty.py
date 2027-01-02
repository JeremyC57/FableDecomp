"""mutempty.py STAGE ROW.. : mut.py has nothing to change in an empty function (only `ret`). Here one instruction is put in front of the return: a zero stored at +0x14 of the object,
or a call of the first function the object imports; for a function with an argument also a zero stored through the argument, and the return without its 4 bytes. Same runner as mut.py."""
import sys,os,struct,shutil,subprocess; sys.path.insert(0,'w/UN'); from syms_ import table; import re,glob
st=sys.argv[1]; W=os.environ['W']
for a in sys.argv[2:]:
    src=open(glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0],encoding='latin1').read(); leaf=re.search(r'^// Leaf: (\S+)',src,re.M)[1]
    b=open(f'{st}/on/{a}.obj','rb').read(); D,U=table(f'{st}/on/{a}.obj'); sec=D[leaf][0]; h=20+40*(sec-1); sz,rp=struct.unpack_from('<II',b,h+16); code=b[rp:rp+sz]; assert code in(b'\xc3',b'\xc2\x04\0') and D[leaf][1]==0,(a,code)
    V=[('a store to the object put in front',b'\xc7\x41\x14\0\0\0\0'+code)]
    if len(code)==3: V+=[('a store through the argument put in front',b'\x8b\x44\x24\x04\xc7\0\0\0\0\0'+code),('ret 4 -> ret',b'\xc3\x90\x90')]
    out=open(f'{st}/var_{a}.tsv','w')
    for i,(w,c) in enumerate(V):
        d=f'{st}/me'; os.makedirs(d+'/on'); shutil.copytree(f'{st}/rebuild',d+'/rebuild'); x=bytearray(b); struct.pack_into('<II',x,h+16,len(c),len(x)); x+=c; open(f'{d}/on/{a}.obj','wb').write(x)
        r=subprocess.run(['bash','w/T14/t.sh',d,a],capture_output=True,text=True).stdout; v=re.search(r'^   (\S.*?) *$',r,re.M)[1]; out.write('\t'.join((a,leaf[:60],'0','ret' if len(code)==1 else 'ret 4',w,{'PASS with object':'pass','FAIL with object':'rejected'}.get(v,v)))+'\n'); shutil.rmtree(d)
