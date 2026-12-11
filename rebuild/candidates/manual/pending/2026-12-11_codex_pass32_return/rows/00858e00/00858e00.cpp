// Leaf: ?GetHelperPointNamesFromStrikeEventName@?A0xfcab76fa@@YIXABVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@_N22@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CCHARSTRING_ERASE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
// Inline-budget: the landed 00433530 overflow owner expands uninitialized_copy.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include <string.h>
#include "fable_assert.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"

extern const CCharString STRIKE_EVENT_WEAPON_START_IDENTIFIER;
extern const CCharString STRIKE_EVENT_WEAPON_END_IDENTIFIER;
extern const CCharString STRIKE_EVENT_START_IDENTIFIER;
extern const CCharString STRIKE_EVENT_END_IDENTIFIER;

namespace {
void FABLE_FASTCALL GetHelperPointNamesFromStrikeEventName(const CCharString& event_name,
    std::vector<CCharString>& helper_names, bool weapon, bool legacy, bool primary_legacy)
{
    if (weapon) {
        CCharString helper_point_name(event_name);
        if (helper_point_name.StartsWith(STRIKE_EVENT_WEAPON_START_IDENTIFIER))
            helper_point_name.Erase(0, STRIKE_EVENT_WEAPON_START_IDENTIFIER.GetLength());
        else {
            FABLE_RETAIL_ASSERT(helper_point_name.StartsWith(STRIKE_EVENT_WEAPON_END_IDENTIFIER));
            helper_point_name.Erase(0, STRIKE_EVENT_WEAPON_END_IDENTIFIER.GetLength());
        }
        helper_point_name = "weapon_pos_" + helper_point_name.GetAsLowerCase();
        helper_names.push_back(helper_point_name);
    } else if (legacy) {
        if (primary_legacy) {
            helper_names.push_back("weapon_pos_a");
            helper_names.push_back("weapon_pos_b");
        } else {
            helper_names.push_back("weapon_pos_c");
            helper_names.push_back("weapon_pos_d");
        }
    } else {
        CCharString helper_point_name(event_name);
        if (helper_point_name.StartsWith(STRIKE_EVENT_START_IDENTIFIER))
            helper_point_name.Erase(0, STRIKE_EVENT_START_IDENTIFIER.GetLength());
        else {
            FABLE_RETAIL_ASSERT(helper_point_name.StartsWith(STRIKE_EVENT_END_IDENTIFIER));
            helper_point_name.Erase(0, STRIKE_EVENT_END_IDENTIFIER.GetLength());
        }
        helper_point_name = "weapon_pos_" + helper_point_name.GetAsLowerCase();
        helper_names.push_back(helper_point_name);
    }
}
}
