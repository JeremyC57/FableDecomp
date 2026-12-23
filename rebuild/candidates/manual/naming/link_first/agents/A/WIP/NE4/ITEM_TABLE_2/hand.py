"""hand.py OLDTREE OUT : compiles every row of rows.txt as OLDTREE has it, finds the code of the retail address in it, and pairs the relocation names old / new by offset -> OUT (owner old new target); self lines too. New objects: $L/t3/<addr>.n.obj. Funclet rows are not listed: the builder does them, their own references are printed"""
import os,re,struct,subprocess,sys,glob
W=os.environ['W']; HT=sys.argv[1]; T3=os.environ['L']+'/t3'; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rd(a,k):
    for _,vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
def at(obj,a,want=None):
    """the places of obj whose bytes are retail's at address a, to the end of the function: [(symbol, [(offset, name, type)])]"""
    secs,syms=coff(obj); r=[]
    for k,s in syms.items():
        if s['sec']<=0: continue
        c=secs[s['sec']-1]
        if not c['ch']&0x20 or s['name'].startswith('.'): continue
        v=s['value']; ends=[x['value'] for x in syms.values() if x['sec']==s['sec'] and x['value']>v and not x['name'].startswith('$L')]; e=min(ends+[c['size']]); code=bytearray(c['raw'][v:e]); ret=bytearray(rd(a,e-v) or b''); R=[]
        for ra,si,ty in c['rel']:
            if v<=ra<e:
                w=struct.unpack_from('<I',ret,ra-v)[0]; R.append((ra-v,syms[si]['name'],w if ty==6 else (a+ra-v+4+w)&0xffffffff)); code[ra-v:ra-v+4]=ret[ra-v:ra-v+4]=b'\0'*4
        if code==ret and len(code)>3: r.append((s['name'],R))
    return [x for x in r if want in (None,x[0])] or r
E=os.environ['KEEP']+'/ITEM_TABLE_2/'; out=[]; o2=T3+'/old'; os.makedirs(o2,exist_ok=True); ENV=dict(os.environ,FABLE_ROOT=HT)
ROWS=open(E+'rows.txt').read().split()+['00c1ff20','00c200d0','00c1f550','00c1f7e0','00c1f8a0','00c1f960','00c1fb00','00c1fbe0']   # and the six caller rows
for a in ROWS:
    f=glob.glob(HT+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; ob='%s/%s.o.obj'%(o2,a); fl=(re.findall(r'// Flags: (/.+)',open(f,errors='replace').read())[:1] or [''])[0].split()
    if '/EHsc' not in fl and a in ('00c1ff20','00c200d0','00c1f550','00c1f7e0','00c1f8a0','00c1f960','00c1fb00','00c1fbe0','00c349c0','00c34aa0','00c34b80','00c34e60','00c34f30'): fl.append('/EHsc')
    if not os.path.exists(ob):
        q=subprocess.run([sys.executable,'-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,ob]+fl,capture_output=True,text=True,timeout=100,stdin=subprocess.DEVNULL,env=ENV)
        if not os.path.exists(ob): print(a,'NO OLD OBJECT',q.stdout[-300:]); continue
    l=re.search(r'// Leaf: (\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read()); x=at(ob,int(a,16)); leaf=l[1] if l else x[0][0]; y=at('%s/%s.n.obj'%(T3,a),int(a,16),leaf)
    hl=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); x=[z for z in x if hl and z[0]==hl[1]] or x   # the leaf the old source states
    if len({z[0] for z in x})!=1 or y[0][0]!=leaf: print(a,'LOOK',[z[0] for z in x],[z[0] for z in y]); 
    if not x: continue
    if x[0][0]!=leaf: out.append((a,x[0][0],leaf,a))
    N={k:(q,t) for k,q,t in y[0][1]}
    for k,q,t in x[0][1]:
        if k not in N: print(a,'offset',k,q,'not in the new object'); continue
        if q!=N[k][0]: out.append((a,q,N[k][0],'-' if q.startswith('__ehhandler$') else '%08x'%t))
out=list(dict.fromkeys(out)); open(sys.argv[2],'w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(z)+'\n' for z in out)); print(len(out),'lines')
