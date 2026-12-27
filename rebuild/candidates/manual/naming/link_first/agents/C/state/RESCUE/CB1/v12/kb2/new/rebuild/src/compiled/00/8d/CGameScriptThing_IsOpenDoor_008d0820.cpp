// Leaf: ?CGameScriptThing_IsOpenDoor@@YI_NPAX@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CScriptThingEntity;
#include "engine/ETCInterfaceType.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CThingComponentMap;
bool __fastcall CGameScriptThing_IsOpenDoor(void* thisptr)
{
    char* subobj = (char*)thisptr + 0xc;
    char* ent;

    if (((CScriptThingEntity*)(((CBaseIntelligentPointer*)(subobj))->GetPItem()))
        && !(*(unsigned char*)((char*)((CScriptThingEntity*)(((CBaseIntelligentPointer*)(subobj))->GetPItem())) + 0x91) & 0x1)
        && (ent = (char*)((CScriptThingEntity*)(((CBaseIntelligentPointer*)(subobj))->GetPItem())), (*(unsigned char*)(ent + 0x24) & 0x40)))
    {
        const CThingComponentMap* mapObj = (const CThingComponentMap*)(ent + 0x44);

        ETCInterfaceType key = TCI_DOOR;
        CThingComponentMap::const_iterator node = mapObj->LowerBound(key);
        CThingComponentMap::const_iterator endNode = mapObj->end();

        if (node != endNode && node->first <= TCI_DOOR)
            ;
        else
            node = endNode;

        char* value = reinterpret_cast<char*>(node->second);

        return *(unsigned char*)(value + 0x12) == 0
            && *(unsigned char*)(value + 0x13) == 0
            && *(unsigned char*)(value + 0x10) != 0;
    }
    return false;
}