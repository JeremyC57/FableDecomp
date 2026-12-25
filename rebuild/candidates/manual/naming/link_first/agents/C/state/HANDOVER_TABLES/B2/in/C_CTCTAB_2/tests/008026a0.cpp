// Behaviour test for 0x008026A0 CTCTargetingPlayer::OnInitialActivate(). It links the row's own object; the base's function 0x007F59C0 is a stand-in.
// Expected from Fable.exe: the base's function first, on this object, before anything is written; then +0x48 is 1.2 times the largest distance of the definition's map (+0x74 of
// the definition at +0x30), read in the order of the tree, and 0 for an empty map; the 20 floats from +0x84 on and the timer at +0x38 are 0; nothing else is written.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#include "engine/C3DVector.h"
class C2DVector { public:
    float X, Y;
    C2DVector(float x, float y) : X(x), Y(y) {}
};
struct SRangeNode {                                // STLport _Rb_tree_node<pair<const long, float> >
    long        _M_color;
    SRangeNode* _M_parent;                         // +0x04
    SRangeNode* _M_left;                           // +0x08
    SRangeNode* _M_right;                          // +0x0c
    long        first;                             // +0x10
    float       second;                            // +0x14
};
struct CRangeIterator {
    SRangeNode* _M_node;
    CRangeIterator(SRangeNode* node) : _M_node(node) {}
    bool operator!=(const CRangeIterator& other) const { return _M_node != other._M_node; }
    SRangeNode* operator->() const { return _M_node; }
    static SRangeNode* _M_increment(SRangeNode* node)
    {
        if (node->_M_right != 0) {
            node = node->_M_right;
            while (node->_M_left != 0)
                node = node->_M_left;
        } else {
            SRangeNode* y = node->_M_parent;
            while (node == y->_M_right) {
                node = y;
                y = y->_M_parent;
            }
            if (node->_M_right != y)
                node = y;
        }
        return node;
    }
    CRangeIterator& operator++()
    {
        _M_node = _M_increment(_M_node);
        return *this;
    }
};
struct CRangeMap {                                 // STLport map<long, float>: the header node pointer
    SRangeNode* _M_header;
    CRangeIterator begin() const { return CRangeIterator(_M_header->_M_left); }
    CRangeIterator end() const { return CRangeIterator(_M_header); }
};
struct CTargetingPlayerDef {
    unsigned char _pad00[0x74];
    CRangeMap TargetingRanges;                     // +0x74
};
class CTCTargetingBase { public:
    virtual ~CTCTargetingBase();                     // +0x00 vptr (retail slot 0)
    unsigned char _pad04[0x2c];
    CTargetingPlayerDef* PSubDef;                  // +0x30
    unsigned char _pad34[0x4];
    virtual void OnInitialActivate();              // 0x007F59C0
};
class CTCTargetingPlayer : public CTCTargetingBase { public:
    long          ZLockTargetSelectionTimer;       // +0x38
    unsigned char _pad3c[0x48 - 0x3c];
    float         MaxTargetingDistance;            // +0x48
    unsigned char _pad4c[0x84 - 0x4c];
    C3DVector     TargetedPos;                     // +0x84
    C3DVector     OldTargetedPos;                  // +0x90
    C3DVector     TargetedPosOffset3D;             // +0x9c
    C3DVector     OldTargetedPosOffset3D;          // +0xa8
    C2DVector     TargetedPosOffset;               // +0xb4
    C2DVector     DeltaTargetedPosOffset;          // +0xbc
    C2DVector     DesiredTargetedPosOffset;        // +0xc4
    C2DVector     TargetedPosOffsetSecondOrder;    // +0xcc
    virtual void OnInitialActivate();
};
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_component[0xd4 + 0x10], g_def[0x80]; static int g_calls;
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
CTCTargetingBase::~CTCTargetingBase() { }
void CTCTargetingBase::OnInitialActivate()
{
    ++g_calls; CHECK((void*)this == (void*)g_component && At<unsigned long>(g_component, 0x48) == 0xABABABAB); At<void*>(g_component, 0x30) = g_def;
}
static float Run(SRangeNode* header)
{
    memset(g_component, 0xAB, sizeof g_component); At<SRangeNode*>(g_def, 0x74) = header; int calls = g_calls;
    ((CTCTargetingPlayer*)g_component)->CTCTargetingPlayer::OnInitialActivate();
    CHECK(g_calls == calls + 1);
    for (int i = 0; i < (int)sizeof g_component; ++i) {
        bool zero = (i >= 0x38 && i < 0x3c) || (i >= 0x84 && i < 0xd4), other = (i >= 0x30 && i < 0x34) || (i >= 0x48 && i < 0x4c);
        if (!other && g_component[i] != (zero ? 0 : 0xAB)) { ++g_fails; printf("byte +0x%x\n", i); }
    }
    return At<float>(g_component, 0x48);
}
int main()
{
    // header <- root 20 with the left child 10, which has the right child 15, and the right child 30
    SRangeNode header, root, left, inner, right; memset(&header, 0, sizeof header); root = left = inner = right = header;
    header._M_parent = &root; header._M_left = &left; header._M_right = &right; root._M_parent = &header; root._M_left = &left; root._M_right = &right;
    left._M_parent = &root; left._M_right = &inner; inner._M_parent = &left; right._M_parent = &root;
    SRangeNode* nodes[4] = { &left, &inner, &root, &right };
    for (int most = 0; most < 4; ++most) {                              // the largest distance on every place of the tree
        for (int i = 0; i < 4; ++i) nodes[i]->second = 10.0f + i;
        nodes[most]->second = 50.0f;
        float distance = Run(&header); CHECK(distance > 59.99f && distance < 60.01f);
    }
    header._M_parent = 0; header._M_left = header._M_right = &header;
    CHECK(Run(&header) == 0.0f);
    if (g_fails) return 1;
    printf("008026a0_TEST PASS\n");
    return 0;
}
