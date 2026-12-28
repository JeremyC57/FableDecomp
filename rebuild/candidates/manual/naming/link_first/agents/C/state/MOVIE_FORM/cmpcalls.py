"""cmpcalls.py OBJ OWNPART RETAIL_HEX LEN : ordered relocated call names of the object's own function against call targets of Fable.exe"""
import sys,os,struct; sys.path.insert(0,os.environ['S']+'/tmp1/mv'); from v import *
import subprocess
def body(o,own):
    b=open(o,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; p,c=struct.unpack_from('<II',b,8); st=p+18*c; N={}; F=None; i=0
    while i<c:
        e=b[p+18*i:p+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin-1') if e[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0].decode('latin-1')
        N[i]=nm; s=struct.unpack('<h',e[12:14])[0]
        if s>0 and e[16]==2 and e[14:16]==b' \0' and nm.startswith(own): F=s
        i+=1+e[17]
    h=20+40*(F-1); rp=struct.unpack_from('<I',b,h+24)[0]; rn=struct.unpack_from('<H',b,h+32)[0]
    return [(N[struct.unpack_from('<IIH',b,rp+10*k)[1]]) for k in range(rn) if struct.unpack_from('<IIH',b,rp+10*k)[2]==0x14]
if __name__=='__main__':
    print('\n'.join('  '+x[:110] for x in body(sys.argv[1],sys.argv[2])))
    q=subprocess.run(['python3','-I',S+'/tmp1/dis.py',os.environ['FABLE_EXE'],'%s:%s'%(sys.argv[3],sys.argv[4])],capture_output=True,text=True).stdout
    print(' '.join(l.split('call ')[1].strip() for l in q.splitlines() if 'call 0x' in l))
