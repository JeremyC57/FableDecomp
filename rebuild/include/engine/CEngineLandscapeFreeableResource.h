#ifndef FABLE_ENGINE_CENGINELANDSCAPEFREEABLERESOURCE_H
#define FABLE_ENGINE_CENGINELANDSCAPEFREEABLERESOURCE_H
#include "engine/CMovableResource.h"
// Retail RTTI: CEngineLandscapeFreeableResource : CMovableResource.
// Retail has LRUPrev +4 and LRUNext +8 too, as both PDBs do: the tree constructor 0x00BF6E20 clears them BEFORE it stores
// the tree's class table, so they belong to this base. What retail lacks is the debug pair DynamicBuildTemplate / GPUUpdateTask
// of the tree node itself: CLODLoadInfo starts at +0xC. The members stand behind the opt-in below; without it the class is one
// vptr and engine/CLandscapeBackgroundTreeNode.h fills the 8 bytes with that debug pair (same offsets, wrong names).
class CEngineLandscapeFreeableResource : public CMovableResource {
public:
#ifdef FABLE_RETAIL_CENGINELANDSCAPEFREEABLERESOURCE_LRU
    // Opt-in (rows 0x00BF6E20, 0x00BF8CE0): Ego_r.pdb and FableWin.pdb list a written public constructor and the two private links;
    // retail expands the constructor in 0x00BF6E20 (0x00BF6E27, 0x00BF6E2A clear +4 and +8).
    CEngineLandscapeFreeableResource() : LRUPrev(0), LRUNext(0) { }
#endif
    virtual bool FreeableResourceFreeBlock() = 0; // original PDB slot16
#ifdef FABLE_RETAIL_CENGINELANDSCAPEFREEABLERESOURCE_LRU
private:
    CEngineLandscapeFreeableResource* LRUPrev;                          // +0x04
    CEngineLandscapeFreeableResource* LRUNext;                          // +0x08
#endif
};
#ifdef FABLE_RETAIL_CENGINELANDSCAPEFREEABLERESOURCE_LRU
FABLE_STATIC_ASSERT_AT(13, sizeof(CEngineLandscapeFreeableResource) == 0xc);
#else
FABLE_STATIC_ASSERT_AT(13, sizeof(CEngineLandscapeFreeableResource) == 4);
#endif
#endif
