// CCoda2DSource::CCoda2DSource() -- the CCodaSource constructor (0x00C42D60), then the vftable of this class (0x012B7B88) and the two speaker lists at +0x118 / +0x120, which point to the arrays inside the object
// Leaf: ??0CCoda2DSource@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44580, length 48 bytes.
// Name: GameCODA class; CCodaContext::Create 0x00C3DFD0 constructs each new CCoda2DSource with this function. No PDB and no RTTI cover GameCODA
//   (descriptive_names.tsv line). Until C_LAST_1 the row stood on a local class of its own under the table name CAIStateGroup_Derived.
// Callee: CCodaSource::CCodaSource 0x00C42D60. Table: slots 0 to 8 as the nine virtual functions of engine/CCoda2DSource.h.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR  // slot 0 of the base tables as in 0x00C3C840
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator delete
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE        // CCodaSource::Release, slot 4
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D        // Create, slot 3
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D        // CCodaSource(), declared only
#define FABLE_RETAIL_CCODASOURCE_EAX              // slots 5 to 8
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#define FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
#define FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE
#include "engine/CCoda2DSource.h"

CCoda2DSource::CCoda2DSource()
{
    m_SpeakerGains.pParams = m_SpeakerGain;
    m_SpeakerLevels.pParams = m_SpeakerLevel;
}
