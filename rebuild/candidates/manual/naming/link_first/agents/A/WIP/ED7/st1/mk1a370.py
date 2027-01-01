"""mk1a370.py : 00c1a370 with the landed body of Remove (home 00c1b7d0) in place of the cut-down one"""
import os,subprocess,sys
W=os.environ['W']; K=os.environ['L']+'/kit_C_STRONG_1'; D='rebuild/src/compiled/00/c1/'
g=lambda p:subprocess.check_output(['git','show','HEAD:'+p],cwd=W,text=True)
s=g(D+'PKCDefaultFileManager_CloseFile_00c1a370.cpp'); h=g(D+'PKCTRRedblackMap_Remove_00c1b7d0.cpp')
N='PKCTRRedblackNode_00c1a370'
body=h[h.index('long PKCTRRedblackMap::Remove('):].rstrip()+'\n'
i=s.index('// Same-TU stand-in for the remove-by-key'); j=s.index('#pragma auto_inline(on)',i); s=s[:i]+body+s[j:]
i=s.index('struct '+N+' {'); al=h[h.index('enum { PKCTR_BLACK'):h.index('#pragma auto_inline(off)')]
s=s[:i]+al+s[i:]; s=s.replace('struct '+N+' {','struct PKCTRRedblackMapNode {').replace(N,'PKCTRRedblackMapNode')
s=s.replace('    void DeleteNode(PKCTRRedblackMapNode* node);   // stand-in helper (declaration only, never graded)\n','    void DeleteFixup(PKCTRRedblackMapNode* x);           // 0x00C1B560\n')
s=s.replace('struct PKCTRRedblackMap {  ','class PKCTRRedblackMap { public:  ').replace('    void*                       PAllocator;  ','    CMapNodeAllocator*          PAllocator;  ')
rel=h[h.index('inline void CMapNodeAllocator::Release'):h.index('#pragma auto_inline(on)')].replace('same-TU stand-in for the landed body @ 0x00C1B1E0','0x00C1B1E0')
s=s.replace('#pragma auto_inline(off)\n','#pragma auto_inline(off)\n'+rel,1)
s=s.replace('SOpenFile_00c1a370','SOpenFile')
i=s.index('// Callees: PKCTRRedblackMap::Find'); j=s.index('#include "libpk/PKCProtectionInstance.h"',i)
s=s[:i]+'''// Callees: PKCTRRedblackMap::Find 0x00C1AE50 and Remove 0x00C1B7D0 (descriptive names), the libpk trace stream (CString 0x00C0DEC0 / 0x00C0DF00 /
//   ~0x00C0BA40, buffer _afxPchNil 0x0139C900, hook g_pfnAssertHook 0x0143BB2C, CDebugBreak 0x00C16750), KERNEL32 CloseHandle (import 0x0143FE30),
//   operator delete 0x00BFE9BC.
// Shape: the map's Find and Remove have their bodies in this file, as in Fable.exe, where the compiler sees that neither keeps the key's address: it then homes the
//   first trace string in the dead `key` argument slot (declared only, it took the `file` slot). Both bodies, and the allocator's Release 0x00C1B1E0 that Remove
//   calls, are those of their own rows and stay out of line; Find and Remove are strong here as there, Release is pick-any as there. The zero test is `m_refCount <= 0` on the unsigned count (retail `test ; ja`). The
//   first trace has no debugger break.
'''+s[j:]
o=K+'/st/'+D; os.makedirs(o,exist_ok=True); open(o+'PKCDefaultFileManager_CloseFile_00c1a370.cpp','w').write(s)
