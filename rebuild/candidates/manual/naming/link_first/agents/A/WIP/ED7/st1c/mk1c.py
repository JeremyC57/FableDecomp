"""mk1c.py : the cut-down callers of 00cb2f80 and 00cb3420 lose the originals' names"""
import os,subprocess
W=os.environ['W']; K=os.environ['L']+'/kit_C_STRONG_1C/st/'; D='rebuild/src/compiled/00/cb/'
def get(p): return subprocess.check_output(['git','show','HEAD:'+p],cwd=W).decode('utf-8')
def rep(s,a,b): assert s.count(a)==1,(s.count(a),a); return s.replace(a,b)
def put(p,s): os.makedirs(os.path.dirname(K+p),exist_ok=True); open(K+p,'w',encoding='utf-8',newline='').write(s)
p=D+'global_00cb2f80_00cb2f80.cpp'; s=get(p)
s=rep(s,'void ImeUi_RenderUI(bool bDrawCompAttr,bool bDrawOtherUi) {','''
// Reduced stand-in for ImeUi.cpp's ImeUi_RenderUI (0x00CB38E0, its own row), which calls the static above. It is no function of
// Fable.exe; it is here only so that VC7.1 chooses the static's registers as in the original. Descriptive name.
void ImeUi_DrawImeIndicator_caller(bool bDrawCompAttr,bool bDrawOtherUi) {'''); put(p,s)
p=D+'global_GetReadingWindowOrientation_00cb3420.cpp'; s=get(p)
i=s.index("// Reduced stand-in for ImeUi.cpp's GetReadingString"); j=s.index('{',i)
s=rep(s,'''The caller here
//   is a reduced stand-in for ImeUi.cpp's static GetReadingString 0x00CB4340 (the PDB name sets list it; GetImeId first,
//   then this call); only the GetReadingWindowOrientation leaf is graded.''','''The caller here
//   (ImeUi_GetReadingWindowOrientation_caller) is a reduced stand-in for ImeUi.cpp's GetReadingString 0x00CB4340 (the PDB name
//   sets list it; GetImeId first, then this call); only the GetReadingWindowOrientation leaf is graded.''')
i=s.index("// Reduced stand-in for ImeUi.cpp's GetReadingString"); j=s.index('{',i)
s=s[:i]+'''// Reduced stand-in for ImeUi.cpp's GetReadingString (0x00CB4340, its own row), which calls the static above. It is no function of
// Fable.exe; it is here only so that VC7.1 chooses the static's registers as in the original. Descriptive name.
void __stdcall ImeUi_GetReadingWindowOrientation_caller(HWND hWnd)
'''+s[j:]; put(p,s)
# the test of 00cb2f80 holds its own copy of the reduced caller: the same name there
p='rebuild/tests/00/cb/global_00cb2f80_00cb2f80_test.cpp'; s=get(p); s=rep(s,'void ImeUi_RenderUI(bool bDrawCompAttr,bool bDrawOtherUi) {','void ImeUi_DrawImeIndicator_caller(bool bDrawCompAttr,bool bDrawOtherUi) {'); put(p,s)
