// std::vector::_M_allocate_and_copy(unsigned int n, Input first, Input last) -- allocate space and copy-construct the record range.
// Leaf: ??$_M_allocate_and_copy@PBVCDataElement@CVertexStreamFormat@@@?$vector@VCDataElement@CVertexStreamFormat@@V?$allocator@VCDataElement@CVertexStreamFormat@@@std@@@std@@IAEPAVCDataElement@CVertexStreamFormat@@IPBV23@0@Z
// Identity: proven; own vector op=0xA5E4D0 shares uninitialized-copy0xA5DDE0 with vector copy0xA5E0A0; that copy is local CVertexStreamFormat::DataElements at0xAB3B40 (J076 proof); PDB8-byte CDataElement Register/DataType; const source from vector assignment, malloc0xBFEA0E.
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"

typedef CVertexStreamFormat::CDataElement Element;
template Element* std::vector<Element>::_M_allocate_and_copy<const Element*>(unsigned int, const Element*, const Element*);
