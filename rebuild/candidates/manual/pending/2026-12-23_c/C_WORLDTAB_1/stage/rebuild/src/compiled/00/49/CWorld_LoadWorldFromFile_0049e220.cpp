// CWorld::LoadWorldFromFile(CAFile& file, long version), slot 2 of the class table 0x012390F0 -- Retail: Fable.exe (TLC, VC7.1) function @ 0x0049E220.
// Leaf: ?LoadWorldFromFile@CWorld@@UAEXAAVCAFile@@J@Z
// The file position is put back after the world map has read its part; the two times are read and not used.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CIDrawWorld.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CAFile.h"

double __fastcall GFGetTime();   // 0x009E1BC0

void CWorld::LoadWorldFromFile(CAFile& file, long version)
{
    GFGetTime();
    long position = file.GetPosition();
    PWorldMap->LoadFromFile(file, version);
    file.SetPosition(position);
    PostLoadInit();
    GFGetTime();
}
