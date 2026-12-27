// CSalOutputOpenAL::CSalOutputOpenAL() -- no source, no buffers
// Leaf: ??0CSalOutputOpenAL@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57780, length 48 bytes.
// Name: descriptive (engine/CSalOutputOpenAL.h); the constructor stores the class table 0x012B8ED4.
// Naming (kit C_PKTABLES_4): the self was ??0CVtable_012b8ed4@@QAE@XZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY   // the deleting destructor of the base that this object writes is then retail's form (0x00C572D0)
#include "engine/CSalOutputOpenAL.h"

CSalOutputOpenAL::CSalOutputOpenAL()
{
    m_pBuffers = 0;
    m_bufferCount = 0;
    m_sourceCreated = false;
    m_buffersCreated = false;
}
