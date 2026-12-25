#ifndef FABLE_ENGINE_NUISYSTEM_CDRAGGABLEINTO_H
#define FABLE_ENGINE_NUISYSTEM_CDRAGGABLEINTO_H
#ifdef FABLE_RETAIL_CDRAGGABLEINTO_OVERRIDES
#ifndef FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_FORWARDS
#define FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_FORWARDS
#endif
#endif
// NUISystem::CDraggableInto (new, chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent allocates it): RTTI .?AVCDraggableInto@NUISystem@@
// with the single direct base NUISystem::CHoverable at +0 (ghidra_out/rtti_bases.tsv). Ego_r.pdb members (struct_layouts_egor.tsv) sit 0x30
// lower in retail (on the retail CHoverable, sizeof 0x16c), minus 4 after each STLport vector; constructor 0x00558EC0 (retail
// `push 0x170 ; call operator new` in CreateComponent). Name set: Ego_r.pdb / FableWin.pdb ??0CDraggableInto@NUISystem@@QAE@J@Z.
// Only the constructor is declared (the factory row calls nothing else).
#include "engine/NUISystem_CClickable.h"
namespace NUISystem {
class CDraggableInto : public CHoverable {
public:
    CDraggableInto(long);                                                       // 0x00558EC0
#ifdef FABLE_RETAIL_CDRAGGABLEINTO_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the tables 0x0124B2D4 and 0x0124B2B0 differ from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual ~CDraggableInto();                                          //   0 0x00558FD0; written in both PDBs
    virtual void ProcessEvent(EEvent);                                  //   1 0x00558D90 (CObserver's table)
    virtual void AddAction(CCountedPointer<CAction>&);                  //  66 0x00558F40
protected:
    virtual void ExecuteActions(std::list<CCountedPointer<CAction> >*); // 131 0x00558DE0
public:
#endif
#ifdef FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_GETDATAFROMDEF
    // NF79 opt-in (round 7, row 0x00558E10): Ego_r.pdb + FableWin.pdb ?GetDataFromDef@CDraggableInto@NUISystem@@QAEXXZ, out of line at
    // 0x00558E10 (Ego_r donor order Initialise / ProcessEvent / ExecuteActions / GetDataFromDef / ctor = retail 0x00558D80 / 0x00558D90 /
    // 0x00558DE0 / 0x00558E10 / 0x00558EC0). Declaration only, no layout change.
    void GetDataFromDef();                                                      // 0x00558E10
#endif
protected:
    std::list<CCountedPointer<CAction> >* PActions;                 // +0x16c (Ego_r +0x19c)
#ifdef FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_FORWARDS
    // Opt-in (PLAN6 producer P3, kit P3_NUIFWD; F1-H1, override of an existing NUISystem::CHoverable slot, declaration only, no new slot, no layout change):
    // Ego_r.pdb + FableWin.pdb ?Initialise@CDraggableInto@NUISystem@@UAEXXZ: vtable slot 43 = 0x00558D80, a jmp to the base body.
public:
    virtual void Initialise();                                          // 43 0x00558D80
#endif
};
}
FABLE_STATIC_ASSERT_AT(17, sizeof(NUISystem::CDraggableInto) == 0x170);
#endif
