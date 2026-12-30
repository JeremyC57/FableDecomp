// std::vector::_M_allocate_and_copy(unsigned int n, Input first, Input last) -- allocate space and copy-construct the record range.
// Leaf: ??$_M_allocate_and_copy@PBVCDataElement@CVertexStreamFormat@@@?$vector@VCDataElement@CVertexStreamFormat@@V?$allocator@VCDataElement@CVertexStreamFormat@@@std@@@std@@IAEPAVCDataElement@CVertexStreamFormat@@IPBV23@0@Z
// Identity: proven; own vector op=0xA5E4D0 shares uninitialized-copy0xA5DDE0 with vector copy0xA5E0A0; that copy is local CVertexStreamFormat::DataElements at0xAB3B40 (J076 proof); PDB8-byte CDataElement Register/DataType; const source from vector assignment, malloc0xBFEA0E.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5DEE0.
// Form: as row 0x00718FB0 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
#include "engine/CVertexStreamFormat.h"
template CVertexStreamFormat::CDataElement * std::vector<CVertexStreamFormat::CDataElement, std::allocator<CVertexStreamFormat::CDataElement> >::_M_allocate_and_copy<CVertexStreamFormat::CDataElement const *>(unsigned int, CVertexStreamFormat::CDataElement const *, CVertexStreamFormat::CDataElement const *);
