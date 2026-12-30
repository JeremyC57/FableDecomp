// std::list<CIntelligentPointer<const CThing> >::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x0043F230) then free the sentinel node
// Leaf: ??1?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/44/CActiveFile_OnReadFinished_004406a0.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x0043F230) ; if (sentinel) free(sentinel)`; the label was propagated across 165 byte-twins. T: its only caller 0x0076D900 (CTCEnemy) destroys EnemyThings and AllyThings with it
// Retail: Fable.exe (TLC, VC7.1) @ 0x004406A0, 25 bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE                        // clear 0x0043F230 has its own row
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
typedef std::list<CIntelligentPointer<const CThing> > CEnemyList;

namespace {
void ReferenceListDestructor(CEnemyList* list)                       // Fidelity: scaffolding, not retail: makes the compiler write the implicit destructor
{
    list->CEnemyList::~list();
}
void (*const s_reference)(CEnemyList*) = ReferenceListDestructor;
}
