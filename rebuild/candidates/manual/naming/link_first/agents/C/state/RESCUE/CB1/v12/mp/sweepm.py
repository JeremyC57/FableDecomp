import re,os,sys,glob,subprocess
S=os.environ['S'];K=os.environ['KITS']
A=open(glob.glob(K+'/C_TALKLEAF_1/stage/rebuild/src/compiled/00/5f/*005fe840.cpp')[0]).read()
B=open(glob.glob(S+'/wt_coord/rebuild/src/compiled/00/60/*_00603000.cpp')[0]).read()
da=re.findall(r'^#define (FABLE_\w+)$',A,re.M); db=re.findall(r'^#define (FABLE_\w+)$',B,re.M)
ia=re.findall(r'^#include .*$',A,re.M); ib=re.findall(r'^#include .*$',B,re.M)
B2=B.replace('using namespace NUISystem;','\n'.join(x for x in ia if x not in ib)+'\nusing namespace NUISystem;',1)
def t(tag,ms):
    open('s.cpp','w').write(''.join('#define %s\n'%m for m in ms)+B2)
    r=subprocess.run([sys.executable,'run.py','s.cpp'],capture_output=True,text=True).stdout
    print(tag,'NOOBJ '+re.sub(r'\s+',' ',r)[20:260] if 'NOOBJ' in r else re.findall(r"'00603000', (\(.*?\))\)",r),flush=True)
print('B defines',len(db),'A only',len([m for m in da if m not in db]))
t('base+includes',[])
for m in da:
    if m not in db: t(m,[m])
