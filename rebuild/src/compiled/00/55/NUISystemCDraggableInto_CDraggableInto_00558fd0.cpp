// NUISystem::CDraggableInto::~CDraggableInto() -- destroy a drop-target control: delete its owned action list (PActions), then the CHoverable base
// Leaf: ??1CDraggableInto@NUISystem@@UAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00558FD0, 74 bytes, tail-jumps to NUISystem::CHoverable::~CHoverable 0x0055BC30.
// Identity: stores the three NUISystem::CDraggableInto vtables 0x0124B2D4 / 0x0124B2B0 (+4) / 0x0124B2A8 (+0x18)
//   (rtti-vtables.tsv; slot 0 of the primary vtable is the landed `scalar deleting destructor' 0x00559040, which inlines
//   this same body); Ego_r.pdb / FableWin.pdb ??1CDraggableInto@NUISystem@@UAE@XZ. Catalog label "~CDraggableInto" right,
//   module "CDraggableInto" missing its namespace.
// Callees: _List_base<CCountedPointer<NUISystem::CAction> >::clear() 0x005356A0, free 0x00BFEA14 (the list's sentinel),
//   operator delete 0x00BFE9BC (the list object), NUISystem::CHoverable::~CHoverable 0x0055BC30 (landed).
// Layout / shape: the landed 0x00559040 model (three-vptr CHoverable base, PActions +0x16c retail = PDB +0x19c minus the
//   0x30 bytes the retail CHoverable base is smaller); the user destructor is `delete PActions;`, the STLport list
//   destructor inline (out-of-line clear, then `if (_M_node) free`).
// TU: the destructor stands beside the constructor 0x00558EC0 in one translation unit: the class's deleting destructor expands it, so each unit that writes the
//   class's tables needs its body, and the body may be defined once only. That unit is included below; this row has no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCDraggableInto_CDraggableInto_00558ec0.cpp"
