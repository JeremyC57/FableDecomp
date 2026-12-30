# whoinc.py ROWFILE...: which other landed rows and which tests take in the source of a row of the list (#include or path text); own test and tests of others apart
import os,re,sys,glob
R={r for f in sys.argv[1:] for r in open(f).read().split()}; idx={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    if f[-12:-4] in R: idx[os.path.basename(f)]=f[-12:-4]
rx=re.compile(r'#\s*include\s*"[^"]*?([^/"\\]+\.cpp)"')
def scan(g):
    for f in glob.glob(g):
        for m in rx.findall(open(f,encoding='latin-1').read()):
            if m in idx: yield f,idx[m]
src=[(f[-12:-4],r) for f,r in scan('rebuild/src/compiled/*/*/*.cpp')]; print('landed rows that include a row of the list:',src)
own=0; oth=[]
for f,r in scan('rebuild/tests/*/*/*.cpp'):
    if '_%s_test'%r in f: own+=1
    else: oth.append((os.path.basename(f)[-17:],r))
al=[r for r in sorted(R) for f in glob.glob(f'rebuild/tests/{r[:2]}/{r[2:4]}/*_{r}_test.cpp') if 'alternatename' in open(f,encoding='latin-1').read()]
no=[r for r in sorted(R) if not glob.glob(f'rebuild/tests/{r[:2]}/{r[2:4]}/*_{r}_test.cpp')]
print('own tests that include the row:',own); print('tests of other rows:',oth); print('own tests that link the object (alternatename):',al); print('no own test file:',len(no),no[:20])
