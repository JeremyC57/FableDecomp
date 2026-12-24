// std::__copy(const CCountedPointer<NCameraModes::CSubComponentBase>*, const CCountedPointer<NCameraModes::CSubComponentBase>*, CCountedPointer<NCameraModes::CSubComponentBase>*, const random_access_iterator_tag&, int*)
// Leaf: ??$__copy@PBV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084F130, length 115 bytes.
// Name: by form (STLport 4.6 _algobase.h template instance; its landed caller 0x0084F740 binds this spelling); no PDB name set has it.
// STLport random-access __copy, /Gr TU (__fastcall: first in ecx, last in edx, result + the tag reference + the distance pointer on
// the stack, `ret 0Ch`); the count is last - first, counted down; the advanced result is returned.
// Each assignment is the inlined CCountedPointer::operator=: when the count blocks differ, release the destination's block (DeleteFunc,
// operator delete 0x00BFE9BC at zero), take over Data and Info and count up. One of 14 bodies of this shape.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NCameraModes { class CSubComponentBase; }
template CCountedPointer<NCameraModes::CSubComponentBase>* __fastcall std::__copy(const CCountedPointer<NCameraModes::CSubComponentBase>*, const CCountedPointer<NCameraModes::CSubComponentBase>*, CCountedPointer<NCameraModes::CSubComponentBase>*, const std::random_access_iterator_tag&, int*);
