// Leaf: ?IsOpen@CCachedFile@@UBE_NXZ
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CCachedFile.h (opt-ins none); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?IsOpen@CCachedFile@@UBE_NXZ.
#include "fable_string.h"
#include "engine/CCachedFile.h"

bool CCachedFile::IsOpen() const { return Opened; }
