# residproof.py SYMBOL ADDR ROW...: for landed rows whose text names SYMBOL: does the row's HEAD object define or refer to it, and where does Fable.exe's row point at that place?
import os,sys,re,struct,subprocess
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; k=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(k)]
def u(a):
    for s in S:
        if s[2]<=a-0x400000<s[2]+s[3]: return struct.unpack_from('<I',d,a-0x400000-s[2]+s[4])[0]
X,T=sys.argv[1],int(sys.argv[2],16); SF={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
for r in sys.argv[3:]:
    ob=f'{L}/nv/hn/rp_{r}.obj'; fl=(ent[r].get('CompilerFlags') or '').split()
    subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],ob]+fl,capture_output=True)
    sc,sy=DC.read(ob); K=DC._key(sc); res=[]
    for key,i in K.items():
        if key[1].startswith('.debug'): continue
        if key[2]==X: res.append('defines it (own function of the row)' if SF.get(r)==X else 'defines it')
        for of,j,ty in sc[i]['rel']:
            if sy[j]['name']==X:
                if key[2]==SF.get(r): a=int(r,16)+of; v=u(a); t=(v+a+4)&0xffffffff if ty==20 else v; res.append(f'own function +{of:x} -> {t:08x}'+(' SAME ADDRESS' if t==T else ''))
                else: res.append(f'referred to in {key[2][:80]}')
    print(r,ent[r]['Name'][:50] if 'Name' in ent[r] else '',res or 'not in the object')
