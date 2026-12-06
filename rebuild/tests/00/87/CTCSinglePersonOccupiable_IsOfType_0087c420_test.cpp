// Behaviour test for 0087c420: src/0087c420.cpp copied verbatim; IsOfType is true when the owner's def has the sub-def
// and its type flags (+0x28) share a bit with the mask; the sub-def reference is released on both paths.
#include <cstdio>
#include <cstring>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)
// ---- source (verbatim) ----
// CTCSinglePersonOccupiable::IsOfType(unsigned long) -- true when the owner's def carries the occupiable sub-def and that sub-def's type flags (+0x28) share a bit with the mask
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087C420, length 76 bytes (+4 int3 padding).
// Callees: CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x0087C490 (bool; the manifest instantiation name
// "CAICreatureWillPowerIndicatorDef" is a folded twin), the sub-def's virtual slot 1 (+0x04, destroy when its reference
// count at +4 drops to zero). Callers: 0x006A8974, 0x006A8A1C, 0x007037B9.
// Layout: ParentThing at +4 (CTCBase); the thing's def pointer at +0x70.
// Shape: the 4-byte CDefPointer local lives in the `push ecx` slot, zeroed by its constructor after its address is
// pushed; its inline destructor (`dec [p+4] ; jne ; call [vt+4]`) is duplicated into both return paths; the def pointer
// is read into ecx once after the call (`mov ecx,[esp]`) and serves the flag test and both releases. GetSubDef has a
// same-TU out-slot-only stand-in body (the out word does not escape), and the def class is read into a local first
// (`mov eax,[ecx+4] ; mov ecx,[eax+0x70]`).
struct CSubDef {
    virtual void v00();
    virtual void Destroy();                  // slot 1 (+0x04)
    long          m_refCount;                // +0x04
    unsigned char _pad08[0x20];
    unsigned long m_typeFlags;               // +0x28
};

struct CDefPointer_CSubDef {
    CSubDef* m_pDef;
    CDefPointer_CSubDef() : m_pDef(0) { }
    ~CDefPointer_CSubDef()
    {
        if (m_pDef && --m_pDef->m_refCount == 0)
            m_pDef->Destroy();
    }
    CSubDef* operator->() const { return m_pDef; }
};

class CDefClassBase { public:
    bool GetSubDef(CDefPointer_CSubDef* out); // 0x0087C490
};
void* Find_CDefClassBase_GetSubDef(const void* owner);   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it writes the out slot only, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom).
#pragma auto_inline(off)
__declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer_CSubDef* out)
{
    void* def = Find_CDefClassBase_GetSubDef(this);
    if (!def)
        return false;
    out->m_pDef = (CSubDef*)def;
    return true;
}
#pragma auto_inline(on)

class CThing { public:
    unsigned char  _pad[0x70];
    CDefClassBase* m_pDef;                   // +0x70
};

class CTCSinglePersonOccupiable { public:
    void*   m_vtable;                        // +0x00
    CThing* ParentThing;                     // +0x04 (CTCBase)
    bool IsOfType(unsigned long typeMask) const;   // retail ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z (agent BEH27)
};

bool CTCSinglePersonOccupiable::IsOfType(unsigned long typeMask) const
{
    CDefClassBase* defClass = ParentThing->m_pDef;
    CDefPointer_CSubDef subDef;
    if (defClass->GetSubDef(&subDef) && (subDef->m_typeFlags & typeMask))
        return true;
    return false;
}

// ---- harness ----
static int g_destroyed = 0; static void* g_sub = 0; static const void* g_owner = 0;
void CSubDef::v00() { }
void CSubDef::Destroy() { ++g_destroyed; }
void* Find_CDefClassBase_GetSubDef(const void* owner) { g_owner = owner; if (g_sub) ++((CSubDef*)g_sub)->m_refCount; return g_sub; }
int main()
{
    CDefClassBase defClass;
    CThing thing; memset(&thing, 0, sizeof thing); thing.m_pDef = &defClass;
    CTCSinglePersonOccupiable tc; tc.m_vtable = 0; tc.ParentThing = &thing;
    CSubDef sub; sub.m_refCount = 1; sub.m_typeFlags = 0x14;
    g_sub = &sub;
    CHECK(tc.IsOfType(0x04) && g_owner == &defClass && sub.m_refCount == 1 && g_destroyed == 0);
    CHECK(tc.IsOfType(0x30) && sub.m_refCount == 1);
    CHECK(!tc.IsOfType(0x01) && sub.m_refCount == 1 && g_destroyed == 0);
    g_sub = 0;
    CHECK(!tc.IsOfType(0xffffffff) && g_destroyed == 0);
    g_sub = &sub; sub.m_refCount = 0;
    CHECK(tc.IsOfType(0x10) && sub.m_refCount == 0 && g_destroyed == 1);
    sub.m_refCount = 0;
    CHECK(!tc.IsOfType(0x01) && sub.m_refCount == 0 && g_destroyed == 2);
    if (fails == 0) printf("0087c420_TEST PASS\n");
    return fails;
}