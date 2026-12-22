// _$E2() -- `dynamic atexit destructor for 'desc'' (the function-local static CSectionDesc of CCodeSectionManager::GetSectionDesc): the implicit ~CSectionDesc of the static (~CCharString LongName, then ShortName)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A940, 20 bytes (padding to 0x0122A960), in the .text tail where VC7.1 places the
//   compiler-generated $E thunks: `mov ecx,0x013CAA58 ; call ~CCharString ; mov ecx,0x013CAA54 ; jmp ~CCharString`.
// Identity (proven, two sources): (1) Ego_r.pdb and FableWin.pdb both name the thunk "`dynamic atexit destructor for 'desc''" in
//   the scope of CCodeSectionManager::GetSectionDesc; the static at 0x013CAA54 is the 16-byte CSectionDesc {ShortName +0,
//   LongName +4, Loaded +8, Size +0xC} that GetSectionDesc 0x009F0240 returns when the handle is not in SectionDesc (it clears
//   Loaded and Size at 0x013CAA5C / 0x013CAA60, guard mask 1 of the $S1 guard 0x013CAA64, and registers this thunk with atexit);
//   (2) compiling GetSectionDesc with `static CSectionDesc desc;` makes VC7.1 emit exactly this thunk as _$E2 and the static as
//   ?desc@?4??GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@2@K@Z@4U32@A (private AAE and the non-const reference
//   return per both PDBs). The catalog label "DynamicInit_013caa54_58" and the landed s_empty spelling are stand-ins (NAME_FIXES).
// Callees: CCharString::~CCharString() 0x0099EAE0 (twice, the second a tail jmp).
// Layout: CSectionDesc and CCodeSectionManager members per Ego_r.pdb: ShortNameToHandle +0x04, LongNameToHandle +0x10,
//   SectionDesc +0x1C (STLport 12-byte maps), SectionLoadingEnabled +0x28; the STLport _Rb_tree text needed by find / end.
// Shape: the TU is GetSectionDesc itself (the leaf is the compiler-generated thunk; GetSectionDesc's own COMDAT is a separate
//   landed row 0x009F0240): the PDB order -- find, compare with end(), the function-local static on the miss path.
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL
#include "engine/CCodeSectionManager.h"

CCodeSectionManager::CSectionDesc& CCodeSectionManager::GetSectionDesc(unsigned long handle)
{
    std::map<unsigned long, CSectionDesc>::iterator it = SectionDesc.find(handle);
    if (it == SectionDesc.end()) {
        static CSectionDesc desc;
        desc.Loaded = false;
        desc.Size = 0;
        return desc;
    }
    return it->second;
}
