#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_PASS30
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#if defined(FABLE_COMBAT_LINK_FIND_OWNER)
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#else
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#endif
#include "fable_string.h"
#include "engine/CCombatAbilityBlockingData.h"


#include <stdio.h>
#include <stdlib.h>

typedef std::_Rb_tree_node<EWeaponClass> Node;
typedef std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>,
                      std::less<EWeaponClass>, std::allocator<EWeaponClass> > WeaponTree;

// Unbalanced and balanced trees have the same lookup contract. Vary both shape
// and membership, with no insert/erase implementation participating in a case.
static void Build(std::_Rb_tree_node_base* header, Node (&nodes)[4], unsigned int mask, unsigned int order)
{
    header->_M_parent = 0;
    header->_M_left = header->_M_right = header;
    for (unsigned int step = 0; step < 4; ++step) {
        const unsigned int key = (step * ((order & 4) ? 3 : 1) + (order & 3)) % 4;
        if (!(mask & (1u << key))) continue;
        Node& node = nodes[key];
        node._M_value_field = static_cast<EWeaponClass>(key);
        node._M_left = node._M_right = 0;
        node._M_color = false;
        std::_Rb_tree_node_base* parent = header;
        std::_Rb_tree_node_base** link = &header->_M_parent;
        while (*link) {
            parent = *link;
            link = key < static_cast<Node*>(parent)->_M_value_field ? &parent->_M_left : &parent->_M_right;
        }
        node._M_parent = parent;
        *link = &node;
        if (header->_M_left == header || key < static_cast<Node*>(header->_M_left)->_M_value_field)
            header->_M_left = &node;
        if (header->_M_right == header || key > static_cast<Node*>(header->_M_right)->_M_value_field)
            header->_M_right = &node;
    }
}

CCombatAbilityData::CCombatAbilityData(ECombatAbilityInterfaceType type)
    : PercentageChance(100), SecondsDuration(0), SecondsToWaitBeforeRepeat(0), InterfaceType(type) {}
void CCombatAbilityData::TransferBinaryIn(CMemoryDataInputStream&, CCombatAbilityData&) { abort(); }
void CCombatAbilityData::TransferBinaryOut(CDataOutputStream&, const CCombatAbilityData&) const { abort(); }
CCombatAbilityBlockingData::CCombatAbilityBlockingData(ECombatAbilityInterfaceType type, EWeaponClass weapon)
    : CCombatAbilityData(type), BlockAngle(90), BlockCanBeBroken(false), ForceRecoilWhenBlocking(false), WeaponClass(weapon) {}

#if !defined(FABLE_COMBAT_LINK_FIND_OWNER)
// The stock per-row link supplies just this row; expose its STLport collaborator.
template WeaponTree::const_iterator WeaponTree::find<EWeaponClass>(const EWeaponClass&) const;
#endif

int main()
{
    unsigned int cases = 0;
    Node nodes[4];
    CCombatAbilityBlockingData ability(COMBAT_ABILITY_INTERFACE_BLOCK_LIGHT_MELEE_ATTACK, WC_LIGHT);
    std::_Rb_tree_node_base* header = ability.ValidBlockWeaponTypes.end()._M_node;

    for (unsigned int mask = 0; mask < 16; ++mask) {
        for (unsigned int order = 0; order < 8; ++order) {
            Build(header, nodes, mask, order);
            for (unsigned int key = 0; key < 4; ++key) {
                const EWeaponClass query = static_cast<EWeaponClass>(key);
                const bool present = (mask & (1u << key)) != 0;
                if (ability.CanBlockWithWeaponClass(query) != present) return 1;

                ++cases;
            }
        }
    }
    header->_M_parent = 0;
    header->_M_left = header->_M_right = header;
    printf("007394c0_TEST PASS (%u cases)\n", cases);
    return 0;
}
