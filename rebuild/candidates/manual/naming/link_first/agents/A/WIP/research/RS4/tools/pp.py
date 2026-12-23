"""pp.py: preprocess (clang -E, VC7.1 headers) row sources; work/pp/<addr>.i.gz.  one(addr) makes one file; as a script: every object that has a non-equal copy, and the homes"""
import os,subprocess,pickle,gzip,glob,re,sys
S=os.environ['S'];H=S+'/research/RS4/';B=os.environ.get('SRCROOT',H+'work/snap')+'/rebuild/'; V=S+'/wine/vc71rtm/include'
def sources():
    src={}
    for p in glob.glob(B+'src/compiled/*/*/*.cpp'):
        m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
        if m: src[m[1]]=p
    return src
_f={}
def one(a,path):
    o=H+'work/pp/%s.i.gz'%a
    if os.path.exists(o): return
    if not _f: _f.update({l.split('\t')[0]:l.split('\t')[3] for l in open(S+'/lanes/LK2/lp4/rows.tsv')})
    r=subprocess.run(['clang','-E','-target','i386-pc-win32','-fms-extensions','-fms-compatibility-version=13.10','-nostdinc','-w','-Iinclude','-I'+V]+['-D'+x[2:] for x in _f.get(a,'').split() if x[:2]=='/D' and x[:3]!='/d2']+[os.path.relpath(path,B)],capture_output=True,cwd=B)
    if r.returncode: open(H+'work/pp_err.txt','a').write(a+' '+r.stderr.decode(errors='replace')[:300].replace('\n',' ')+'\n')
    gzip.open(o,'wb',3).write(r.stdout)
if __name__=='__main__':
    R,fl=pickle.load(open(H+'work/copy.pkl','rb')); X=[r for r in R if r[3]!='equal']; src=sources(); pickle.dump(src,open(H+'work/src.pkl','wb')); os.makedirs(H+'work/pp',exist_ok=True)
    for a in sorted({r[2] for r in X}|{r[1] for r in X}): one(a,src[a])
