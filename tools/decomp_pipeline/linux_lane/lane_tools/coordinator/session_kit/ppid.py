# usage: ppid.py OVERLAY_DIR Header.h...  (repo root) -- preprocessed identity of every landed includer (direct + one header level)
# A file counts as compared only when clang gets to the end of it in BOTH runs. Else it is NOT DECIDED: two texts cut off at the same missing header are equal and
# prove nothing (account B, 2026-12-23). The toolset's headers: VC71_INCLUDE=dir[:dir], else $S/wine/vc71rtm/include. Exit 0 only when every file is compared and equal.
import subprocess,sys,os,re,concurrent.futures as cf
ov,hdrs=sys.argv[1],sys.argv[2:]
inc=set(); lvl1=set()
for h in hdrs:
    for f in subprocess.run(['grep','-rlE',rf'#include *"(engine/)?{re.escape(h)}"','rebuild/src','rebuild/include','rebuild/tests'],capture_output=True,text=True).stdout.split():
        (lvl1.add(os.path.basename(f)) if f.endswith('.h') else inc.add(f))
for h in sorted(lvl1):
    inc.update(f for f in subprocess.run(['grep','-rlE',rf'#include *"(engine/)?{re.escape(h)}"','rebuild/src','rebuild/tests'],capture_output=True,text=True).stdout.split() if not f.endswith('.h'))
F=['clang','-E','-P','-w','-x','c++','-m32','-fms-extensions','-fms-compatibility','-D_MSC_VER=1310','-D_WIN32','-D_M_IX86=600']
SYS=[d for d in (os.environ.get('VC71_INCLUDE') or os.environ.get('S','')+'/wine/vc71rtm/include').split(':') if os.path.isdir(d)]
def pp(f,extra):
    p=subprocess.run(F+extra+['-Irebuild/include','-Irebuild']+[x for d in SYS for x in ('-isystem',d)]+[f],capture_output=True,text=True); return p.returncode,p.stdout
def one(f):
    a=pp(f,[]); b=pp(f,['-I'+ov]); nb=lambda s:[l for l in s.splitlines() if l.strip()]
    return f,a[0],b[0],a[1]==b[1],nb(a[1])==nb(b[1])
d=db=e=0
with cf.ThreadPoolExecutor(16) as ex:
    for f,ra,rb,same,sameb in ex.map(one,sorted(inc)):
        if ra or rb: e+=1; print('NOT DECIDED',f,'(clang stops %s)'%('in both runs' if ra and rb else 'only with the overlay' if rb else 'only without the overlay')); continue
        if not same: d+=1; print("RAWDIFF",f)
        if not sameb: db+=1; print('DIFF',f)
print(f'lvl1={len(lvl1)} files={len(inc)} differ_raw={d} differ_ignoring_blank_lines={db} not_decided={e}')
sys.exit(1 if d or e else 0)
