// Flags:    /EHsc
// CClothingSuitMap_00c19ad0::Resolve(void*, void*, void*) -- EH-framed: under a scoped lock over the global @ 0x0143BB14, 0 when the key is not found (@ 0x00C196A0), else the entry resolved out of line with the two further arguments (@ 0x00C19760); the result survives the lock's destructor in esi
// Leaf: ?Resolve@CClothingSuitMap_00c19ad0@@QAEJPAX00@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19AD0, oracle length 160 bytes. Built under /EHsc.
// Retail bytes:  ... call Find ; test eax,eax ; jne hit ; ... xor eax,eax ; ... ret 0Ch ; hit: mov ecx,[b] ; mov edx,[a] ; push ecx ; push edx ; push eax ; mov ecx,esi ; call ResolveEntry ; lea ecx,[esp+4] ; mov esi,eax ; ...
// The three-argument sibling of 0x00C19B70 / 0x00C19C10 (miss value 0). The manifest label is
// propagated; the class is named by address.
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


class CNamedEntry;
struct SObjectKey;
class CObjectMap { public:                         // the libpk object map (landed 0x00C196A0)
    CNamedEntry* Find(const SObjectKey* key);     // 0x00C196A0
};

struct CEntry_00c19ad0;

struct CClothingSuitMap_00c19ad0 {
    long ResolveEntry(CEntry_00c19ad0* entry, void* a, void* b);   // 0x00C19760
    long Resolve(void* key, void* a, void* b);
};

long CClothingSuitMap_00c19ad0::Resolve(void* key, void* a, void* b)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CEntry_00c19ad0* entry = reinterpret_cast<CEntry_00c19ad0*>(reinterpret_cast<CObjectMap*>(this)->Find(reinterpret_cast<const SObjectKey*>(key)));
    if (!entry)
        return 0;
    return ResolveEntry(entry, a, b);
}
