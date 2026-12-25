// NUISystem::CMorphingSprite::~CMorphingSprite() -- morphing sprite dtor: delete every engine primitive handle in Handles and empty the list, then the
//   member dtors (GraphicIndices map, Handles list) and ~CSprite.
// Leaf: ??1CMorphingSprite@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005541E0, 260 bytes, tail jump to the base destructor.
// Identity: the vtable stores 0x0124A49C / 0x0124A474 / 0x0124A46C carry RTTI `.?AVCMorphingSprite@NUISystem@@`; rtti_bases: CMorphingSprite : CSprite :
//   CChangingStateComponent; Ego_r.pdb has `??1CMorphingSprite@NUISystem@@UAE@XZ`. Label right.
// Callees: free 0x00BFEA14 (list nodes, tree header), std::_Rb_tree<unsigned long, pair<const unsigned long, unsigned long>, ...> ::_M_erase 0x0042FE07
//   (private; the out-of-line clear 0x00430046 of the same map type calls it too), NUISystem::CSprite::~CSprite 0x0041AB40 (tail jump; landed with this
//   spelling); each handle's virtual scalar deleting destructor (slot 0, flag 1).
// Layout: engine/CMorphingSprite.h (retail STLport sizes): RenderCount +0x184, Handles (list<CEnginePrimitiveHandle*>) +0x188, GraphicIndices
//   (map<unsigned long, unsigned long>) +0x18C, SpriteGraphicIndex +0x198.
// Shape: user body `for (it = Handles.begin(); it != Handles.end(); ++it) delete *it; Handles.clear();` (end() re-read each pass; the STLport clear
//   inlined); then the implicit member dtors: the map's ~_Rb_tree (clear: `_M_erase(root)` out of line and the header reset when node_count != 0) and
//   ~_Rb_tree_base (free the header), the list's ~_List_base (clear again, free the header node), then the out-of-line ~CSprite.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/NUISystem_CMorphingSprite.h"
namespace NUISystem {
CMorphingSprite::~CMorphingSprite()
{
    for (std::list<CEnginePrimitiveHandle*>::iterator it = Handles.begin(); it != Handles.end(); ++it)
        delete *it;
    Handles.clear();
}
}
