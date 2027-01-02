"""forms.py : 0x00B2D330 in other forms, every differing byte (relocation fields left out): without each of the two extra locals, with the text that was landed before (GFGetTopBit(32)), the map's morph; and without each
switch of the kit. -> log_forms.txt"""
import os,sys,struct,subprocess; K=os.path.dirname(os.path.abspath(__file__)); os.environ['K']=K; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
from lib7 import funcs; import src; from pdbtext import body
e=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',e,60)[0]; o=pe+24+struct.unpack_from('<H',e,pe+20)[0]; va,rs,ro=struct.unpack_from('<III',e,o+12); A=0xb2d330; N=src.LEAF['00b2d330']; G=src.LEAF['0041c260']
t=open(K+'/st/rebuild/src/compiled/00/b2/CEngineSurfaceCompositionManager_UpdateDiskCacheTexture_00b2d330.cpp').read(); base=dict(bl=1,rh=2,ti=2,bi=1,im=1,cr=0,cg=1); B=body(**base); assert t.endswith(B); H=t[:-len(B)]
def at(v,n): return e[ro+v-0x400000-va:ro+v-0x400000-va+n]
def diff(f,v): b=bytes(f[1]); R=set(); [R.update(range(r[0],r[0]+4)) for r in f[2]]; r=at(v,len(b)); return len(b),[v+i for i in range(len(b)) if b[i]!=r[i] and i not in R]
def go(n,x,lst=False):
    open(K+'/t/fm.cpp','w').write(x); ob=K+'/t/fm.obj'; os.path.exists(ob) and os.remove(ob); q=subprocess.run(['bash',K+'/cc.sh',K+'/t/fm.cpp',ob],capture_output=True,text=True).stdout
    if not os.path.exists(ob): print(n,'| does not compile:',(' '.join(q.split())+' error').split(' : ',1)[-1][:150],flush=True); return
    F=funcs(ob); l,d=diff(F[N],A); g=diff(F[G],0x41c260) if G in F else None; print(n,'| %d bytes, %d differ'%(l,len(d)),'| GetFrame copy %s'%('none' if not g else 'equal' if g==(567,[]) else '%d bytes, %d differ'%(g[0],len(g[1]))),flush=True)
    if lst and d:
        s=[]; 
        for a in d:
            if s and a==s[-1][1]+1: s[-1][1]=a
            else: s.append([a,a])
        print('   '+' '.join('%x'%a if a==b else '%x-%x'%(a,b) for a,b in s),flush=True)
go('the kit',t); go('GFGetTopBit(32) for 5, as before',H+body(**dict(base,five='GFGetTopBit(32)')),True); go('without texture_index',H+body(**dict(base,ti=0)),True); go('without bank_index',H+body(**dict(base,bi=0)),True); go('without both',H+body(**dict(base,ti=0,bi=0)),True)
go('the map takes `morph`',H+body(**dict(base,cg=0)),True); go('with morph_id too, as before',H+body(**dict(base,ti=1)))
for s in src.SW.split(): x='#define FABLE_RETAIL_%s\n'%s; assert t.count(x)==1,s; go('without '+s,t.replace(x,''))
