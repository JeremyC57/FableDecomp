"""addsize.py KIT : FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 before the first #include of every e/ row whose object holds ??_GCAnimFilterBase (home 0x0041CCE4 is the size form)"""
import sys,os,glob
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'+sys.argv[1]; D='#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27'; n=[]
for f in sorted(glob.glob(R+'/e/*.cpp')):
    a=os.path.basename(f)[:-4]; o=f[:-4]+'.obj'
    if not os.path.exists(o) or b'??_GCAnimFilterBase@@UAEPAXI@Z' not in open(o,'rb').read(): continue
    t=open(f,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; L=t.split(nl)
    if any(l.startswith(D) for l in L): continue
    k=[i for i,l in enumerate(L) if l.lstrip().startswith('#include')]
    if not k: print('no include',a); continue
    i=k[0]
    if '../src/compiled/' in L[i]: continue   # thin row: the included file sets it
    L.insert(i,D); open(f,'w',encoding='latin-1',newline='').write(nl.join(L)); n.append(a)
print(len(n),*n)
for f in glob.glob(R+'/src/compiled/*/*/*.cpp'):   # copies that thin rows include in a trial
    a=f[-12:-4]; e=R+'/e/'+a+'.cpp'
    if os.path.exists(e): open(f,'wb').write(open(e,'rb').read())
