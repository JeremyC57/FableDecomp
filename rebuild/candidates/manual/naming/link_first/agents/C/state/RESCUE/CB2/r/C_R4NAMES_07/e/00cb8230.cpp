// CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding) -- take ownership of an entity-script binding through a counted pointer and file it under its name in EntityScriptBindings
// Leaf: ?AddEntityScriptBinding@CScriptBase@@QAEXPAVCEntityScriptBindingBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB8230, length 189 bytes (`ret 4`).
// PDB: ?AddEntityScriptBinding@CScriptBase@@QAEXPAVCEntityScriptBindingBase@@@Z.
// Callees: the binding's virtual slot 0 (its name, by reference), operator new @ 0x00BFEA1A (the 12-byte count block),
// CCountedPointer<CEntityScriptBindingBase>::DeleteData @ 0x00CB8D30 (the block's destroy member pointer; manifest
// "operator_new" is propagated -- the body is `operator delete(this)`), CCharString(const CCharString&) @ 0x0099EC30,
// the 12-byte {CCharString, CCountedPointer} vector push_back @ 0x00CBD310 (landed as std::vector<CScriptThing>::push_back
// and called as CNamedChunkVector::push_back by C3DAnimFile::AddNamedChunk 0x00CBD670), operator delete @ 0x00BFE9BC,
// ~CCharString @ 0x0099EAE0.
// Layout: retail CScriptBase sits 0x10 below Ego_r.pdb (Threads list one word at +4, CVectorMaps 16 bytes), so
// EntityScriptBindings is +0x18 (vector +0x18, comparator +0x24, Dirty +0x25).
// Shape: the AddAction 0x007137D0 counted pointer built from the raw binding (new-expression null test), then the
// CVectorMap's inline Add -- push_back of a {name, pointer} temporary (string copy out of line, count bump inline,
// destroyed with the re-read `--count; if (count == 0)` release and both words cleared) and Dirty = true -- as in the
// landed C3DAnimFile::AddNamedChunk (Add must be __forceinline, else VC emits it out of line); the local counted
// pointer's release keeps the block in esi.
// Port (LF11 link-first, 2026-12-20): the local SCountBlock / CCountedPointer model (its deleter a made-up member
//   ?DeleteData@CEntityScriptBindingBase@@QAEXXZ) retires onto engine/CCountedPointer.h; the count block now stores
//   DeleteData<CEntityScriptBindingBase> under its PDB spelling (the landed row 0x00CB8D30). The vector push_back 0x00CBD310
//   keeps its local spelling: that address is one body shared by several element types (C3DAnimFile::AddNamedChunk binds it too).
#include "fable_compiler.h"
#include <stddef.h>
#include "engine/CCountedPointer.h"
void* __cdecl operator new(size_t size);            // 0x00BFEA1A
void __cdecl operator delete(void* block);          // 0x00BFE9BC

class CCharString { public:
    void* m_pData;
    CCharString(const CCharString& other);          // 0x0099EC30
    ~CCharString();                                 // 0x0099EAE0
};

class CEntityScriptBindingBase {
public:
    virtual const CCharString& GetName() const;     // slot 0
};

class CScriptThing { public:                              // pair<CCharString, CCountedPointer<CEntityScriptBindingBase>>
    CCharString                               first;    // +0x00
    CCountedPointer<CEntityScriptBindingBase> second;   // +0x04
    CScriptThing(const CCharString& name, const CCountedPointer<CEntityScriptBindingBase>& binding)
        : first(name), second(binding) { }
};
class CScriptThingVector { public:                             // STLport vector<SBindingEntry>
    CScriptThing* _M_start;
    CScriptThing* _M_finish;
    CScriptThing* _M_end_of_storage;
    void push_back(CScriptThing const&);     // 0x00CBD310
};
struct CBindingMap {                                // CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..>>
    CScriptThingVector m_vector;                        // +0x00
    unsigned char  m_compare;                       // +0x0c (empty comparator)
    bool           Dirty;                           // +0x0d
    FABLE_FORCEINLINE void Add(const CCharString& name, const CCountedPointer<CEntityScriptBindingBase>& binding)
    {
        m_vector.push_back(CScriptThing(name, binding));
        Dirty = true;
    }
};

class CScriptBase {
public:
    void*         __vftable;                        // +0x00
    unsigned char _threadsAndScripts[0x14];         // +0x04 Threads (+0x04), EntityScripts (+0x08)
    CBindingMap   EntityScriptBindings;             // +0x18
    void AddEntityScriptBinding(CEntityScriptBindingBase* binding);
};

void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    const CCharString& name = binding->GetName();
    CCountedPointer<CEntityScriptBindingBase> pointer(binding);
    EntityScriptBindings.Add(name, pointer);
}
