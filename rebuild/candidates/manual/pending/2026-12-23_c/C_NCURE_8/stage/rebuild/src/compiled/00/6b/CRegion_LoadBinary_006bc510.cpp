// Leaf: ?LoadBinary@CRegion@@QAEXAAVCDataInputStream@@@Z
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY   // vector<long>::_M_fill_insert 0x00440F00 (speed code) is only called in retail: declared, so this object carries no copy of it
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_LOADFROMFILE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CDATAINPUTSTREAM_LOADGAME_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CRegion.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDataInputStream.h"

#include "engine/CRegionDefinition.inl"
static FABLE_FORCEINLINE void ResizeVisMaps(std::vector<long>& maps, unsigned int count, const long& value)
{
    if (count < maps.size()) {
        maps.erase(maps.begin() + count, maps.end());
    } else {
        maps.insert(maps.end(), count - maps.size(), value);
    }
}

void CRegion::LoadBinary(CDataInputStream& stream)
{
    long numMaps = stream.ReadSLONG();
    long numVisMaps = stream.ReadSLONG();
    Maps.resize(numMaps);
    for (long i = 0; i < numMaps; ++i)
        Maps[i] = stream.ReadSLONG();
    ResizeVisMaps(VisMaps, numVisMaps, 0L);
    for (long j = 0; j < numVisMaps; ++j)
        VisMaps[j] = stream.ReadSLONG();
    Name = stream.ReadPresizedString();
    DisplayName = stream.ReadPresizedString();
    AssignRegionDefinition(RegionDefName, PDef, stream.ReadPresizedString());
    MiniMapGraphic = stream.ReadPresizedString();
    AppearOnWorldMap = stream.ReadEBOOL();
    CreatureGenerationEnabled = stream.ReadEBOOL();
    SoundThemesEnabled = stream.ReadEBOOL();
    MiniMapScale = stream.ReadFloat();
    MiniMapOffset.X = (float)stream.ReadSLONG();
    MiniMapOffset.Y = (float)stream.ReadSLONG();
    WorldMapOffset.X = (float)stream.ReadSLONG();
    WorldMapOffset.Y = (float)stream.ReadSLONG();
    long numExitTextOffsets = stream.ReadSLONG();
    for (long k = 0; k < numExitTextOffsets; ++k) {
        CCharString exitName = stream.ReadPresizedString();
        C2DVector offset = stream.Read2DVector();
        MiniMapRegionExitTextOffsets[exitName] = offset;
    }
}