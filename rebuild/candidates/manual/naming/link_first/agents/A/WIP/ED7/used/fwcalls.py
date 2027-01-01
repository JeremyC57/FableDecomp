"""fwcalls.py VA SIZE : call targets of a FableWin.exe function, thunks followed, PDB names, pushed string/args near"""
import sys,os,struct,subprocess,re,bisect
S=os.environ['S']; exe=S+'/pdb/debug tlc/FableWin.exe'; d=open(exe,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=struct.unpack_from('<H',d,pe+20)[0]; base=struct.unpack_from('<I',d,pe+52)[0]
secs=[struct.unpack_from('<IIII',d,pe+24+o+40*i+8) for i in range(n)]
def off(va):
    r=va-base
    for vs,v,rs,rp in secs:
        if v<=r<v+max(vs,rs): return rp+r-v
names={}
for l in open('ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    f=l.rstrip('\n').split('\t')
    try: names[int(f[2],16)]=(f[6],f[0])
    except Exception: pass
def fol(v):
    for _ in range(3):
        p=off(v)
        if p is None: return v
        if d[p]==0xe9: v=(v+5+struct.unpack_from('<i',d,p+1)[0])&0xffffffff
        else: break
    return v
va=int(sys.argv[1],16); sz=int(sys.argv[2]); p=off(va); raw=d[p:p+sz]
tmp=S+'/lanes/ED7/w/fw.bin'; open(tmp,'wb').write(raw)
out=subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--adjust-vma=0x%x'%va,tmp],capture_output=True,text=True).stdout; os.remove(tmp)
for l in out.splitlines():
    m=re.match(r'\s*([0-9a-f]+):\t[0-9a-f ]+\t(.*)',l)
    if not m: continue
    a,t=m.groups(); c=re.match(r'call\s+0x([0-9a-f]+)',t)
    if c: v=fol(int(c[1],16)); t='call %08x %s'%(v,names.get(v,('?',''))[0])
    elif re.match(r'push\s+0x[0-9a-f]{6,}',t):
        q=off(int(t.split('0x')[1],16)); 
        if q: t+='   "'+d[q:q+40].split(b'\0')[0].decode('latin1')+'"'
    if len(sys.argv)>3 or t.startswith('call') or '"' in t: print(a,t)
