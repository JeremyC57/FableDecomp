// public: __thiscall NFire::CFirePoint::CFirePoint(NFire::CFirePoint const &)
// Leaf: ??0CFirePoint@NFire@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007813D0, length 123 bytes.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (out of line),
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90 (each x2);
// vtable 0x01238C6C = CIntelligentPointer<CThing>.
// Layout: Ego_r.pdb CFirePoint (44 bytes), as the landed CFirePoint constructor 0x00781200.
// Shape: the implicit-style member-wise copy in declaration order; the CIntelligentPointer copy constructor is inline
// (base ctor, vtable store, SetPItem(other.GetPItem())), its member address held in ebx for both calls.
// Name: as in the PDB name sets; the class is the one of the shared header.
// The copy constructor is compiler-generated in the type records of Ego_r.pdb and FableWin.pdb: engine/NFire_CFirePoint.h declares none.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/NFire_CFirePoint.h"
inline void* operator new(unsigned int, void* place) { return place; }

// Fidelity: scaffolding, not retail: makes the compiler write the pick-any copy constructor of this class; internal to this TU, never called.
namespace {
void EmitCFirePointCopy(void* place, const NFire::CFirePoint& other) { new (place) NFire::CFirePoint(other); }
}
