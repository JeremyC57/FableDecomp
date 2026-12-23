# syms.py OBJ..: external / static data symbols an object defines (section, size to the next symbol), and undefined data-looking names
import sys,struct
def syms(o):
    d=open(o,'rb').read(); ns,=struct.unpack_from('<H',d,2); so,n=struct.unpack_from('<II',d,8); st=so+18*n
    nm=lambda b: b.rstrip(b'\0').decode('latin1') if b[:4]!=b'\0'*4 else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1')
    opt,=struct.unpack_from('<H',d,16); sec=[(d[20+opt+40*k:28+opt+40*k].rstrip(b'\0').decode(),struct.unpack_from('<I',d,36+opt+40*k)[0]) for k in range(ns)]
    i=0; out=[]
    while i<n:
        e=d[so+18*i:so+18*i+18]; v,s,ty,cl,ax=struct.unpack('<IhHBB',e[8:]); out.append((nm(e[:8]),s,v,cl,ty)); i+=1+ax
    return sec,out
if __name__=='__main__':
    for o in sys.argv[1:]:
        sec,S=syms(o); print('==',o.split('/')[-1])
        for n,s,v,cl,ty in S:
            if s>0 and cl in(2,3) and sec[s-1][0][:5] in('.bss','.data','.rdat') and not n.startswith(('.','$S','??_C','__real','??_7','$T')): print('  def',sec[s-1],hex(v),'ext' if cl==2 else 'static',n[:120])
            if s==0 and cl==2 and v: print('  common',v,n[:120])
