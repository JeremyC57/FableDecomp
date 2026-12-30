// STLport map::operator[] of the section descriptor map of CCodeSectionManager (Ego_r.pdb member SectionDesc: map<unsigned long, CCodeSectionManager::CSectionDesc>)
// Leaf: ??A?$map@KUCSectionDesc@CCodeSectionManager@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@4@@std@@QAEAAUCSectionDesc@CCodeSectionManager@@ABK@Z
// Naming (R1, 2026-12-24): the self was ??A?$map@KUCSectionDesc@@U?$less@K@std@@@std@@QAEAAUCSectionDesc@@ABK@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F1470, 208 bytes (`ret 4`). Catalog label "CCodeSectionManager_RegisterSection"
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_CCODESECTIONMANAGER_CSECTIONDESC_PUBLIC
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#include "engine/CCodeSectionManager.h"
template CCodeSectionManager::CSectionDesc& std::map<unsigned long, CCodeSectionManager::CSectionDesc>::operator[](const unsigned long&);
