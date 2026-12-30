# adddt.py KIT: destructor lines that the kit's sources add or remove against HEAD, with what Fable.exe's ??_G calls
import os,glob,re,difflib,sys
L=os.environ['L'];W=os.environ['W']; idx={f[-12:-4]:f for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp')}
for f in sorted(glob.glob(f'{L}/in/{sys.argv[1]}/src/*.cpp')):
    r=f[-12:-4]; h=open(idx[r],encoding='utf-8',errors='replace').read().replace('\r\n','\n').split('\n'); n=open(f).read().split('\n')
    for l in difflib.unified_diff(h,n,lineterm='',n=0):
        if l[0] in '+-' and not l.startswith(('+++','---')) and re.search(r'~\w+\(',l.split('//')[0]) : print(r,l[:150])
