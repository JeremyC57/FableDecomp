#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
// Leaf: ?CreateWorldLevelWad@CWorldMap@@QAEXABVCWideString@@0@Z
#define FABLE_RETAIL_CWORLDMAP_WORLDLOAD
#define FABLE_RETAIL_CWORLDMAP_LOADLEVEL
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
// Flags: /Gr /O2 /Oy /W3
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_LEVELDIR
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CAFILE_READVAR_DECL
#include "engine/CDiskFileWin32.h"
#include "engine/CWorldMap.h"
#include "engine/CStringParser.h"
#include "engine/CGenericException.h"
#include "engine/NProgressDisplay.h"
#include "fable_resource_directories.h"

#include "engine/CWADBank.h"

extern bool GAllowDataGeneration;
extern bool g_WADBuildLevels;
unsigned long __cdecl GetDefaultBankBlockSize();
inline void CWorldMap::GetLevelFilesFromWorldFile(const CWideString& worldFile, std::vector<CWideString>& levelFiles)
{
    CDiskFileWin32 file(worldFile, FILE_ACCESS_READ, 2);
    long length = file.GetLength();
    std::vector<char> buffer(length + 1);
    file.Read(&buffer[0], length, 0);
    buffer[file.GetLength()] = 0;
    CParsedItem item;
    CStringParser parser(&buffer[0]);
    CCharString levelName;
    long map = 0;
    while (parser.NextItemExists()) {
        if (parser.PeekNextItemType() != PARSED_ITEM_STRING) {
            parser.ReadNextItem(item);
        } else {
            CCharString token = parser.ReadAsString();
            if (token == "NewMap") {
                NProgressDisplay::DisplayProgress("Getting level files from world map", -1.0f, false, false);
                map = parser.ReadAsInteger();
            } else if (token == "EndMap") {
                if (map != 0) {
                    if (levelFiles.size() < (unsigned int)(map + 1))
                        levelFiles.resize(map + 1);
                    levelFiles[map] = levelName.ToWideString();
                }
            } else if (token == "LoadedOnPlayerProximity") {
                CCharString value = parser.ReadAsString();
                bool loadedOnPlayerProximity = value.EqualsCaseInsensitive("TRUE");
            } else if (token == "LevelName") {
                if (!(parser.ReadAsSymbol() == "\""))
                    throw CGenericException("GetLevelFilesFromWorldFile");
                levelName = NResourceDirectoryNames::GetLevelDir().ToCharString() + parser.ReadAsStringUntilString("\"");
            }
        }
    }
}
void CWorldMap::CreateWorldLevelWad(const CWideString& world, const CWideString& destination)
{
    if (!GAllowDataGeneration || !g_WADBuildLevels)
        return;
    std::vector<CWideString> levels;
    GetLevelFilesFromWorldFile(world, levels);
    NProgressDisplay::DisplayProgress("Opening WAD bank", -1.0f, false, false);
    CWADBank bank;
    bank.OpenFileReadWrite(destination, 0, GetDefaultBankBlockSize());
    bank.BeginUpdateEntries();
    unsigned long count=levels.size();
    for (unsigned long i=1; i<count; ++i) {
        NProgressDisplay::DisplayProgress("Updating WAD bank entries", -1.0f, false, false);
        CWideString level(levels[i]);
        bank.AddFile(level);
        CWideString thing=GetThingFilenameFromLevelFilename(levels[i]);
        bank.AddFile(thing);
    }
    bank.EndUpdateEntries();
    bank.Close();
}
