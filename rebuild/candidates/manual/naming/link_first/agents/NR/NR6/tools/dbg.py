# needs env.sh (FABLE_EXE, S, W) and dos.py / pdb_names.txt beside it; "| head" gives a harmless BrokenPipe
# dbg.py {egor|fablewin} VA|REGEX(on decorated name) [maxhits] [calls]: disasm of a PDB build function with callee names
import sys,re,os,csv;from dos import *
which,q=sys.argv[1],sys.argv[2];mx=int(sys.argv[3]) if len(sys.argv)>3 else 1;calls=len(sys.argv)>4
D=S+'/pdb/debug tlc/';I=mb.Img(D+{'egor':'ego_r.exe','fablewin':'FableWin.exe'}[which])
nm={};L=[]
for l in open(os.environ['W']+'/ghidra_out/%s_obj_functions.tsv'%which):
    p=l.rstrip('\n').split('\t')
    if l[0]=='#' or len(p)<7:continue
    try:v=int(p[2],16)
    except:continue
    nm[v]=p[6] or p[5];L.append((v,int(p[3]),p[0],p[1],p[6] or p[5]))
def rd(va,n):
    for lo,k,data,s in I.secs:
        if lo<=va<lo+len(data):return data[va-lo:va-lo+n]
    return b''
def name(v):
    b=I.code(v,5) if I.tlo<=v<I.thi else b''
    if v not in nm and b[:1]==b'\xe9':v=v+5+struct.unpack('<i',b[1:5])[0]
    return nm.get(v)
h=0
for v,n,o,ix,s in L:
    if (re.fullmatch('[0-9a-f]{7,8}',q) and v==int(q,16)) or (not re.fullmatch('[0-9a-f]{7,8}',q) and re.search(q,s)):
        h+=1
        if h>mx:break
        print('##',which,'%08x'%v,n,o.split('\\')[-1],ix,s[:220])
        for i in mb.MD.disasm(I.code(v,n),v):
            x=''
            for t in re.findall('0x[0-9a-f]+',i.op_str):
                t=int(t,16)
                if t<0x400000:continue
                k=name(t)
                if k:x+=' ;'+k[:150]
                else:
                    c=rd(t,60).split(b'\0')[0]
                    if len(c)>3 and all(32<=z<127 for z in c):x+=' ;'+repr(c.decode())
            if calls and not x:continue
            print('  %08x %s %s%s'%(i.address,i.mnemonic,i.op_str,x))
