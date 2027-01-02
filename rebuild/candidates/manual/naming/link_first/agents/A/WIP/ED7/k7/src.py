"""src.py : texts of C_HELPERNAME_1: an unnamed namespace around each helper (no function of Fable.exe) whose name is strong in more than one object; nothing else changes but its comment"""
import os,re,subprocess
W=os.environ['W'].rstrip('/')+'/'; CAT=open(W+'rebuild/build_candidates.ps1',errors='replace').read()
IP='0044aa60 0048a4d0 0048a4f0 004d6931 0050f3a0 00526050 0065e3a3 0066c0e0 0069baf0 00701ad0 00718020 008bd570 00a51d90'.split(); LZ='00c06de0 00c06e50 00c06f30 00c075c0'.split(); SB=['00444d90','00444dd0']; MX=['00c6fc80','00c6fe10']; A=IP+LZ+SB+MX
def cat(a,k): i=CAT.index("Address = '%s'"%a); m=re.search(r"\b%s = '([^']*)'"%k,CAT[i:CAT.index('\n    }',i)]); return m and m[1]
def head(a): return subprocess.run(['git','show','HEAD:rebuild/src/compiled/'+cat(a,'Source')],cwd=W,capture_output=True,check=True).stdout.decode('utf-8')
S={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv') if '\t' in l}
NOTE='// Internal to this file (unnamed namespace), so that no two objects define the same helper; nothing calls it.\n'
def block(t,pat):
    m=re.search(pat,t,re.M); i=m.start(); j=t.index('{',i); d=0
    for k in range(j,len(t)):
        d+=(t[k]=='{')-(t[k]=='}')
        if d==0: return i,k+1
def text(a):
    t=head(a)
    def one(x,y):
        nonlocal t; assert t.count(x)==1,(a,x,t.count(x)); t=t.replace(x,y)
    if a in IP: i,j=block(t,r'^void EmitIntelligentPointerDeletingDestructor\(')
    if a in LZ: i,j=block(t,r'^extern "C" int __cdecl lzo1x_999_init_match_caller\('); b=t[i:j].replace('extern "C" int __cdecl lzo1x_999_init_match_caller(','int __cdecl lzo1x_999_init_match_caller(').replace('\n'+' '*51,'\n'+' '*40); assert b!=t[i:j]; t=t[:i]+b+t[j:]; j=i+len(b)
    if a in SB: i,_=block(t,r'^void DefineStatBarDestructor\('); _,j=block(t,r'^void DefineOwnerDestructor\(')
    if a in MX: i,j=block(t,r'^void __cdecl MixQuadsMMX_00c6fc80\('); b=t[i:j].replace('MixQuadsMMX_00c6fc80','MixQuadsMMX'); t=t[:i]+b+t[j:]; j=i+len(b)
    return t[:i]+'namespace {\n'+NOTE+t[i:j]+'\n}'+t[j:]
def leaf(a): return S[a] if S.get(a,'').strip() and S[a][0] in '?_@' else re.search(r'^// Leaf: (\S+)',head(a),re.M)[1]
LEAF={a:leaf(a) for a in A}; PAR={}; FLAGS={a:tuple(x for x in (cat(a,'CompilerFlags') or '').split() if x not in('/O2','/Oy','/W3')) for a in A}; SAME=[]; HED=[]
RAW={a:text(a) for a in A}
def texts(src): return dict(RAW)
