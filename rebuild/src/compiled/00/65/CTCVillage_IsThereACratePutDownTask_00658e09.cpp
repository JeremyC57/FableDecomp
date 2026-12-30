// Leaf: ?IsThereACratePutDownTask@CTCVillage@@QBE_NXZ
// CTCVillage::IsThereACratePutDownTask() const -- whether an available put-down task stands in the crate-task list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658E09, oracle length 47 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; push edi ; mov edi,ecx ; mov eax,[edi+60h] ; mov esi,[eax] ; cmp esi,eax ; je F ; L: mov ecx,[esi+8] ; cmp byte ptr [ecx+18h],0 ; jne N ; mov eax,[ecx] ; call [eax+10h] ; test al,al ; jne T ; N: mov esi,[esi] ; cmp esi,[edi+60h] ; jne L ; F: xor al,al ; pop edi ; pop esi ; ret ; T: mov al,1 ; jmp <pop/ret>
// Walks CrateTasks (PDB +0xD0; retail +0x60, see the layout note) for a task whose Pickup (+0x18) is false, a put-down
// task, and which is available (IsTaskAvailable, virtual slot 4 of the task).
// Layout note: in the shipped binary a std::vector / CArray / map / set / CVectorMap is 4 bytes
// smaller than in Ego_r.pdb (the editor build carries an extra word per container) and a
// std::list is 8 bytes smaller (retail keeps only the head pointer; the PDB list is 0xC bytes).
// A retail std::vector is {first, last, end} with `first` at +0. Members after such containers
// therefore sit earlier than the generated engine header says: 4 bytes per vector/map/set/CArray
// and 8 bytes per list that precede them.
//
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE_CRATEPUTDOWN_DECL
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_WAREHOUSE_MOVE_CRATES_PASS29
#include "engine/CThing.h"
#include "engine/CTCVillage.h"
#include "engine/CVillageTaskCarryCrate.h"
#pragma optimize("s",on)

bool CTCVillage::IsThereACratePutDownTask() const
{
    // end() is re-read every iteration (the virtual call could change the list)
    for (std::list<CCountedPointer<CVillageTaskCarryCrate> >::const_iterator it = CrateTasks.begin(); it != CrateTasks.end(); ++it) {
        const CVillageTaskCarryCrate* task = (*it).Data;
        if (!task->IsPickup() && task->IsTaskAvailable())
            return true;
    }
    return false;
}
