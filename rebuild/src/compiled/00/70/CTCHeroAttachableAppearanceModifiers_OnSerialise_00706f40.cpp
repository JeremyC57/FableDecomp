// CTCHeroAttachableAppearanceModifiers::OnSerialise(CPersistContext& context, bool firstPass) -- persists the worn hair modifiers by def name ("HairModifierNames"): saving (context mode 1 or 3) maps each hair modifier's def index to its name; loading re-adds every named def that resolves (index > 0) with replace and marks the modifiers loaded
// Leaf: OnSerialise
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706F40, 400 bytes (`ret 8`; labelled vfunc_1). Ego_r.pdb
// `?OnSerialise@CTCHeroAttachableAppearanceModifiers@@UAEXAAVCPersistContext@@_N@Z`.
// Callees: vector<CCharString>(size_type) @ 0x0057FCDD, CTCBase::GetDefinitionManager @ 0x006869D0, CDefinitionManager::
// GetDefNameFromGlobalIndex(long) @ 0x009ACCC0 (CDefString by hidden pointer), CDefStringTable::GetString @ 0x009D49B0 on
// GDefStringTable @ 0x013CA828, CCharString::operator=(const CCharString&) @ 0x0099EFB0, ~CCharString @ 0x0099EAE0,
// CPersistContext::TransferVector<CCharString>(const char*, vector<CCharString>&) @ 0x0049B8D0 (shared COMDAT body; manifest TransferSignedChar),
// CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410, AddAppearanceModifierWithReplace(long) @ 0x00706950, free @ 0x00BFEA14.
// Layout: as the landed RemoveAllAppearanceModifiers 0x00706640 (AppearanceModifiers +0x30, element 0 = the hair list; the
// AppearanceModifiersLoaded bit at +0x14 bit 2); CPersistContext mode +0x18.
// Shape: the save test is an inline IsSaving() (mode 1 or 3; the plain condition lays the load path first); each name is built
// into a named local before the element assignment (RHS first); the name vector's destructor is inline (element destructor
// loop over a by-value range, then the member re-read for free).
// Name fix (agentNF5 2026-11-10): CDefStringTable::GetString 0x009D49B0 is ?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z (Ego_r.pdb / FableWin.pdb): const, takes the long table index (the CDefString's one word).
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
class CThing;
class CCharStringData;
class CCharString { public:
    CCharStringData* PStringData;
    ~CCharString();                                     // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};
inline void DestroyRange(CCharString* first, CCharString* last)
{
    for (; first != last; ++first)
        first->~CCharString();
}
namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc> class vector;
template <> class vector<CCharString, allocator<CCharString> > { public:   // STLport vector<CCharString> (12 bytes)
    CCharString* _M_start;
    CCharString* _M_finish;
    CCharString* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    explicit vector(unsigned int count);    // 0x0057FCDD
    ~vector()
    {
        DestroyRange(_M_start, _M_finish);
        if (_M_start)
            free(_M_start);
    }
    unsigned long size() const { return _M_finish - _M_start; }
    CCharString& operator[](unsigned long n) { return *(_M_start + n); }
};
}
class CDefString { public:
    long ID;
};
class CDefStringTable { public:
    CCharString GetString(long id) const;               // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)                // 0x013CA828
class CDefinitionManager { public:
    CDefString GetDefNameFromGlobalIndex(long index) const;   // 0x009ACCC0
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410
};
class CGameDefinitionManager : public CDefinitionManager
{
};
class CPersistContext { public:
    unsigned char _pad00[0x18];
    long Mode;                                          // +0x18
    template <class T> void TransferVector(const char* name, std::vector<T, std::allocator<T> >& value);   // 0x0049B8D0 <CCharString>
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
};
struct CModifierEntry {
    long DefIndex;
    bool Rendered;
};
struct CModifierVector {
    CModifierEntry* _Myfirst;
    CModifierEntry* _Mylast;
    CModifierEntry* _Myend;
    unsigned long size() const { return _Mylast - _Myfirst; }
    CModifierEntry& operator[](unsigned long i) { return _Myfirst[i]; }
};
struct CModifierVectorVector {
    CModifierVector* _Myfirst;
    CModifierVector* _Mylast;
    CModifierVector* _Myend;
    CModifierVector& operator[](long i) { return _Myfirst[i]; }
};
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCHeroAttachableAppearanceModifiers stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CTCHeroAttachableAppearanceModifiers : public CTCBase { public:
    void* __vftable_0c;                                 // +0x0c secondary vptr
    unsigned long FrameLastChanged;                     // +0x10
    bool Changed : 1;                                   // +0x14 bit 0
    bool RecreatePrimitives : 1;                        // +0x14 bit 1
    bool AppearanceModifiersLoaded : 1;                 // +0x14 bit 2
    unsigned char PrimHandles[0xc];                     // +0x18
    unsigned char HiddenMaterialNames[0xc];             // +0x24
    CModifierVectorVector AppearanceModifiers;          // +0x30
    unsigned char Graphics[0xc];                        // +0x3c
    void AddAppearanceModifierWithReplace(long defIndex);   // 0x00706950
    void OnSerialise(CPersistContext& context, bool firstPass);
};

void CTCHeroAttachableAppearanceModifiers::OnSerialise(CPersistContext& context, bool firstPass)
{
    if (!firstPass)
        return;
    if (context.IsSaving()) {
        CModifierVector& hair = AppearanceModifiers[0];
        std::vector<CCharString, std::allocator<CCharString> > names(hair.size());
        for (unsigned long i = 0; i < hair.size(); ++i) {
            CCharString name = GDefStringTable.GetString((GetDefinitionManager().GetDefNameFromGlobalIndex(hair[i].DefIndex)).ID);
            names[i] = name;
        }
        context.TransferVector("HairModifierNames", names);
    } else {
        std::vector<CCharString, std::allocator<CCharString> > names;
        context.TransferVector("HairModifierNames", names);
        for (unsigned long i = 0; i < names.size(); ++i) {
            long defIndex = GetDefinitionManager().GetDefGlobalIndexFromName(names[i]);
            if (defIndex > 0)
                AddAppearanceModifierWithReplace(defIndex);
        }
        AppearanceModifiersLoaded = true;
    }
}