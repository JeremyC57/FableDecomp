# edit8.py: 29 December, evening, on the head with C_NHEAD_3 and C_NTEXT_10: the four lines that C_NTEXT_10 landed in libpk/PKCBufferedReader.h; the // Flags: line of eleven sources (lanes/ahead, fault 1); 00c259c0 joins (coordinator, 17:29)
s=open('SCRATCH/lanes/CD2/n2/edit3.py').read(); exec(s[:s.index('for r in (')])
h='SCRATCH/lanes/CD2/n2/st/rebuild/include/libpk/PKCBufferedReader.h'; t=open(h).read(); a=''' void ReturnAllBuffers();
 #endif
'''; b=''' #ifdef FABLE_RETAIL_PKCBUFFEREDREADER_READBLOCK
 // Opt-in (row 0x00C3A9E0): the landed row 0x00C4B890. Descriptive name (libpk has no PDB). Declaration only.
 bool ReadBlock(void* buffer, unsigned long size);
 #endif
'''
if b not in t: assert t.count(a)==1; open(h,'w').write(t.replace(a,a+b))
for r in ('00c16900','00c169d0','00c16b10','00c354a0','00c48220','00c48300','00c483a0','00c48430','00c484b0','00c48560','00c485e0'):
    t=R(r); m=re.findall(r'^// Leaf: .*\n',t,re.M); assert len(m)==1 and '// Flags:' not in t,r; W(r,t.replace(m[0],m[0]+'// Flags: /EHsc\n'))
join('00c259c0')
W('00c259c0','''// PKCThreadManager::`scalar deleting destructor'(unsigned int flags) -- the compiler's own deleting destructor of a class without virtual functions: ~PKCThreadManager, then operator delete when bit 0 of the flags is set; returns the object
// Leaf: ??_GPKCThreadManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C259C0, 30 bytes, thiscall `ret 4`. Nothing in Fable.exe calls it or points to it; the class has no class table.
// Identity: the first call goes to 0x00C354A0, the destructor of PKCThreadManager (libpk, no PDB and no RTTI; the class is named by its trace text .\\PKCThreadManager.cpp).
//   Before 29 December 2026 the row had a generated stand-in name on a class T.
// Callees: ~PKCThreadManager 0x00C354A0, operator delete 0x00BFE9BC.
// Shape: `delete` through the not virtual destructor makes VC7.1 write this function; DeleteThread below is not a retail function.
#include "libpk/PKCThreadManager.h"

void __cdecl operator delete(void* block);   // 0x00BFE9BC

namespace {
void DeleteThread(PKCThreadManager* thread)   // Fidelity: scaffolding, not retail; its use makes the compiler write the deleting destructor
{
    delete thread;
}
}
''')
print('ok 8')
# five unwind rows whose old text st.orig still held (unedited by this kit); C_NHEAD_3 has changed them since: the landed text stays
for r in ('01211d52','01215910','01215918','01215920','0121592b'):
    f=glob.glob(B.replace('/00/','/01/')+'21/*_%s.cpp'%r); assert len(f)==1,r; os.remove(f[0])
print('ok 8b')
