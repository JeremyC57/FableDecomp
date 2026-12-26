import os
D=os.environ['L']+'/v12/ld/'
# deleting destructor, destructor, table, key, class
R=[('00c23620','00c22e80','012B3938','class','CPooledResource','?ScalarDeletingDestructor_00c23620@T@@QAEPAXI@Z'),
('00c23730','00c22e90','012B3978','class','CSoundControl','?ScalarDeletingDestructor_00c23730@T@@QAEPAXI@Z'),
('00c23840','00c22ea0','012B39B8','struct','CSoundEvent','?ScalarDeletingDestructor_00c23840@T@@QAEPAXI@Z'),
('00c23950','00c227b0','012B39F8','struct','CCodaPlayback','?ScalarDeletingDestructor_00c23950@T@@QAEPAXI@Z'),
('00c23990','00c227c0','012B3A38','struct','CStreamBuffer','?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z'),
('00c2adf0','00c2aca0','012B4190','struct','CSoundResource','?ScalarDeletingDestructor_00c2adf0@T@@QAEPAXI@Z'),
('00c2af00','00c2acb0','012B41D0','struct','CResourceWorld','?ScalarDeletingDestructor_00c2af00@T@@QAEPAXI@Z')]
H='#define FABLE_RETAIL_PKCTRLIST_DTOR\n#include "libpk/PKCTRList.h"\n\n'
for g,d,t,k,c,old in R:
    m=('U' if k=='struct' else 'V')+c; G=g.upper(); E=d.upper()
    open(D+'src/%s.cpp'%g,'w',newline='\n').write("""// PKCTRList<%s>::`scalar deleting destructor'(unsigned int) -- runs ~PKCTRList<%s> 0x%s, then frees the object when flag bit 0 is set
// Leaf: ??_G?$PKCTRList@%s@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 30 bytes: slot 4 of the class table 0x%s, whose other functions are landed as members of PKCTRList<%s>.
// Identity: descriptive, libpk has no PDB or RTTI; the class template is that of the landed list rows (libpk/PKCTRList.h, 0x00C2F590 has the same form).
// Naming (kit C_LISTDEL_1): the self was %s.
// TU: VC7.1 writes it beside the class table, which the instance below emits; the destructor is out of line, as Fable.exe calls it.
%s%s %s;

template class PKCTRList<%s>;
"""%(c,c,E,m,G,t,c,old,H,k,c,c))
    open(D+'src/%s.cpp'%d,'w',newline='\n').write("""// PKCTRList<%s>::~PKCTRList() -- nothing to release: the store of the root table 0x012B1AB0 (CTypedListBase) is all that is left
// Leaf: ??1?$PKCTRList@%s@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 7 bytes. One caller, the deleting destructor 0x%s in slot 4 of the class table 0x%s.
// Identity: descriptive, libpk has no PDB or RTTI; the class template is that of the landed list rows (libpk/PKCTRList.h, 0x00C2F380 has the same form).
// Naming (kit C_LISTDEL_1): the self was ??1T@@QAE@XZ.
%s%s %s;

template <class T> PKCTRList<T>::~PKCTRList()
{
}
template PKCTRList<%s>::~PKCTRList();
"""%(c,m,E,G,t,H,k,c,c))
    open(D+'test/%s.cpp'%d,'w',newline='\n').write("""// Runs the row 0x%s on storage filled with a pattern: the first word becomes the root class table, the second stays.
#include <stdio.h>
%s%s %s;
int main()
{
    unsigned long words[2] = { 0xDEADBEEF, 0xCAFEBABE };
    PKCTRList<%s>* list = reinterpret_cast<PKCTRList<%s>*>(words);
    list->PKCTRList<%s>::~PKCTRList();
    bool ok = words[0] != 0xDEADBEEF && words[0] != 0 && words[1] == 0xCAFEBABE;
    printf(ok ? "PASS_%s\\n" : "FAIL\\n");
    return ok ? 0 : 1;
}
"""%(E,H,k,c,c,c,c,d))
    open(D+'test/%s.cpp'%g,'w',newline='\n').write("""// Deletes a list through its class table, so that the row 0x%s runs from slot 4: the destructor runs once, then the memory is freed; with flag bit 0 clear it is not freed.
#include <stdio.h>
#include <new>
%s%s %s;
static int g_destroyed = 0;
static void* g_freed = 0;
void __cdecl operator delete(void* block) { g_freed = block; }

// The other functions of the class table; none of them runs here.
template <class T> PKCTRList<T>::~PKCTRList() { ++g_destroyed; }
template <class T> void PKCTRList<T>::MorphToArray() { }
template <class T> void PKCTRList<T>::MorphToTree() { }
template <class T> T* PKCTRList<T>::Find(const T*) { return 0; }
template <class T> void PKCTRList<T>::Remove(T*) { }
template <class T> void PKCTRList<T>::Add(T*) { }
template <class T> void PKCTRList<T>::ForEach(void*) { }
template <class T> T* PKCTRList<T>::GetFirst() { return 0; }
template <class T> T* PKCTRList<T>::GetLast() { return 0; }
template <class T> T* PKCTRList<T>::GetItemByIndex(long) { return 0; }
template <class T> void PKCTRList<T>::Reserve(long) { }
template <class T> long PKCTRList<T>::GetCount() { return 0; }

// Without a class table of its own (novtable) a list keeps the table that PKCTRList<T>'s constructor stores, the one in the row's object.
struct __declspec(novtable) CTestList : PKCTRList<%s> {
    CTestList() : PKCTRList<%s>(0) { }
    virtual int IsEqual(const void*, const void*) const { return 0; }
    virtual int IsLess(const void*, const void*) const { return 0; }
    virtual int IsKeyEqual(const void*, const void*) const { return 0; }
    virtual int IsKeyLess(const void*, const void*) const { return 0; }
};

int main()
{
    PKCTRList<%s>* list = ::new CTestList;
    list->~PKCTRList();                          // slot 4 with the flag clear
    bool ok = g_destroyed == 1 && g_freed == 0;
    ::new (list) CTestList;
    delete list;                                 // slot 4 with the flag set
    ok = ok && g_destroyed == 2 && g_freed == list;
    printf(ok ? "PASS_%s\\n" : "FAIL\\n");
    return ok ? 0 : 1;
}
"""%(G,H,k,c,c,c,c,g))
open(D+'all.lst','w').write(''.join('%s\n'%x for r in R for x in r[:2]))
p=D+'test/00c23990.cpp'; t=open(p).read(); assert 'PASS_00c23990' in t   # the catalog's PassPattern of this row
open(p,'w',newline='\n').write(t.replace('PASS_00c23990','CLandscapeBackgroundPatch_00c23990_TEST PASS'))
