// std::__copy(const CTCSmokeGenerator::CGenerationPos*, const CTCSmokeGenerator::CGenerationPos*, CTCSmokeGenerator::CGenerationPos*, const random_access_iterator_tag&, int*)
// Leaf: ??$__copy@PBVCGenerationPos@CTCSmokeGenerator@@PAV12@H@std@@YIPAVCGenerationPos@CTCSmokeGenerator@@PBV12@0PAV12@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00722C90, length 96 bytes.
// Name: by form (STLport 4.6 _algobase.h template instance; its landed caller 0x00722F30 binds this spelling); no PDB name set has it.
// STLport random-access __copy, /Gr TU (__fastcall: first in ecx, last in edx, result + the tag reference + the distance pointer on
// the stack, `ret 0Ch`); the count is last - first, counted down; the advanced result is returned.
// Element (Ego_r.pdb): CTCSmokeGenerator::CGenerationPos, 0x14 bytes = C3DVector Pos +0, CIntelligentPointer<CThing> +0xC, assigned as
// SetPItem(other.GetPItem()) (0x00A01B50 / 0x00A01B90).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCSmokeGenerator.h"
template CTCSmokeGenerator::CGenerationPos* __fastcall std::__copy(const CTCSmokeGenerator::CGenerationPos*, const CTCSmokeGenerator::CGenerationPos*, CTCSmokeGenerator::CGenerationPos*, const std::random_access_iterator_tag&, int*);
