// CTCHeroOpinionDeedLog::Decriminalise(long handle) -- looks the deed up in OpinionDeedMap and, when it exists, clears IsCrime and resets ExtraData to -1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C59A0, length 60 bytes.
// Leaf: ?Decriminalise@CTCHeroOpinionDeedLog@@QAEXJ@Z
// NF539 (2026-11-30; item 5): the registered descriptive self ?DecriminaliseDeed@CTCHeroOpinionDeedLog@@QAEXJ@Z respelled to Ego_r.pdb /
//   FableWin.pdb ?Decriminalise@CTCHeroOpinionDeedLog@@QAEXJ@Z (the only same-signature PDB member no record binds). Second source:
//   the body clears the deed's Ego_r COpinionDeed +0x23 IsCrime and resets +0x24 ExtraData; Ego_r tc_hero_opinion_deed_log.obj #11,
//   57 B v 60 here. Caller 0x00684050 (DecriminaliseAllKnownCrimes) respelled with it.
// NF542 (2026-11-30; item 3, NF539-1 tie-break, call target): the agree_pdb 0x00684050 DecriminaliseAllKnownCrimes calls two
//   CTCHeroOpinionDeedLog members, GetDeedFromHandle 0x006C58F0 and this address; its Ego_r.exe twin (0x00591D30) calls
//   GetDeedFromHandle (0x006FCC20) and ?Decriminalise@CTCHeroOpinionDeedLog@@QAEXJ@Z (0x006FCE50) and nothing else of the class, and
//   FableWin.exe's (0x01F48B90) calls the same two (ILT 0x0183BCC4 / 0x01806132). The other four QAEXJ addresses are not called there.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail bytes: push ecx ; push esi ; lea esi,[ecx+0Ch] ; lea eax,[esp+0Ch] ; push eax ; lea ecx,[esp+8] ; push ecx ; mov ecx,esi ; call find ;
//               mov ecx,[esi] ; mov eax,[esp+4] ; cmp eax,ecx ; pop esi ; je E ; mov ecx,[eax+14h] ; test ecx,ecx ; je E ; mov edx,ecx ;
//               mov byte ptr [edx+23h],0 ; mov eax,[eax+14h] ; mov dword ptr [eax+24h],-1 ; E: pop ecx ; ret 4
// Callee: OpinionDeedMap.find @ 0x006C77E0 (STLport map<long, COpinionDeed*>, iterator through the hidden result; the
// manifest label "BinaryTree_FindInsertPos" is generic). The manifest label "CScreenEffectPriorityStack::SetAreaTrackPos" is
// propagated: the callers are CTCHeroOpinionDeedLog code (DecriminaliseAllKnownCrimes area, 0x0068416A..0x006841F7: for a
// crime deed that is not yet reported, the linked deed in ExtraData and then the deed itself are passed here), the map is
// OpinionDeedMap at +0xc (PDB) and the touched fields are COpinionDeed::IsCrime (+0x23) and ExtraData (+0x24). The leaf
// name is the PDB's (NF539). STLport map node = {color, parent, left, right, key +0x10, value +0x14}.
// Shape: the node's value is read once for the null test, then re-read for the second store (the byte store through it
// may alias the node); the key is a `long` bound directly to the map's `const long&` (no conversion temporary).
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DECRIMINALISE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_COMPLETE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_CTOR_PASS27
#define FABLE_RETAIL_DEED_FRAME_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionDeed.h"

void CTCHeroOpinionDeedLog::Decriminalise(long handle)
{
    std::map<long, COpinionDeed*>::iterator it = OpinionDeedMap.find(handle);
    if (it != OpinionDeedMap.end()) {
        if (it->second) {
            it->second->IsCrime = false;
            it->second->ExtraData = -1;
        }
    }
}
