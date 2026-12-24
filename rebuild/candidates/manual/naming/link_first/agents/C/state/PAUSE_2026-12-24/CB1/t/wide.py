# wide.py: apply the C_WIDETEXT_1 edits to the texts of W (headtree)
from lib import *
I='rebuild/include/engine/'; n=0
def ed(f,*prs):
    global n; p=W+'/'+f; t=open(p,newline='').read(); o=t
    for a,b in prs:
        c=t.count(a)
        if not c: print('NOT FOUND',f.split('/')[-1],a[:90]); continue
        t=t.replace(a,b)
    if t!=o: open(p,'w',newline='').write(t); n+=1
RULE='The PDBs mangle wide text as native wchar_t (_W); this tree builds it as unsigned short (owner, 2026-10-29), so the names have G.'
ed(I+'WordWrapWideChar.h',('''// Wordwrap.obj uses native wchar_t even in callers built with VC7.1's typedef-wide default.
#ifdef _MSC_VER
typedef __wchar_t FableWordWrapWideChar;
#else
typedef unsigned short FableWordWrapWideChar;
#endif
''','// '+RULE+'\ntypedef unsigned short FableWordWrapWideChar;\n'))
ed(I+'CFontBank.h',('''#ifdef _MSC_VER
typedef __wchar_t FableFontWideChar; // Original PB_W public ABI, UTF16 storage.
#else
#ifdef FABLE_RETAIL_STREAMING_FONT_HOST_WIDE_PASS31
''','// '+RULE+'''
#if defined(FABLE_RETAIL_STREAMING_FONT_HOST_WIDE_PASS31) && !defined(_MSC_VER)
'''),('''typedef unsigned short FableFontWideChar;
#endif
#endif
#endif
''','''typedef unsigned short FableFontWideChar;
#endif
#endif
'''))
ime=subprocess.run(['git','ls-files','*fable_ime.h'],cwd=W,capture_output=True,text=True).stdout.split()[0]
ed(ime,('(0x00404F00; `_W`, the native wchar_t, hence __wchar_t). Declarations only.','(0x00404F00). Declarations only. This tree builds wide text as\n        // unsigned short (owner, 2026-10-29), so the name here has G for the PDBs\' _W.'),('Callback_OnChar(__wchar_t character);                                         //','Callback_OnChar(wchar_t character);                                           //'))
ed(I+'WordWrap.h',('''// CodeView wordwrap.obj uses native wide characters in both debug donors. The
// production pass uses the packet's unsigned-short ABI; the historic ABI is
// exercised separately against the existing WordWrapWideChar declaration.
''','''// CodeView wordwrap.obj uses native wide characters in both debug donors; this
// tree builds wide text as unsigned short (owner, 2026-10-29). Both branches
// below name the same type.
'''),('// 0x00A10310, spelt with native wide characters as Ego_r and FableWin record it (?WordWrap_FindNonWhiteSpaceForward@@YIPB_WPB_W@Z).','// 0x00A10310 (Ego_r and FableWin ?WordWrap_FindNonWhiteSpaceForward@@YIPB_WPB_W@Z; G for _W here).'))
ed(I+'NUISystem_CText.h',('landed at 0x0054F4B0; needs /Zc:wchar_t for the _W spelling). Declaration only.','landed at 0x0054F4B0; this tree spells the parameter G, wide text is unsigned short). Declaration only.'))
def leaf(m): return m.group(0).replace('PB_W','PBG').replace('II_W@Z','IIG@Z').replace('SIX_W@Z','SIXG@Z').replace('@@_W@Z','@@G@Z')
rows=[a for a in open(L+'/r_WIDE.txt').read().split() if a!='00a0ccd0']
for a in rows:
    p=W+'/'+src(a); t=open(p,newline='').read(); o=t
    t=re.sub(r'^// Leaf:.*$',leaf,t,flags=re.M)
    # both sides of these casts are unsigned short now
    t=re.sub(r'reinterpret_cast<const (?:FableWordWrapWideChar|wchar_t|unsigned short)\*>\(((?:[^()]|\([^()]*\)|\((?:[^()]|\([^()]*\))*\))*)\)',lambda m:m[1] if re.match(r'^[\w>.-]+$|^WordWrap_\w+\(.*\)$',m[1]) else '('+m[1]+')' if not re.match(r'^\w+[+-]\d$',m[1]) else m[1],t) if a in ('0054f8e0','004900f5','0048dc8b','00497a60','009bc900','00a10390') else t
    if t!=o: open(p,'w',newline='').write(t); n+=1
ed(src('00404f00'),('`_W` is the native wchar_t, spelled\n//   __wchar_t here)','`_W` is the native wchar_t; this\n//   tree builds wide text as unsigned short (owner, 2026-10-29), so the name has G)'),('Callback_OnChar(__wchar_t character)','Callback_OnChar(wchar_t character)'))
ed(src('00405650'),('OnChar takes the native __wchar_t (`_W`), so its store into the wchar_t hook casts; same bytes.','OnChar takes wide text as unsigned short (owner, 2026-10-29), the type of the hook.'),('ImeUiCallback_OnChar=(void (FABLE_FASTCALL *)(wchar_t))Callback_OnChar;','ImeUiCallback_OnChar=Callback_OnChar;'))
ed(src('00a10390'),('(landed spellings; 0x00A10310 native wide, Ego_r / FableWin, kit g67)','(landed spellings)'))
ed(src('00a10310'),('Ego_r and FableWin spell it with native wchar_t (`_W`): wordwrap.obj uses\n// the `__wchar_t` keyword type (engine/WordWrapWideChar.h), as 0x00A10390 does; the code is the same as for `unsigned short`.','Ego_r and FableWin spell it with native wchar_t (`_W`); this tree builds\n// wide text as unsigned short (owner, 2026-10-29; engine/WordWrapWideChar.h), as 0x00A10390 does; the code is the same.'))
ed(src('009a14e0'),('The lane has no native wchar_t: the string is `const unsigned short*` (retail mangles `PB_W`).','Wide text is unsigned short in this tree (owner, 2026-10-29); the PDBs mangle the string as `PB_W`, here it is PBG.'))
f=src('00a10560'); p=W+'/'+f; t=open(p).read(); t=re.sub(r'\bwchar_t\b','unsigned short',t)
t=t.replace('// Original GetWidthW and wordwrap.obj static storage are identified in the FableWin and Ego_r PDBs.','// Original GetWidthW and wordwrap.obj static storage are identified in the FableWin and Ego_r PDBs. They mangle wide text as native wchar_t (_W);\n// this tree builds it as unsigned short (owner, 2026-10-29), without /Zc:wchar_t, so the names here have G.'); open(p,'w').write(t); n+=1
two=('#ifdef _MSC_VER\ntypedef __wchar_t WordWrapWideChar;\n#else\ntypedef unsigned short WordWrapWideChar;\n#endif\n','typedef unsigned short WordWrapWideChar;\n')
ed(src('00a0fdb0'),two); ed(tst('00a0fdb0'),two); ed(tst('00a10560'),('typedef __wchar_t WrapWide;','typedef unsigned short WrapWide;'))
print('files',n)
