"""w12/b.py : texts of 12B from the head into stage w/12v. 14 names stand in an anonymous namespace in the three PDBs (dynamic initializer / atexit destructor records), 8 outside it."""
import os,re,glob
W=os.environ['W'].rstrip('/')+'/'; ST=os.environ['N']+'/w/12v/'
def src(a): return glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def put(a,f):
    p=src(a); t=open(p,encoding='latin1',newline='').read(); crlf='\r\n' in t; u=f(t.replace('\r\n','\n')); u=u if u.endswith('\n') else u+'\n'
    d=ST+p[p.index('rebuild/'):]; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='latin1',newline='').write(u.replace('\n','\r\n') if crlf else u)
ANON='0121ab3f 0121ab5a 0121ab77 0121abb1 0121abce 0121abeb 0121e0c0 0121e0e0 0121e100 0121e120 0121ed00 0121ed20 0121f4b0 0121f4d0'.split()
OUT='0121f530 0121f550 0121f810 0121f830 01224170 01224680 012246a0 012246c0'.split()
def anon(t):
    r=re.findall(r'(?m)^(?:const )?(C(?:Char|Wide)String [A-Za-z_]+\(.*)$',t); assert len(r)==1 and re.search(r'namespace \{\n(?:const )?'+re.escape(r[0]),t),r
    return re.sub(r'(?m)^(?:const )?'+re.escape(r[0])+'$',lambda m:'extern const '+r[0],t)      # `extern` keeps the namespace's name in the symbol; const alone gives the bare name
def ext(a):
    def f(t):
        r=re.findall(r'(?m)^static (C(?:Char|Wide)String [A-Za-z_]+\(.*?);( +// 0x[0-9A-F]{8}) \(internal linkage\)$',t); assert len(r)==1,(a,r)
        n='// Linkage: the PDBs record this object as file-local (S_LDATA32, no public symbol); it is external here because the rows that use it are files of their own.\n'
        if a=='01224170': n+='// The PDBs list a second file-local GNullName: 0x013D27E4 (row 0x012242D0), which stays static.\n'
        return t.replace('static '+r[0][0]+';'+r[0][1]+' (internal linkage)',n+r[0][0]+';'+r[0][1])
    return f
for a in ANON: put(a,anon)
for a in OUT: put(a,ext(a))
F,P='JACK_FLASH_DURATION','JACK_POWERUP_DURATION'
def f7a0(t):
    o='''extern long g_01388a7c;                                  // 0x01388A7C (descriptive; .data, initial 60)
extern long g_01388a80;                                  // 0x01388A80 (descriptive, as bound by the landed 0x0121F7C0; .data, initial 40)

namespace {
'''
    assert t.count(o)==1; t=t.replace(o,'namespace {\nextern long JACK_FLASH_DURATION;                         // 0x01388A7C (.data, initial 60)\nextern long JACK_POWERUP_DURATION;                       // 0x01388A80 (.data, initial 40)\n')
    o='// Data: 0x01388A7C / 0x01388A80 -- see 0x0121F780 (descriptive g_01388a7c / g_01388a80, the latter as the landed 0x0121F7C0 binds it).'; assert o in t
    t=t.replace(o,"// Data: 0x01388A7C / 0x01388A80 are `anonymous namespace'::JACK_FLASH_DURATION and JACK_POWERUP_DURATION (publics ?JACK_FLASH_DURATION@?A0xcee9a82c@@3JA and\n//   ?JACK_POWERUP_DURATION@?A0xcee9a82c@@3JA in the PDBs); ego_r.exe and FableWin.exe hold 60 and 40 there, as Fable.exe does.")
    return t.replace('g_01388a7c',F).replace('g_01388a80',P)
put('0121f7a0',f7a0)
def f7c0(t):
    o='extern long g_01388a80;                   // 0x01388A80\n'; assert t.count(o)==1 and t.count('namespace {\n')==1
    t=t.replace(o,'').replace('namespace {\n','namespace {\nextern long JACK_POWERUP_DURATION;        // 0x01388A80\n')
    return t.replace('g_01388a80',P)
put('0121f7c0',f7c0)
def f780(t):
    i=t.index('// Data: 0x01388A7C / 0x01388A80 are two'); j=t.index('#include',i)
    return t[:i]+"// Data: 0x01388A7C / 0x01388A80 are two statically initialised longs of the same mode code (.data, 60 and 40), rewritten by the activation above:\n//   `anonymous namespace'::JACK_FLASH_DURATION and JACK_POWERUP_DURATION (publics in the PDBs; the same values in ego_r.exe and FableWin.exe).\n"+t[j:]
put('0121f780',f780)
