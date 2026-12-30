// Leaf: ?_M_create_node@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@ABU?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@2@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
namespace std {
typedef pair<CCharString const, CScriptGameResourceObjectScriptedThingBase> CNodeValue;
typedef _Rb_tree<CCharString, CNodeValue, _Select1st<CNodeValue>, less<CCharString>, allocator<CNodeValue> > CNodeTree;
// malloc and the copy constructor called directly, as Fable.exe does: STLport's body through allocate() writes a copy of allocate that differs from 0x00E9A270.
template <>
CNodeTree::_Link_type CNodeTree::_M_create_node(const CNodeValue& value)
{
    _Link_type node = (_Link_type)malloc(sizeof(_Rb_tree_node<CNodeValue>));
    new (&node->_M_value_field) CNodeValue(value);
    return node;
}
template CNodeTree::_Link_type CNodeTree::_M_create_node(const CNodeValue&);
}
