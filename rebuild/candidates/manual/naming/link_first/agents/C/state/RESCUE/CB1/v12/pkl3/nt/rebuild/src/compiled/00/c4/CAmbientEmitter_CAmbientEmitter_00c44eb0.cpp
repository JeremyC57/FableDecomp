// CAmbientEmitter::CAmbientEmitter(CResourceWorld* world, void* owner) -- EH-framed constructor (the manifest's "OnResourceAllocate" is the propagated caller label): stores the world (+0) and owner (+4), builds the +8 part from the owner's +8 part's value at +0x1c (@ 0x00C1E750, ctor @ 0x00C23C10, state 0), the +0x20 part from the +8 part (ctor @ 0x00C45660, state 1), the 0x12B7CE8 container at +0x50 (root 0x12B1AB0 inline, node @ 0x00C194F0; states 1-3, the container pointer homed in the dead world argument slot) and the +0x80 array sized by the world's resource lookup (@ 0x00C36CF0 through the resource table at +0 with the count at +0x164; ctor @ 0x00C61B90, state 4), then registers itself with the world's +0x14 registry (slot 0x24) and runs the two initialisers (@ 0x00C44C50, @ 0x00C44CE0)
// Leaf: ??0CAmbientEmitter@@QAE@PAUCResourceWorld@@PAX@Z
// Naming (naming wave 23, DECISIONS_W22_RESOLVED item 1): the class is the CAmbientEmitter (destructor 0x00C44F80; `new CAmbientEmitter(this, owner)` in CResourceWorld::AllocateFor 0x00C36180, whose bound spelling this definition takes); was the stand-in CResourceAllocation_00c44eb0 on CWorld_00c44eb0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44EB0, oracle length 195 bytes. Built under /EHsc.
// Retail bytes:  ... mov eax,[esp+14h] ; push esi ; mov esi,ecx ; mov [esi],eax ; mov eax,[esp+1Ch] ; mov [esi+4],eax ; mov ecx,[eax+8] ; push edi ; mov [esp+8],esi ; lea edi,[esi+8] ; call Get1C ; push eax ; mov ecx,edi ; call CPart8::CPart8 ; push edi ; lea ecx,[esi+20h] ; mov dword ptr [esp+18h],0 ; call CPart20::CPart20 ; lea eax,[esi+50h] ; lea ecx,[eax+8] ; mov [esp+1Ch],eax ; mov [eax+4],ecx ; push 0 ; mov byte ptr [esp+18h],2 ; mov dword ptr [eax],12B7CE8h ; call CNode::CNode ; mov eax,[esi] ; mov ecx,[eax+164h] ; push ecx ; mov ecx,[eax] ; mov byte ptr [esp+18h],3 ; call Lookup ; push eax ; lea ecx,[esi+80h] ; call CArray::CArray ; mov eax,[esi] ; mov edx,[eax+14h] ; lea ecx,[eax+14h] ; push esi ; mov byte ptr [esp+18h],4 ; call [edx+24h] ; mov ecx,esi ; call Init1 ; mov ecx,esi ; call Init2 ; ... mov eax,esi ; ... ret 8
// The container root and the container destructors are out of line (0x00C452C0 / 0x00C45750).
// Table (kit C_PKLISTS_3, 2026-12-25): the emitter with its members is that of libpk/CAmbientEvent.h (local classes named by address before), so the row writes the table 0x012B7CE8 of
//   the sound list whole. Naming: 0x00C1E750 is the item count of the definition's group, 0x00C36CF0 is CGridCursor::CountCells.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME
#include "libpk/CResourceRegistry.h"

struct C_00c1e750 { unsigned long M(); };                      // 0x00C1E750
struct CAmbientDefGroup { unsigned char _00[8]; C_00c1e750* m_pItems; };   // the definition up to +0x08

CAmbientEmitter::CAmbientEmitter(CResourceWorld* world, void* definition)
    : World(world), Definition(static_cast<CAmbientDef*>(definition)), Nodes(static_cast<CAmbientDefGroup*>(definition)->m_pItems->M()),
      Events(reinterpret_cast<PKCTRAllocator*>(&Nodes)), Sounds(0), Cells(World->m_pCursor->CountCells(World->m_164))
{
    World->m_entries.Add(this);
    InitializeThingFilters();
    AcquireSounds();
}
