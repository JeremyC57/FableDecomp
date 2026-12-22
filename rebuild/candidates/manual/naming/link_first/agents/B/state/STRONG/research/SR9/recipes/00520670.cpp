// Leaf: ?LoadHeroStateBinary@CThingManager@@QAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "stlport/fable_containers.h"
#include "engine/CThingManager.h"
#include "fable_game.h"
#include "engine/CWorld.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CArray.h"
#include "engine/CCompressorZlib.h"
namespace NProgressDisplay {
    void __fastcall DisplayProgress(const CCharString&,float,bool,bool);
}
#pragma auto_inline(off)
// 0x0040FE60 / 0x0040F8A0: the scalar traits readers (an inline ReadType<T> of 4 bytes each).
#pragma auto_inline(on)
template<> inline void CPersistContext::Transfer<long>(long& val) {
    CheckCRC("");
    CPersistTraits<long> traits;
    switch(Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream,val);break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream,val);break;
    }
}
template<> inline void CPersistContext::Transfer<unsigned long>(unsigned long& val) {
    CheckCRC("");
    CPersistTraits<unsigned long> traits;
    switch(Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream,val);break;
    case MODE_SAVE_BINARY: traits.TransferBinaryOut(*PSaveStream,val);break;
    }
}
void CThingManager::LoadHeroStateBinary(CPersistContext& context) {
    const CWorldMap& world_map=Component.PeekWorld().PeekWorldMap();
    long no_scripts=0;
    context.Transfer(no_scripts);
    for(long c1=0;c1<no_scripts;++c1) {
        long script_size=0;
        context.Transfer(script_size);
        if(script_size>0) {
            NProgressDisplay::DisplayProgress("Loading entities from script 1",-1.0f,false,false);
            CMemoryDataInputStream script_is;
            script_is.OpenMemorySource(context.GetPLoadStream()->ReadConstData(script_size),script_size);
            CPersistContext script_context(script_is,true);
            unsigned long num_sections=0;
            script_context.Transfer(num_sections);
            unsigned long data_size=0;
            script_context.Transfer(data_size);
            unsigned long uncompressed_size=0;
            script_context.Transfer(uncompressed_size);
            CArray<unsigned char> uncompressed_data(uncompressed_size);
            const unsigned char* compressed_data=script_context.GetPLoadStream()->ReadConstData(data_size);
            CCompressorZlib compressor_zlib;
            unsigned long output_size=compressor_zlib.InternalDecompress(compressed_data,data_size,uncompressed_data.GetAsCArray(),uncompressed_size);
            CMemoryDataInputStream is(uncompressed_data.GetAsCArray(),uncompressed_size);
            unsigned long level_id=is.ReadULONG();
            CCharString name=is.ReadNullTerminatedString();
            unsigned long section_size=is.ReadULONG();
            CMemoryDataInputStream section_is(is.ReadConstData(section_size),section_size);
            unsigned long entity_size=section_is.ReadULONG();
            CMemoryDataInputStream entity_is(section_is.ReadConstData(entity_size),entity_size);
            CPersistContext entity_context(entity_is,true);
            NProgressDisplay::DisplayProgress("Loading entities from script 2",-1.0f,false,false);
            LoadSingleThing(entity_context,1);
            NProgressDisplay::DisplayProgress("Loading entities from script 3",-1.0f,false,false);
            CCharString script;
            script_context.Transfer(script);
        }
    }
}