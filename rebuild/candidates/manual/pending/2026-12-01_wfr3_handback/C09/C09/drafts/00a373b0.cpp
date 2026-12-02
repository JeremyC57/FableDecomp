// CClassFactory::CClassFactory(unsigned char maxClassTypeID) -- construct a class factory: empty class-type table and class list, no allocated classes, then size the type table to the maximum class type id
// Leaf: ??0CClassFactory@@IAE@E@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A373B0, 80 bytes, `ret 4`.
// Name: FableWin.pdb ??0CClassFactory@@IAE@E@Z (protected). The catalog label NHeroInformationScreens::CBase::CBase is a
// propagated base-ctor label: the body stores vtable 0x0129CF70 = RTTI CClassFactory (rtti-vtables.tsv), and the PDB
// argument is an `unsigned char` (the `movzx`) -- see NOTES label corrections.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, malloc @ 0x00BFEA0E (the 12-byte list header node),
// vector<CClassTypeInfo>::resize(unsigned long) @ 0x00A38150 (builds the default CClassTypeInfo and resizes; catalog label
// CTCInventoryMap_InitMiniMapMarkers is a fold).
// Layout (HEAD): the row modelled the class locally (the header then carried the PDB's 16-byte vector); engine/CClassFactory.h now
//   serves the retail layout: ClassTypeInfo +0x04 (12-byte STLport vector), MaxClassTypeID +0x10, NoAllocatedClasses +0x14, ClassList +0x18.
// Shape: the vector is the STLport `_Vector_base` model (ebx zero words); the list is `_List_base`: the proxy nulls the
// node word, the header is malloc'd and linked to itself; NoAllocatedClasses is cleared in the body, before the resize.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
// Port (wfr3 C09, 2026-12-02): onto engine/CClassFactory.h (FABLE_RETAIL_CCLASSFACTORY + _CLASSLIST: ClassTypeInfo std::vector<CClassTypeInfo>,
//   ClassList std::list<CClass*>) with the one-argument resize declared only (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL): the call
//   respells vector<CClassTypeInfo>::resize 0x00A38150 to its PDB name; emitted ??_7CClassFactory slots 1..3 equal retail 0x0129CF70 selves.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CLASSLIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CClassFactory.h"

CClassFactory::CClassFactory(unsigned char maxClassTypeID)
    : MaxClassTypeID(maxClassTypeID)
{
    NoAllocatedClasses = 0;
    ClassTypeInfo.resize(MaxClassTypeID);
}
