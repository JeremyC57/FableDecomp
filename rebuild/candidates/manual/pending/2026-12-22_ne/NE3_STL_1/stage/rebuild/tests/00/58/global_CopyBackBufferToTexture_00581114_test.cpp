// Behaviour of std::map<CCharString, CTCHeroStats::MirroredCriminalStatus>::map() 0x00581114: an empty tree (header node linked to itself, no root,
// size 0), and the constructor returns its object.
#include <stdio.h>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30   // map() is only declared: the row's object defines it
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"
struct Node { unsigned char Color; unsigned char pad[3]; Node* Parent; Node* Left; Node* Right; };   // the tree's header node
struct PlacementTag { };
inline void* __cdecl operator new(unsigned int, void* p, PlacementTag) { return p; }

int main()
{
    typedef std::map<CCharString, CTCHeroStats::MirroredCriminalStatus> CStatusMap;
    unsigned long storage[4] = { 0xcccccccc, 0xcccccccc, 0xcccccccc, 0x1234 };
    CStatusMap* r = new (storage, PlacementTag()) CStatusMap;
    Node* header = (Node*)storage[0];
    if ((void*)r != (void*)storage) { printf("FAIL result\n"); return 1; }
    if (header == 0 || header == (Node*)0xcccccccc) { printf("FAIL header\n"); return 1; }
    if (header->Parent != 0 || header->Left != header || header->Right != header || storage[1] != 0) { printf("FAIL not an empty tree\n"); return 1; }
    if (storage[3] != 0x1234) { printf("FAIL wrote past the object\n"); return 1; }
    printf("PASS_CopyBackBufferToTexture\n");
    return 0;
}
