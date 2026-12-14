#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
// Leaf: ?CreateNavMap@CWorldMap@@QAEXJABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@AAVCAFile@@AAVCASuspendableProcess@@@Z
#define FABLE_RETAIL_CNAVIGATORMANAGER_ADDNAVIGATIONMAP_PROCESSREF   // NF173 q4785: AddNavigationMap takes the process by reference (Ego_r.pdb / FableWin.pdb)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_READVAR_DECL
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CMEMORYFILE_OPENFROMFILE
#define FABLE_RETAIL_CNAVIGATORMANAGER_LEVELMAPS
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_NAVIGATORMANAGER
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CWORLDMAP_CREATENAVMAP
#define FABLE_RETAIL_CWORLDMAP_NAVIGATIONSECTION
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/C2DBoxI.h"
#include "engine/CAFile.h"
#include "engine/CMemoryFile.h"
#include "engine/CFileFormatBrush.h"
#include "engine/CNavigatorManager.h"
#include "engine/CMapInfo.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

void CWorldMap::CreateNavMap(long map, const std::set<CCharString>& sections, CAFile& file, CASuspendableProcess& process)
{
    file.SetPosition(0);
    CFileFormatLevel level;
    level.ReadFromFile(file, &process);
    CNavigatorManager& navigator = World.GetNavigatorManager();
    if (level.NavigationSectionsOffset != 0)
    {
        file.SetPosition(level.NavigationSectionsOffset);
        int sections_end;
        file.ReadVar(sections_end, &process);
        CMemoryFile section_table;
        section_table.OpenFromFile(file, sections_end - file.GetPosition(), &process);
        std::pair<CCharString,long> section = GetNavigationSectionOffsetInFile(section_table, sections);
        if (section.second > 0 && !navigator.IsNavigationMapLoadedWithSectionName(map, section.first))
        {
            if (navigator.IsNavigationMapLoaded(map))
                navigator.RemoveNavigationMap(map);
            file.SetPosition(section.second);
            navigator.AddNavigationMap(map, GetMapBox(map), section.first, file, process);
        }
    }
    else if (level.NavigationDataOffset != 0 && !navigator.IsNavigationMapLoaded(map))
    {
        file.SetPosition(level.NavigationDataOffset);
        navigator.AddNavigationMap(map, GetMapBox(map), "", file, process);
    }
}
