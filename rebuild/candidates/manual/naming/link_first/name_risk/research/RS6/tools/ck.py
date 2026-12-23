"""ck.py: decorated names a source text refers to, read with clang in MS mode (no cl): names(src_text, path, flags) -> (used, defined, errors)"""
import sys,os,re,subprocess,tempfile
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from load import *
INCV=S+'/wine/vc71rtm/include'
BASE=['clang','--driver-mode=cl','--target=i686-pc-windows-msvc','-fms-compatibility-version=13.10.3077','/c','/nologo','/O2','/Oy','/w',
 '-Xclang','-fsyntax-only'][:9]
NMRE=re.compile(r'(?:declare|define|@)')
def flags_of(fl):
    out=[]
    for f in fl.split():
        if re.match(r'/(G[RrZz]|GX|EH|D|U|J|Zc|Zp|O|vm)',f): out.append(f)
    return out
def run(path,fl,inc=W,root=None,extra=(),timeout=60):
    ll=tempfile.mktemp(suffix='.ll',dir=ME+'/work')
    root=root or W
    cmd=['clang','--driver-mode=cl','--target=i686-pc-windows-msvc','-fms-compatibility-version=13.10.3077','/nologo','/w','/X','-Xclang','-ivfsoverlay','-Xclang',ME+'/work/cinc/ov.yaml','/I'+ME+'/work/hinc','/I'+root+'/rebuild/include','/I'+INCV]+flags_of(fl)+\
        ['/EHsc','/Zc:wchar_t-','/Od','/Ob0','-Xclang','-disable-llvm-passes','-Xclang','-emit-llvm','-Xclang','-ferror-limit','-Xclang','60','-Xclang','-std=c++98','-fdelayed-template-parsing','-Wno-everything','/c',path,'/Fo'+ll]+list(extra)
    try: r=subprocess.run(cmd,capture_output=True,text=True,errors='replace',cwd=root,timeout=timeout)
    except subprocess.TimeoutExpired: return None,None,['timeout']
    err=[l for l in (r.stdout+r.stderr).splitlines() if ' error' in l]
    if not os.path.exists(ll): return None,None,err or [(r.stdout+r.stderr)[-500:]]
    b=open(ll,encoding='latin1').read(); os.unlink(ll)
    q=lambda k:{a.replace('\\01','') or b_ for a,b_ in re.findall(r'^'+k+r'\b[^\n@]*@(?:"([^"]*)"|([\w.$]+))',b,re.M)}
    un=q('declare')|{a.replace('\\01','') or b_ for a,b_ in re.findall(r'^@(?:"([^"]*)"|([\w.$]+)) = external',b,re.M)}
    de=q('define')|{a.replace('\\01','') or b_ for a,b_ in re.findall(r'^@(?:"([^"]*)"|([\w.$]+)) = (?!external)',b,re.M)}
    al=lambda s:{x if x[:1] in '?@' else '_'+x for x in s if not x.startswith('llvm.')}
    un,de=al(un),al(de)
    return un,de,err
