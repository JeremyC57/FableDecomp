"""raw.py SOURCE(.cpp) FLAGSROW ADDR=SYMBOLPART.. : compiles the text in wt_cb2_h with the flags of a landed row and compares functions with Fable.exe (relocated fields masked, their retail targets printed)"""
import sys,os,struct,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_h'; os.environ.update(W=G,HT=G); sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True; a=sys.argv; sys.argv=[a[0],S+'/lanes/CB2/r/C_MISSROWS_T/cmp']; os.chdir(G)
import cmpcopies as C
src=os.path.abspath(a[1]); ob=S+'/lanes/CB2/r/C_MISSROWS_T/e/'+os.path.basename(src)[:-4]+'.raw.obj'
if os.path.exists(ob): os.remove(ob)
r=subprocess.run(['python3','-I',C.CC,src,ob]+C.fl(a[2])+os.environ.get('XF','').split(),capture_output=True,text=True,cwd=G,env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G),timeout=100)
if not os.path.exists(ob): print('COMPILE',[x[-200:] for x in (r.stdout+r.stderr).split('\n') if 'error' in x][:6]); sys.exit(1)
d=open(ob,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; ps,nn=struct.unpack_from('<II',d,8); st=ps+18*nn; oh=struct.unpack_from('<H',d,16)[0]
def nm(b): return b.rstrip(b'\0').decode('latin-1') if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',b,4)[0]:d.index(b'\0',st+struct.unpack_from('<I',b,4)[0])].decode('latin-1')
sy={}; i=0
while i<nn: e=d[ps+18*i:ps+18*i+18]; v,s,t,c,x=struct.unpack_from('<IhHBB',e,8); sy[i]=(nm(e[:8]),v,s,t,c); i+=1+x
b=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
fs=sorted((n,v,s) for n,v,s,t,c in sy.values() if s>0 and t==0x20)
if len(a)==3: [print('  ',n[:150]) for n,v,s in fs]
for q in a[3:]:
    ad,p=q.split('='); ad=int(ad,16); H=[f for f in fs if p in f[0]]
    if len(H)!=1: print(q,'found',len(H),[h[0] for h in H][:4]); continue
    n,v,s=H[0]; h=20+oh+40*(s-1); sz,rp,rl,_,nr=struct.unpack_from('<IIIIH',d,h+16); end=min([x[1] for x in fs if x[2]==s and x[1]>v]+[sz]); c=bytearray(d[rp+v:rp+end])
    while c and c[-1] in(0xcc,0x90): c.pop()
    o=bytearray(b[ad-0x400000:ad-0x400000+len(c)]); T=[]
    for k in range(nr):
        va,si,ty=struct.unpack_from('<IIH',d,rl+10*k)
        if v<=va<v+len(c): w=struct.unpack_from('<I',o,va-v)[0]; T.append((sy[si][0][:120],hex((w+ad+va-v+4)&0xffffffff) if ty==0x14 else hex(w))); o[va-v:va-v+4]=c[va-v:va-v+4]=b'\0'*4
    print('EQUAL' if o==c else 'DIFF ',hex(ad),len(c),n); [print('       ',*t) for t in T]
