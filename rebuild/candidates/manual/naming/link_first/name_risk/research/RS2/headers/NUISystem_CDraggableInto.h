#ifndef FABLE_ENGINE_NUISYSTEM_CDRAGGABLEINTO_H
#define FABLE_ENGINE_NUISYSTEM_CDRAGGABLEINTO_H
// NUISystem::CDraggableInto (new, chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent allocates it): RTTI .?AVCDraggableInto@NUISystem@@
// with the single direct base NUISystem::CHoverable at +0 (ghidra_out/rtti_bases.tsv). Ego_r.pdb members (struct_layouts_egor.tsv) sit 0x30
// lower in retail (on the retail CHoverable, sizeof 0x16c), minus 4 after each STLport vector; constructor 0x00558EC0 (retail
// `push 0x170 ; call operator new` in CreateComponent). Name set: Ego_r.pdb / FableWin.pdb ??0CDraggableInto@NUISystem@@QAE@J@Z.
// Only the constructor is declared (the factory row calls nothing else).
#include "engine/NUISystem_CClickable.h"
#include "stlport/fable_containers.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
namespace NUISystem {
class CDraggableInto : public CHoverable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDraggableInto();
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddAction(CCountedPointer<NUISystem::CAction> &);
protected:
    virtual void ExecuteActions(std::list<CCountedPointer<NUISystem::CAction>,std::allocator<CCountedPointer<NUISystem::CAction> > > *);

public:
    CDraggableInto(long);                                                       // 0x00558EC0
#ifdef FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_GETDATAFROMDEF
    // NF79 opt-in (round 7, row 0x00558E10): Ego_r.pdb + FableWin.pdb ?GetDataFromDef@CDraggableInto@NUISystem@@QAEXXZ, out of line at
    // 0x00558E10 (Ego_r donor order Initialise / ProcessEvent / ExecuteActions / GetDataFromDef / ctor = retail 0x00558D80 / 0x00558D90 /
    // 0x00558DE0 / 0x00558E10 / 0x00558EC0). Declaration only, no layout change.
    void GetDataFromDef();                                                      // 0x00558E10
#endif
protected:
    std::list<CCountedPointer<CAction> >* PActions;                 // +0x16c (Ego_r +0x19c)
};
}
FABLE_STATIC_ASSERT_AT(17, sizeof(NUISystem::CDraggableInto) == 0x170);
#endif
