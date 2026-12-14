// __copy_trivial @ 0x00405ba0  (VC7.1 /O2 /Oy) -- RELOCATION_MATCH (call rel32 masked)
// Was previously on the PARITY_TRIAGE do-not-regrind list as an "unmatchable scheduler
// artifact". Cracked via LIVENESS-SHAPING: expressing the count (last-first) as a REPEATED
// INLINE subexpression instead of a named local forces MSVC to keep it live in esi with
// retail's exact `mov esi,edx; sub esi,ecx` ordering (the named-local form emits `sub;mov`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/00405ba0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?__copy_trivial@std@@YIPAXPBX0PAX@Z
// Descriptive: one-source:caller. The frozen relocation from 00485b6c and the shared 30-byte STLport memmove body use this spelling.
// Flags: /O2 /Oy /W3
#include <string.h>

// The const byte distance is the STLport _algobase.h random-access range.
namespace std {
inline void* __fastcall __copy_trivial(const void* first, const void* last, void* result)
{
    if (last != first)
        result = static_cast<char*>(memmove(result, first, static_cast<const char*>(last) - static_cast<const char*>(first)))
               + (static_cast<const char*>(last) - static_cast<const char*>(first));
    return result;
}
}

// Fidelity: taking the address emits the STLport inline copy as its own selectable function.
namespace {
typedef void* (__fastcall *CopyRange)(const void*,const void*,void*);
static CopyRange const& copyRange = &std::__copy_trivial;
}
