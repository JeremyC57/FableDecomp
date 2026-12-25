// CIntelligentPointer<FABLE_SIZE_DELETING_DTOR_ITEM>: the deleting destructor in size mode (account C, 2026-12-25).
// Fidelity: scaffolding, not retail. Same form as the FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32 block of
// engine/CIntelligentPointer.h, for one item type that the including file names. Fable.exe holds this compiler-written function as
// size-mode code (28 bytes) while the constructor and the including row's own function are speed-mode code; VC7.1 gives it the mode
// that stands when the declaration after the specialized default constructor is read.
// Use: #define FABLE_SIZE_DELETING_DTOR_ITEM CVillageTaskHorn, then include this file after engine/CIntelligentPointer.h and before
// any optimize pragma (the restore uses optimize("",on)). No include guard: one inclusion for each item type.
#ifndef FABLE_SIZE_DELETING_DTOR_ITEM
#error define FABLE_SIZE_DELETING_DTOR_ITEM first
#endif
#ifndef FABLE_SIZE_DELETING_DTOR_ITEM_DECLARED   // for a const item, whose class the including file has declared
class FABLE_SIZE_DELETING_DTOR_ITEM;
#endif
template<> inline CIntelligentPointer<FABLE_SIZE_DELETING_DTOR_ITEM>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<FABLE_SIZE_DELETING_DTOR_ITEM>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<FABLE_SIZE_DELETING_DTOR_ITEM>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<FABLE_SIZE_DELETING_DTOR_ITEM>) == 8);
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#undef FABLE_SIZE_DELETING_DTOR_ITEM
#undef FABLE_SIZE_DELETING_DTOR_ITEM_DECLARED
