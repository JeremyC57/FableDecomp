// CRedefinerList::NotifyOfRedefinition(const CActionInputControl& control, const CKeyRedefiner* source) -- a key was redefined on one redefiner: every OTHER redefiner of the list drops its duplicate definitions of that control, then the undefined-controls warning is refreshed (0.2 s)
// Leaf: NotifyOfRedefinition
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00556980, length 97 bytes.
// Identity: the manifest label "CManager::DeregisterAllScreens" is wrong. The callees carry NUISystem::CRedefinerList / CKeyRedefiner
//   labels (CKeyRedefiner::ClearDuplicateDefinitions @ 0x005580B0, CRedefinerList::UpdateUndefinedWarning(float) @ 0x00556810) and the
//   PDB symbol ?NotifyOfRedefinition@CRedefinerList@NUISystem@@QAEXABVCActionInputControl@@PBVCKeyRedefiner@2@@Z has exactly this
//   argument shape (control in ebp, the source redefiner in ebx).
// Layout: the redefiner vector (STLport, 8-byte entries, redefiner pointer first) at +0xb0 in retail (the PDB layout is padding only here).
// Shape: an unsigned index loop over size() (`sar 3` of the byte span, `jb`), size re-read every iteration; the arguments are loaded
//   inside the non-empty guard; the float 0.2f is pushed as an immediate.
class CActionInputControl;
namespace NUISystem {
class CKeyRedefiner {
public:
    void ClearDuplicateDefinitions(const CActionInputControl& control);   // 0x005580B0
};
}
struct SRedefinerEntry {                           // 8-byte element of the redefiner vector
    NUISystem::CKeyRedefiner* m_pRedefiner;
    long           m_data;
};
struct CRedefinerVector {                          // STLport vector: begin / end / end of storage
    SRedefinerEntry* _M_start;
    SRedefinerEntry* _M_finish;
    SRedefinerEntry* _M_end_of_storage;
    unsigned long size() const { return _M_finish - _M_start; }
    SRedefinerEntry& operator[](unsigned long n) { return *(_M_start + n); }
};
namespace NUISystem {
class CRedefinerList {
public:
    unsigned char    _pad00[0xb0];
    CRedefinerVector m_redefiners;                 // +0xb0
protected:
    void UpdateUndefinedWarning(float delay);      // 0x00556810
public:
    void NotifyOfRedefinition(const CActionInputControl& control, const CKeyRedefiner* source);
};
void CRedefinerList::NotifyOfRedefinition(const CActionInputControl& control, const CKeyRedefiner* source)
{
    for (unsigned long i = 0; i < m_redefiners.size(); ++i) {
        CKeyRedefiner* redefiner = m_redefiners[i].m_pRedefiner;
        if (redefiner && redefiner != source)
            redefiner->ClearDuplicateDefinitions(control);
    }
    UpdateUndefinedWarning(0.2f);
}
}
// Naming (NF496, 2026-11-29): self ?NotifyOfRedefinition@CRedefinerList@@QAEXABVCActionInputControl@@PBUCKeyRedefiner@@@Z -> ?NotifyOfRedefinition@CRedefinerList@NUISystem@@QAEXABVCActionInputControl@@PBVCKeyRedefiner@2@@Z (Ego_r + FableWin), and its callees ClearDuplicateDefinitions / UpdateUndefinedWarning take the landed selves 0x005580B0 / 0x00556810 (both PDB sets): CKeyRedefiner and CRedefinerList move into namespace NUISystem (CActionInputControl stays global, as the PDB spells it; the vector helper structs stay global, so their inline COMDATs keep their names), CKeyRedefiner is a class, UpdateUndefinedWarning is protected. No landed caller binds the old self (0x00557D20 binds another stand-in spelling: R489-1).
