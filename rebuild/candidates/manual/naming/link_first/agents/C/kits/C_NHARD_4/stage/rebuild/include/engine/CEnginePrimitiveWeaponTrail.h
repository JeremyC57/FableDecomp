#ifndef FABLE_ENGINE_CENGINEPRIMITIVEWEAPONTRAIL_H
#define FABLE_ENGINE_CENGINEPRIMITIVEWEAPONTRAIL_H
// Retail opt-in (Codex pass18): full original Ego_r/FableWin member set; native STLport layout.
#include "engine/CEnginePrimitive.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class CEnginePrimitiveWeaponTrail : public CEnginePrimitive {
public:
    enum EWeaponTrailType { WEAPON_TRAIL_TYPE_WEAPON, WEAPON_TRAIL_TYPE_PROJECTILE, WEAPON_TRAIL_TYPE_CREATURE, WEAPON_TRAIL_TYPE_TRAP };
    class CWeaponTrailEntry {
    public:
#ifdef FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
        // Original constructor: native0076de20, both PDB signatures and member order.
        CWeaponTrailEntry(const C3DVector& top,const C3DVector& bottom,float time):Top(top),Bottom(bottom),CreationTime(time){}
        CWeaponTrailEntry(){}
#endif
        C3DVector Top;
        C3DVector Bottom;
        float CreationTime;
    };
#ifdef FABLE_RETAIL_WEAPON_TRAIL_DRAW_PASS29
    CEnginePrimitiveWeaponTrail(unsigned __int64,const std::list<CWeaponTrailEntry>&,unsigned long,unsigned long,EWeaponTrailType,unsigned char,float,float,float,float,EEngineInterpolationSet);
#endif
    std::list<CWeaponTrailEntry> Trail;
    unsigned long GraphicIndex;
    unsigned long GraphicFrame;
    EWeaponTrailType TrailType;
    float SkipPoints;
    float FadeStart;
    unsigned char Alpha;
    float CurrentTime;
    float FallOffTime;
};
#ifdef FABLE_RETAIL_WEAPON_TRAIL_NODE_DEALLOCATE
// 004DA1A4 and 004DB5BB build their list operations for size. The independent
// 0076EFA0 object provides this allocator specialization in its speed form.
namespace std {
typedef _List_node<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> WeaponTrailEntryNode;
template<> inline void allocator<WeaponTrailEntryNode>::deallocate(WeaponTrailEntryNode* node, size_t) {
    if (node) free(node);
}
}
#endif
#ifdef FABLE_RETAIL_WEAPON_TRAIL_LIST_BASE_DTOR_SIZE_BODY
// Opt-in (rows 0x00770350 / 0x00770790, which expand ~_List_base and clear in speed form): their objects' own copies of the two get the bodies of their homes
// 0x004DB5BB and 0x004DA1A4, which are built for size. VC7.1 takes the mode of a template instance at the end of the file, but an explicit specialization is an
// ordinary definition and takes the mode at its own point. The bodies are the default ones (STLport 4.6 _list.h, _list.c). Ends in the mode of the command line.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline void _List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry,allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::clear() {
    typedef _List_node<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> Node;
    Node* cur=(Node*)_M_node._M_data->_M_next;
    while(cur!=_M_node._M_data) {
        Node* tmp=cur;
        cur=(Node*)cur->_M_next;
        tmp->_M_data.~CWeaponTrailEntry();
        _M_node.deallocate(tmp,1);
    }
    _M_node._M_data->_M_next=_M_node._M_data;
    _M_node._M_data->_M_prev=_M_node._M_data;
}
template<> inline _List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry,allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::~_List_base() { clear();_M_node.deallocate(_M_node._M_data,1); }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
FABLE_STATIC_ASSERT_AT(31, sizeof(CEnginePrimitiveWeaponTrail::CWeaponTrailEntry)==28);
FABLE_STATIC_ASSERT_AT(32, sizeof(CEnginePrimitiveWeaponTrail)==48);
#endif
