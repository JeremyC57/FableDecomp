// SExpSpendUndo::~SExpSpendUndo() -- the experience-spend undo record's destructor: its four list<long> histories (Wills, Skills, Strengths, Generals) destroyed in reverse order, the first by tail call
// Leaf: ??1SExpSpendUndo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005797FA, 35 bytes.
// Identity: Ego_r.pdb ??1SExpSpendUndo@@QAE@XZ. Callers: CTCInventoryExperience::BuyAbility 0x005785B3 / BuyStat 0x005786B5 (their SExpSpendUndo
//   locals), the pair<const EHeroTrainableStatType / EHeroAbility, SExpSpendUndo> scalar deleting destructors 0x005799DE / 0x005799FD and the four
//   `add ecx,4 ; jmp` pair destructors after this body. Each list member's destructor is the inline ~list, which calls
//   _List_base<long, allocator<long> >::~_List_base 0x0042AB73 out of line.
// Model: the shared record of engine/CTCInventoryExperience.h, whose destructor is the compiler's own; the units that hold the two undo maps emit it as a
//   pick-any copy, and so does this file (it was a strong definition over a local copy of the record).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryExperience.h"

// A file-local use keeps the compiler-generated destructor in this object.
namespace {
void DestroyRecord(SExpSpendUndo* record) { record->~SExpSpendUndo(); }
typedef void (*DestroyRecordPtr)(SExpSpendUndo*);
DestroyRecordPtr AddressOfDestroyRecord() { return &DestroyRecord; }
}
