"""mkst.py : the inputs of C_STATIC_2 -> w/UN/C_STATIC_2/{all,MV.tsv}, keep/ED6/F7/extra_C_STATIC_2/CATALOG_EDITS.tsv"""
import glob,os,re,subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_ed2/'; C='rebuild/src/compiled/00/cb/'; D='w/UN/C_STATIC_2/'; os.makedirs(D+'all',exist_ok=True)
R='00cb21a0 00cb2230 00cb2310 00cb2440 00cb2590 00cb25f0 00cb2670 00cb26b0 00cb2710 00cb27f0 00cb2820 00cb2860 00cb2880 00cb28e0 00cb28f0 00cb2b90 00cb2c60 00cb2d20 00cb2d90 00cb2e20 00cb2ec0 00cb2ee0 00cb2f00 00cb2f80 00cb3420 00cb3570 00cb36e0 00cb37a0 00cb38e0 00cb4340 00cb47c0 00cb48a0 00cb5130 00cb5180'.split()
U='00cb48a0'; P={a:glob.glob(W+C+'*_%s.cpp'%a)[0] for a in R}; T={a:open(P[a]).read() for a in R}
FL='/O2 /Oy /W3 /Gr /GS'
ps=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); cat={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b)); cat[k.get('Address','').lower()]=k.get('CompilerFlags') or '-'
def rep(t,a,b): assert t.count(a)==1,(a[:60],t.count(a)); return t.replace(a,b)
SH=re.compile(r'// Shape \(retry1\): parked as an "LTCG custom convention" gap; .*? convention itself\. ')
ed={}
def E(a,*p): ed[a]=p
MODEL=' The file-static globals are declared\n// extern here with their retail addresses; the imm32 calls go through the linker import thunks (not dllimport).'
MODELN=' The imm32 calls go through\n// the linker import thunks (not dllimport).'
for a in '00cb2880 00cb2b90 00cb2c60 00cb2e20'.split(): E(a,(MODEL,MODELN))
E('00cb25f0',(', here in the external spelling the landed caller binds.','.'))
E('00cb27f0',('// File-static as in ImeUi.cpp; the caller at the end makes the TU emit it.\n','// File-static as in ImeUi.cpp.\n'))
E('00cb28f0',('a file static\n//   in ImeUi.cpp; `__stdcall` with external linkage here, as the landed callers declare it -- a same-TU static gets a\n//   register convention from VC7.1, uIndex in ebx)','a file static\n//   in ImeUi.cpp; `__stdcall` with external linkage in the unit: as a static it gets a register convention from VC7.1, uIndex in ebx)'),
  ('(DEFINED here as in the SDK TU:\n//   VC7.1','(defined in the unit as in the SDK:\n//   VC7.1'),('; the same-TU writer below (the SDK\'s SetImeApi start) keeps\n//   the statics from folding to constants and gives GetImeId its same-TU caller.','.'))
E('00cb2d20',(MODEL,MODELN),('"SetCompStringColor"; external here so the TU emits it)','"SetCompStringColor")'))
E('00cb2f00',('"_PumpMessage"; external here so the TU emits it)','"_PumpMessage"; external in the unit, since nothing calls it there)'))
E('00cb36e0',('"SetImeApi"; external here so the TU emits it)','"SetImeApi")'),('are ImeUi.cpp\'s file statics DEFINED in this\n// TU: VC7.1','are ImeUi.cpp\'s file statics, and g_hklCurrent\n// is static in the unit: VC7.1'))
E('00cb47c0',('"CheckToggleState"; external here so the TU emits it)','"CheckToggleState")'))
E('00cb37a0',('declared __stdcall here, the same call site','declared __stdcall, the same call site'))
def head(t):
    o=[]
    for l in t.split('\n'):
        if not l.startswith('//'): break
        o.append(l)
    return '\n'.join(o)+'\n'
def leaf_of(t): return re.search(r'^// Leaf: (\S+)',t,re.M)[1]
full={l.split('\t')[0].lower().replace('0x',''):l.split('\t')[1].strip() for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1') if '\t' in l}
NOTE='''// Option S thin row: ImeUi.cpp is one object in Fable.exe, with file statics that most of its functions share. The unit 0x00CB48A0 holds all 34 rows of it;
//   this row includes the unit and adds no code.
#include "../src/compiled/00/cb/%s"
'''%os.path.basename(P[U])
for a in R:
    if a==U: continue
    h=head(T[a])
    for p in ed.get(a,()): h=rep(h,*p)
    h=SH.sub('// Shape: a file static of ImeUi.cpp; VC7.1 picks the private register convention of Fable.exe itself. ',h)
    if a=='00cb21a0':
        i=h.index('// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB21A0'); h=h[:i]+'''// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB21A0, 143 bytes, a file static of ImeUi.cpp; VC7.1 picks the private register convention itself
//   (psz in edx, the unused end pointer and base dropped). Its one caller is CheckInputLocale 0x00CB37A0.
// Identity: the FableWin.pdb and Ego_r.pdb name sets list ImeUi.cpp's statics CheckInputLocale, GetImeId and _strtoul.
'''; h=rep(h,'?_strtoul@@YAKPBDPAPADH@Z','?_strtoul@@YIKPBDPAPADH@Z')
    if a=='00cb2590': h=h[:h.index('// TU: retail ImeUi.cpp')]
    if a=='00cb3420':
        h=h[:h.index('// Shape: the SDK body verbatim.')]+'''// Shape: the SDK body verbatim, a static with its caller GetReadingString 0x00CB4340 in the same file. Declared extern __stdcall it compiles to
//   330 bytes (g_hklCurrent in eax, dwId loaded late).
'''
    lf=leaf_of(h)
    if lf.endswith('@@'): h=rep(h,'// Leaf: '+lf+'\n','// Leaf: %s\n'%full[a]); print('leaf in full',a,full[a])
    if re.search(r'^// Flags:',h,re.M): h=re.sub(r'^// Flags:.*$','// Flags: '+FL,h,flags=re.M)
    else: h=re.sub(r'^(// Leaf: .*)$',r'\1\n// Flags: '+FL,h,count=1,flags=re.M)
    bad=[w for w in (' here','stand-in','TU-local','noinline') if w in h]; bad and print('CHECK',a,bad)
    open(D+'all/%s.cpp'%a,'w').write(h+NOTE)
exec(open('w/IME/mkunit.py').read().split("open('w/IME/unit.cpp'")[0])
t=re.sub(r'\n{3,}','\n\n',t)
for a in R:
    n=re.search(r'\?(\w+)@@',(full.get(a) or leaf_of(T[a])))[1]
    m=[x for x in re.finditer(r'^[\w ]+ \**(?:__fastcall |__stdcall )?%s\([^;{]*?\)[^\n]*\n\{'%re.escape(n),t,re.M)]
    assert len(m)==1,(a,n,len(m)); t=t[:m[0].start()]+'// 0x%s\n'%a.upper()+t[m[0].start():]
i=t.index('#if defined(FABLE_TEST_IMEUI_PLATFORM) && !defined(_MSC_VER)'); k='#define POSITION_UNINITIALIZED 0\n'; j=t.index(k)+len(k); b=t[i:j]; t=t[:i]+t[j:].lstrip('\n'); i=t.index('// 0x00CB21A0\n'); t=t[:i]+b+'\n'+t[i:]
# the fixture tests of 0x00CB48A0 and 0x00CB2590 replace the functions that the earlier file did not have
KEEP='00cb2590 00cb26b0 00cb2710 00cb27f0 00cb2820 00cb2d90 00cb38e0 00cb48a0'.split()
pos=[(re.search('^// 0x%s$'%a.upper(),t,re.M).start(),a) for a in R]; out=t[:pos[0][0]]; on=0
for i,(q,a) in enumerate(pos):
    g=a not in KEEP
    if g and not on: out+='#ifndef FABLE_TEST_IMEUI_PLATFORM\n'
    if not g and on: out=out.rstrip('\n')+('\n#else\nvoid __fastcall DrawImeIndicator();\n' if a=='00cb38e0' else '\n')+'#endif\n\n'
    on=g; out+=t[q:pos[i+1][0] if i+1<len(pos) else len(t)]
t=out.rstrip('\n')+'\n'+('#endif\n' if on else '')
a='are the __declspec(dllimport) ones as before: the production object is unchanged (logs: whole-object equality v HEAD).'; assert t.count(a)==1
t=t.replace(a,'are the __declspec(dllimport) ones. It also leaves out the functions of ImeUi.cpp that those two tests replace with typed fixtures;\n// the tests of the other rows run the object, with all of them.')
t=re.sub(r"// Same-TU writer of the file statics \(not graded\).*?\n(?=\n)",'',t,flags=re.S)
H='''// ImeUi_ProcessMessage(HWND,UINT,WPARAM,LPARAM,bool*) -- process IMM composition and candidate events.
// Leaf: ?ImeUi_ProcessMessage@@YIJPAUHWND__@@IIJPA_N@Z
// Flags: %s
// Original Microsoft DirectX SDK ImeUi.cpp; Copyright Microsoft Corporation, MIT license.
// Unit: the file ImeUi.cpp. Both PDBs have one object ImeUi.obj, and Fable.exe has its functions in one piece, 0x00CB21A0 to 0x00CB53EF, in this order. The other
//   33 rows of it include this file (Option S thin rows); their heads give the evidence for each function.
// Statics: g_hklCurrent 0x0143E8B8, g_bCandList 0x0143E8AF, g_dwCount 0x0143E688, g_dwSelection 0x0143E618, g_uCandPageSize 0x0143CD50 and g_bVerticalCand 0x013AC748
//   must be one variable each for all of the functions. As separate files each row had its own. The other variables are external names with one definition.
'''%FL
open(D+'all/%s.cpp'%U,'w').write(H+t); print('unit lines',(H+t).count('\n'))
X=S+'/keep/ED6/F7/extra_C_STATIC_2/'; os.makedirs(X,exist_ok=True)
open(X+'CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('%s\tCompilerFlags\t%s\t%s\n'%(a,cat[a],FL) for a in R if cat[a]!=FL))
open(D+'MV.tsv','w').write(''.join('%s\t%s\n'%(a,'the file holds all of ImeUi.cpp; the six file statics are one variable each' if a==U else 'the function stands in the unit 0x00CB48A0, with the file statics of ImeUi.cpp') for a in R))
print(len(R),'rows')
