"""mkdc.py [check] : DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt of C_ONE_LEFT3 into the builder inputs (extra/), the README's "Cures tried" lines into L3/cures.txt. 17 copies that outside rows hold at HEAD. The
numbers come from the emulator logs (m/00477428/emu.log, m/0051c110/emu.log), the hash from harmless_copy.py for each object. 'check': harmless_copy.py check() for each line, in wt_ed2 as it stands (run it with the kit's texts in)"""
import os,re,subprocess,sys,glob
S=os.environ['S']; Q=S+'/keep/ED6/'; W=S+'/wt_ed2'; X=S+'/lanes/ED2/kit_C_ONE_LEFT3/extra/'; N=S+'/lanes/ED2/n1/'; HC=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py'; PK=W+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py'
V='??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z'; O=open(N+'w/h5.sym').read().strip(); A='006b6010 006b6990 008884d0 008886e0 00888a60 008894a0 00889700 00889880 00889cb0 00889f00 0088a070 0088a350 0088a490 0088a5b0 0088a860 0088a9c0'.split()
T='the address of an empty tag object, which no function reads'
F={'00477428':(V,56,95,'referred to only by unused copies (CArray<float>, CIDrawEnvironmentTextureSet)',{'+19':'_M_finish is written again at +54 before the function ends','+36':'_M_finish is written again at +54 before the function ends'}),
   '0051c110':(O,224,231,'referred to only by the unused copy of push_back',{k:T for k in ('+43','+84','+a5','+b5')})}
L=[(('00477428'),a) for a in A]+[('0051c110','00507070')]
ref=['home\trow\tsymbol\treason']; ok=['Copies with other bytes than their homes that outside rows hold at HEAD under the same name; the kit does not touch these rows. Decided by account A on 2027-01-01 for exactly these rows and forms, under the rule of 2026-12-23 (EXTRA_RULES, "harmless copies may stay").']; cu=[]
D={}; cur=None
for l in open(N+'w/h4.diff'):
    if re.match('[0-9a-f]{8} functions',l): cur=l[:8]
    elif cur and l.strip().startswith('changed'): q=l.split(); D.setdefault(cur,[]).append((q[2],q[1]))
for h,a in L:
    sym,hl,cl,use,why=F[h]; log=open(Q+'m/%s/emu.log'%h).read(); m=re.search(r'copy (\d+) home (\d+) bytes: same, (\d+) runs, blocks run in home and copy (\d+/\d+ \d+/\d+)',log); f=re.search(r'mistakes found (\d+) of (\d+)',log); assert (int(m[1]),int(m[2]))==(cl,hl)
    nf=[(x[0],re.sub(r'\s+',' ',x[1]).strip()) for x in re.findall(r'^  \w+ +(\+\w+) (.*?) +NOT FOUND',log,re.M)]; assert {x[0] for x in nf}==set(why) and len(nf)==int(f[2])-int(f[1]),nf
    obj=N+'w/h4o/on/obj/%s.obj'%a; sha=subprocess.run(['python3',HC,'hash',sym,obj],capture_output=True,text=True).stdout.strip(); assert re.fullmatch('[0-9a-f]{40}',sha),(a,sha)
    ref.append('\t'.join((h,a,sym,'same behaviour as the home: every block ran, %s runs, blocks %s; in its object at HEAD under this name, unchanged by the kit'%(m[3],m[4]))))
    ok.append('- home 0x%s %s %d bytes; copy in 0x%s, %d bytes, %s. Same behaviour: %s runs, blocks run in home and copy %s, mistakes found %s / %s. Copy sha1 %s. Not found, and why it changes nothing: %s.'%(h.upper(),sym,hl,a.upper(),cl,use,m[3],m[4],f[1],f[2],sha,'; '.join('%s %s: %s'%(o,i,why[o]) for o,i in nf)))
    if h=='00477428': cu.append('Cures tried for 0x%s 0x%s: the copy constructor declared only (%s): the copy goes, but other functions of the object, which Fable.exe has with the constructor expanded, change: %s.'%(a.upper(),h.upper(),'its body taken out of the row\'s own vector' if a in('006b6010','006b6990') else 'FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY',', '.join('0x%s %s bytes'%(x.upper(),y.replace('>',' to ')) for x,y in D[a])))
    else: cu.append('Cures tried for 0x%s 0x%s: the function declared only: the own function goes from 1432 to 1234 bytes. FABLE_STLP_OUTOFLINE_UNINIT_FILL_N: 228 bytes for 224. The same and a switch in engine/CStaticMapGenerationVisibiilityInfo.h that leaves __uninitialized_copy its body: 224 of 224 and the own function as it was, but then the object has used copies of 0x00518C00 with 58 bytes for 142 and of 0x00518C90 with 54 for 140; explicit instances in front or behind, two more switches, and leaving out the switches of the row one at a time left them so.'%(a.upper(),h.upper()))
if 'check' not in sys.argv:
    open(X+'DIFFCOPY_REF.tsv','w').write('\n'.join(ref)+'\n'); open(X+'DIFFCOPY_OK.txt','w').write('\n'.join(ok)+'\n'); open(Q+'L3/cures.txt','w').write('\n\n'.join(cu)+'\n'); print(len(L),'copies written')
else:
    kd=S+'/lanes/ED2/dc_LEFT3'; os.makedirs(kd,exist_ok=True)
    for n,t in (('DIFFCOPY_REF.tsv',ref),('DIFFCOPY_OK.txt',ok),('README.md',cu)): open(kd+'/'+n,'w').write('\n'.join(t)+'\n')
    bad=0
    for h,a in L:
        obj=N+'w/h4o/on/obj/%s.obj'%a; pk=kd+'/pk_%s.tsv'%a; sl=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; lf=re.search(r'^// Leaf:\s*(\S+)',open(sl,encoding='latin1').read(),re.M); r=subprocess.run(['python3','-I','-B',PK,obj,a]+(['--leaf='+lf[1]] if lf else [])+['--tsv'],capture_output=True,text=True,cwd=W,env=dict(os.environ,FABLE_ROOT=W)); open(pk,'w').write(r.stdout)
        r=subprocess.run(['python3',HC,'check',kd,a,h,F[h][0],obj,pk,N+'w/LEFT3/on/obj/%s.obj'%h],capture_output=True,text=True,cwd=W,env=dict(os.environ,FABLE_ROOT=W)); print((r.stdout or r.stderr).strip()[:330]); bad+=r.returncode!=0
    print('refused:',bad)
