"""objcmp.py OLDDIR NEWDIR [SUFFIX]: byte compare of two folders of *.obj; only the time stamp in the COFF header (bytes 4-7) is left out"""
import sys,os,glob
o,n=sys.argv[1:3]; suf=sys.argv[3] if len(sys.argv)>3 else '.new.obj'; same=bad=0
O={os.path.basename(p)[:8]:p for p in glob.glob(o+'/*'+suf)}; N={os.path.basename(p)[:8]:p for p in glob.glob(n+'/*'+suf)}
for a in sorted(set(O)|set(N)):
    if a not in O or a not in N: print('ONLY IN ONE FOLDER',a); bad+=1; continue
    x,y=open(O[a],'rb').read(),open(N[a],'rb').read()
    if x[:4]+x[8:]==y[:4]+y[8:]: same+=1
    else: bad+=1; print('DIFFERS',a,len(x),len(y),[i for i in range(min(len(x),len(y))) if x[i]!=y[i] and not 4<=i<8][:5])
print('objects %d equal %d differ %d'%(same+bad,same,bad))
