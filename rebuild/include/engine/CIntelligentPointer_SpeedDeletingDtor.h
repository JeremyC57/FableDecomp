// CIntelligentPointer<FABLE_SPEED_DELETING_DTOR_ITEM>: the deleting destructor in speed mode (account C, 2026-12-26).
// Fidelity: scaffolding, not retail. The counterpart of engine/CIntelligentPointer_SizeDeletingDtor.h, for a file whose own functions are
// size-mode code. Fable.exe holds this compiler-written function as speed-mode code (0x004A9710 for CThing, 0x0048A4F0 for const CThing);
// VC7.1 gives it the mode that stands when the declaration after the specialized default constructor is read.
// Use: #define FABLE_SPEED_DELETING_DTOR_ITEM CThing, then include this file after engine/CIntelligentPointer.h and behind the
// optimize("s",on) line of the file (the restore uses optimize("s",on)). No include guard: one inclusion for each item type.
#ifndef FABLE_SPEED_DELETING_DTOR_ITEM
#error define FABLE_SPEED_DELETING_DTOR_ITEM first
#endif
#ifndef FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED   // for a const item, whose class the including file has declared
class FABLE_SPEED_DELETING_DTOR_ITEM;
#endif
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
template<> inline CIntelligentPointer<FABLE_SPEED_DELETING_DTOR_ITEM>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<FABLE_SPEED_DELETING_DTOR_ITEM>::CIntelligentPointer();
template<> inline CIntelligentPointer<FABLE_SPEED_DELETING_DTOR_ITEM>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<FABLE_SPEED_DELETING_DTOR_ITEM>) == 8);
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#undef FABLE_SPEED_DELETING_DTOR_ITEM
#undef FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
