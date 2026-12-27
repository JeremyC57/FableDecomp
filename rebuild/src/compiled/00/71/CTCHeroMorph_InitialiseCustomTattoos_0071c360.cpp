// CTCHeroMorph::InitialiseCustomTattoos() -- copy the five custom tattoo cards' tattoo files (face, chest, back, arms, legs) into the profile's save directory, then copy the custom tattoo tutorial text there when it is missing and the disk has room
// Leaf: ?InitialiseCustomTattoos@CTCHeroMorph@@IBEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071C360, 1068 bytes, `ret`.
// Callees: CTCBase::GetDefinitionManager 0x006869D0, CDefinitionManager::GetPDefFromInstantiationName 0x009ADA40 (hidden result),
//   CDefClassBase::GetSubDef<CTattooDef> 0x005B1EFC (manifest label is a propagated instantiation name), CTattooDef::
//   CopyCustomTattooToUserDir 0x0071B840; NResourceDirectoryNames::GetTattooUserDir 0x0041A650 / GetTattooDataDir 0x0041A6A0, operator+ 0x0099BF30,
//   PathExists 0x00999230, IsRoomForFile 0x00999AB0, CDiskFileWin32 0x0099AD80 (landed CopyCustomTattooToUserDir model),
//   CopyFileW 0x00998E70.
// Data: L"Custom Tattoo Tutorial.txt" 0x01265BC0.
// B_SH_TATTOO (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x005B1EFC is called with its real body. The CAFile and CDiskFileWin32 models went with kit C_DISKFILE_2.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CTATTOODEF_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CTATTOODEF_TYPENAME
#define FABLE_RETAIL_CTATTOODEF_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_CTATTOODEF_COPYCUSTOMTATTOO
#define FABLE_RETAIL_HERO_ACTIVATE_PASS33
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_TATTOODIRS
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "fable_resource_directories.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTattooDef.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"

// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE_COPYFILE
#define FABLE_RETAIL_CAFILE_ISROOMFORFILE
#include "engine/CDiskFileWin32.h"

void CTCHeroMorph::InitialiseCustomTattoos() const
{
    CDefPointer<const CThingBaseDef> face = GetDefinitionManager().GetPDefFromInstantiationName("OBJECT_TATTOO_CARD_FACE_CUSTOM_01");
    if (!face.IsNull()) {
        CDefPointer<const CTattooDef> tattoo;
        face->GetSubDef(&tattoo);
        tattoo->CopyCustomTattooToUserDir();
    }
    CDefPointer<const CThingBaseDef> chest = GetDefinitionManager().GetPDefFromInstantiationName("OBJECT_TATTOO_CARD_CHEST_CUSTOM_01");
    if (!chest.IsNull()) {
        CDefPointer<const CTattooDef> tattoo;
        chest->GetSubDef(&tattoo);
        tattoo->CopyCustomTattooToUserDir();
    }
    CDefPointer<const CThingBaseDef> back = GetDefinitionManager().GetPDefFromInstantiationName("OBJECT_TATTOO_CARD_BACK_CUSTOM_01");
    if (!back.IsNull()) {
        CDefPointer<const CTattooDef> tattoo;
        back->GetSubDef(&tattoo);
        tattoo->CopyCustomTattooToUserDir();
    }
    CDefPointer<const CThingBaseDef> arms = GetDefinitionManager().GetPDefFromInstantiationName("OBJECT_TATTOO_CARD_ARMS_CUSTOM_01");
    if (!arms.IsNull()) {
        CDefPointer<const CTattooDef> tattoo;
        arms->GetSubDef(&tattoo);
        tattoo->CopyCustomTattooToUserDir();
    }
    CDefPointer<const CThingBaseDef> legs = GetDefinitionManager().GetPDefFromInstantiationName("OBJECT_TATTOO_CARD_LEGS_CUSTOM_01");
    if (!legs.IsNull()) {
        CDefPointer<const CTattooDef> tattoo;
        legs->GetSubDef(&tattoo);
        tattoo->CopyCustomTattooToUserDir();
    }
    CWideString destination = NResourceDirectoryNames::GetTattooUserDir() + L"Custom Tattoo Tutorial.txt";
    if (!CAFile::PathExists(destination)) {
        CWideString source = NResourceDirectoryNames::GetTattooDataDir() + L"Custom Tattoo Tutorial.txt";
        if (CAFile::PathExists(source)) {
            CDiskFileWin32 from(source, FILE_ACCESS_READ, 2);
            if (CAFile::IsRoomForFile(from.GetLength(), destination)) {
                CDiskFileWin32 to(destination, FILE_ACCESS_CREATE, 2);
                CAFile::CopyFileW(from, to);
            }
        }
    }
}
