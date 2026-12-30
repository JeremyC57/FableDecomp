// CKeyedVectorVector_00728f80::resize(unsigned int newSize) -- STLport one-argument resize of a vector of {key, vector} records: resize(newSize, value_type()) with a default record (key left unset, empty vector) built and destroyed in the frame
// Leaf: ?resize@?$vector@VCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@V?$allocator@VCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00728F80, length 46 bytes, `ret 4`; no references (an unreferenced
// instantiation in the CTCCreatureExpression neighbourhood). The two-argument resize 0x00728F20 (manifest
// "vector<unsigned int>::resize", propagated) strides 16 bytes (`sar edi,4`); the record's only destructor call is on its
// +4 member, 0x005BC0D3 (manifest "CActiveFile::OnReadFinished", propagated) = a vector destructor (_Destroy of the range
// through a tag, then free(start)). The element types are not recoverable (descriptive names); the manifest label
// (_Dest_val<allocator<pair<CCharString,CScriptInfo>>>) is propagated and wrong.
// Shape: the landed resize(n) form (0x0056A230): the record's user default constructor leaves the key word alone and
// zeroes the inner vector's three words from one `xor eax,eax`; passed by address with the count, `this` left in ecx; the
// record's inline destructor is the inner vector's out-of-line one.
// Name fix (agentNF54, nf44:5): the local CItemVector_00728f80 stand-in is gone: the member is the shared std::vector<CEngineTextureMorph>
//   (engine/CEngineTextureMorph.h), whose destructor stays the out-of-line COMDAT (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE) and binds
//   FableWin.pdb ??1?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAE@XZ (retail 0x005BC0D3).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CTCAppearanceMorphBase.h"
typedef CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts TParts;

template void std::vector<TParts>::resize(unsigned int);
