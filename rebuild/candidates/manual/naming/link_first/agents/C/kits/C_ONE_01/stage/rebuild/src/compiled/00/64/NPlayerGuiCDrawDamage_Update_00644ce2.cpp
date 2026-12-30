// Leaf: ?Update@CDrawDamage@NPlayerGui@@QAEXXZ
#pragma optimize("s", on)
// NPlayerGui::CDrawDamage::Update() -- age every queued damage value by one tick and drop the ones whose countdown went negative
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00644CE2, length 44 bytes.
// Callees: list<SDamageValue>::erase(iterator) @ 0x00655125 (the iterator by value, built in its argument slot `push ecx ; mov ecx,esp ; mov [ecx],eax`;
// the result iterator through a hidden pointer in the 4-byte local opened by the leading `push ecx`). PDB CDrawDamage: DamageValues (list, one sentinel
// pointer) at +0x2c, retail +0x28 (the CDrawBase vector is 4 bytes smaller in the shipped build). Shape: size TU; the two ways of advancing the node
// (`erase` result vs `next`) are tail-merged into one `mov eax,[eax]` because the erase result's first word is the node pointer; the sentinel is
// re-read from the member each iteration.
extern "C" void* __cdecl malloc(unsigned int size);

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#include "stlport/fable_containers.h"

namespace NPlayerGui {
class CDrawDamage {
public:
    class SDamageValue { public:
        long          Frames;                                // counted down by Update
        float         Value;
        unsigned char Flag;
    };
    unsigned char           _pad[0x28];
    std::list<SDamageValue> DamageValues;                    // +0x28
    void Update();
};
void CDrawDamage::Update()
{
    std::list<SDamageValue>::iterator it = DamageValues.begin();
    while (it._M_node != DamageValues.end()._M_node) {
        if (--it->Frames < 0)
            it = DamageValues.erase(it);
        else
            it._M_node = it._M_node->_M_next;
    }
}
}
