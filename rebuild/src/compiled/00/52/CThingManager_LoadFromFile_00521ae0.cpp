// Leaf: ?LoadFromFile@CThingManager@@QAEXV?$CCountedPointer@VCAFile@@@@JV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@4@PAVCASuspendableProcess@@H@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_ALLOCATECLASS
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_ISBINARY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGMANAGER_LOADSINGLE
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_DEAD
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ONACTIVATEENTITY
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELLOADER_LOADALL
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CTHINGMANAGER_WORLDLOAD
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CCountedPointer.h"
#include "engine/CThingManager.h"
#include "engine/CStringParser.h"
#include "engine/NProgressDisplay.h"
#include "stlport/fable_map.h"

void CThingManager::LoadFromFile(CCountedPointer<CAFile> file, long version, std::set<CCharString> names, std::vector<CThing*>& things,
                                 CASuspendableProcess* process, int mode)
{
    CurrentlyLoading = true;
    SerialisingGameState = false;
    long loadMode = mode;
    if (mode == 3) {
        switch (GlobalThingLoadingBehaviour) {
        case 1:
            loadMode = 1;
            break;
        case 2:
            loadMode = 0;
            break;
        }
    }
    NProgressDisplay::DisplayProgress("Thing Manager: Load From File", -1.0f, false, false);
    CCharString text;
    text.LoadFromFile(*file, process, -1);
    CStringParser parser(text, 0, CCharString("", -1), 0);
    NProgressDisplay::DisplayProgress("Thing Manager: Load From File End", -1.0f, false, false);
    long fileVersion = 0;
    if (parser.SkipPastNextItemIfIs("Version")) {
        fileVersion = (long)parser.ReadAsFloat();
        parser.SkipPastNextItemIfIs(";");
    }
    LoadEntitiesFromScript(text, fileVersion, version, names, process, loadMode, things);
    CurrentlyLoading = false;
}