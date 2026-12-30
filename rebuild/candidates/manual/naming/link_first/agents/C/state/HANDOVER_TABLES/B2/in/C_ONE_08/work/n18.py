"""n18.py: C's ruling of 30 Dec 11:47: 005e3920 with the plain temporary (reserve with its body), 005e3170 a thin row of it. Last script on the texts."""
import re,glob
ST='w/C_ONE_08/rebuild/src/compiled/00/5e/'
F='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state/SWARM_2026-12-28/for_b2/C_ONE_08/005e3920.cpp'
s=open(F,encoding='latin1').read().replace('\r','')
i=s.index('// Shape: the CArray<CMapInfo>'); j=s.index('#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE'); 
s=s[:i]+'''// Shape: `capacity() > size()` computes the size first (ecx) and compares unsigned (`jbe`); a CArray temporary is reserved to the exact
// size and filled, the old storage goes (DeallocateMemory, called), and swap takes the temporary's three words. vector::reserve has its
// body in sight here: when it is only declared, the compiler takes it that the call may keep the address of the temporary, and stores its
// three words again before the destructor, which Fable.exe does not do. Both empty tags share frame byte 3.
// TU: CArray<..>::DeallocateMemory 0x005E3170 stands here too (its row includes this file); Fable.exe calls it.
'''+s[j:]
for p in ('off','on'):
    a='#pragma auto_inline(%s)\n'%p; assert s.count(a)==1; s=s.replace(a,'#ifdef _MSC_VER\n'+a+'#endif\n')
open(glob.glob(ST+'*005e3920.cpp')[0],'w',encoding='latin1').write(s.rstrip('\n')+'\n')
p=glob.glob(ST+'*005e3170.cpp')[0]
open(p,'w').write('''// CArray<std::pair<unsigned long, CAnimationEntry> >::DeallocateMemory() -- give the array's storage back: clear, then swap with an empty array, whose destructor frees the block
// Leaf: ?DeallocateMemory@?$CArray@U?$pair@KVCAnimationEntry@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3170, length 123 bytes (+ int3 padding); the only caller is CArray<..>::DeallocateUnusedMemory 0x005E3920.
// Callees: the element copy-down 0x005E18B0 (of clear), the range destroy 0x00454404, free 0x00BFEA14.
// Thin row: the file of its caller 0x005E3920 makes the function.
#include "../src/compiled/00/5e/%s"
'''%glob.glob(ST+'*005e3920.cpp')[0].split('/')[-1])
p=glob.glob('w/C_ONE_08/rebuild/src/compiled/00/6b/*006b8310.cpp')[0]; s=open(p,encoding='latin1',newline='').read(); s=s.replace('*(&pos)','pos'); open(p,'w',encoding='latin1',newline='').write(s)   # needless
# 005bf414: no casts; find_if and the __find_if it calls stand with their bodies, as in the file of Fable.exe: only then `this` stays in the register retail has
p=glob.glob('w/C_ONE_08/rebuild/src/compiled/00/5b/*005bf414.cpp')[0]; s=open(p,encoding='latin1').read().replace('\r','')
i=s.index('    // begin and end of Categories, read'); j=s.index('\n',s.index('    std::find_if('))
s=s[:i]+'    std::find_if(Categories.begin(), Categories.end(), NInventory::CIsInventoryCategory(ident))->UpdateItemStatsForThing(thing);'+s[j:]
for a,b in (('#define FABLE_RETAIL_STLP_FIND_IF_INPUT\n#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23\n','#define FABLE_RETAIL_STLP_FIND_IF_INPUT\n#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS\n#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY\n'),
 ('// std::find_if 0x005C08D3, declared only','// std::find_if 0x005C08D3, which calls __find_if 0x005C06C3; both with their bodies'),
 ("A header port (work/005bf414_headerport_differ103v110.cpp)\n//   gets every relocation right but differs in register choice (this spilled to [ebp-4] in retail); the row keeps its local models.","The class is the shared header's. find_if and __find_if need their\n//   bodies in sight: with find_if declared only, the compiler keeps `this` in another register (retail spills it to [ebp-4]).")):
    assert s.count(a)==1,a[:50]; s=s.replace(a,b)
open(p,'w',encoding='latin1').write(s)
import os,shutil,subprocess
subprocess.run(['python3','mk18.py'],check=True)
for r in ('005e3170','005e3920'):
    q=glob.glob('/home/user/FableDecomp/rebuild/tests/00/5e/*%s_test.cpp'%r)[0].split('/')[-1]; os.makedirs('w/C_ONE_08/rebuild/tests/00/5e',exist_ok=True); shutil.copy('t18/%s.cpp'%r,'w/C_ONE_08/rebuild/tests/00/5e/'+q)
