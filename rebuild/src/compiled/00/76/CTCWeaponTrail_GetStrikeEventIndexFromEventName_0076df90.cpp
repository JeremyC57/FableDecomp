// CTCWeaponTrail::GetStrikeEventIndexFromEventName(const CCharString& name) -- map an animation strike-event name to a weapon-trail helper index: two fixed names give 0/1, names under the event prefix (and not the excluded prefix) are lower-cased, turned into "weapon_pos_<suffix>" and looked up in the trail's helper-name table
// Naming (agentNF31, 2026-11-12): CCharString::ToLower (0x0099ED10) respelled GetAsLowerCase: Ego_r.pdb 0x00AFA690 + FableWin.pdb
//   0x02F61580 ?GetAsLowerCase@CCharString@@QBE?AV1@XZ (fable_string.h declares it at 0x0099ED10).
// Leaf: ?GetStrikeEventIndexFromEventName@CTCWeaponTrail@@QAEJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076DF90, length 448 bytes, `ret 4`.
// Callees: Compare 0x00411570 (__fastcall; its landed body is repeated above under auto_inline(off) so VC7.1 knows it writes no
//   memory and keeps the name's string block in esi across the two inlined == tests), strncmp 0x00BFEAF8, CCharString::GetSubString
//   0x0099EC70, CCharString::ToLower 0x0099ED10, operator+(const char*, const CCharString&) 0x0099F690 (__fastcall, hidden result
//   built in the dead `name` argument slot), ~CCharString 0x0099EAE0. Data: four static CCharStrings 0x013BAC78/80/64/6C, "weapon_pos_" 0x0126A5A4.
// Shape: the prefix match wraps the lookup (`if (strncmp(...) == 0) { ... }` then one shared `return 0`): early returns for the
//   excluded prefix and the two fixed names share the in-line `return 0` block, the failed prefix match shares the final epilogue.
//   The inline c_str()/length() getters are written null-first (`PStringData == 0 ? "" : ...`) for retail's block order.
// Layout: CCharString handle on the packed CCharStringData (PData +0, StringLength +4); the trail's table count +0x0c and
//   8-byte entries (name first) at +0x54 -- local model (no engine header for CTCWeaponTrail).
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAC78 STRIKE_EVENT_BEGIN_LEGACY (global, const; initializer 0x0121E840), was g_StrikeEventName0.
//   0x013BAC80 SECONDARY_STRIKE_EVENT_BEGIN_LEGACY (global, const; initializer 0x0121E880), was g_StrikeEventName1.
//   0x013BAC64 STRIKE_EVENT_WEAPON_START_IDENTIFIER (global, const; initializer 0x0121E7A0), was g_StrikeEventExcludedPrefix.
//   0x013BAC6C STRIKE_EVENT_START_IDENTIFIER (global, const; initializer 0x0121E7E0), was g_StrikeEventPrefix.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CCHARSTRING_SAVE_SECTION_COMPARE
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#include "fable_string.h"
extern const CCharString STRIKE_EVENT_BEGIN_LEGACY;                     // 0x013BAC78
extern const CCharString SECONDARY_STRIKE_EVENT_BEGIN_LEGACY;                     // 0x013BAC80
extern const CCharString STRIKE_EVENT_WEAPON_START_IDENTIFIER;            // 0x013BAC64
extern const CCharString STRIKE_EVENT_START_IDENTIFIER;                    // 0x013BAC6C
struct CStrikeEvent { CCharString Name; long Data; };
class CTCWeaponTrail { public:
    unsigned char _pad00[0x0c];
    long NoStrikeEvents;                                    // +0x0c
    unsigned char _pad10[0x54 - 0x10];
    CStrikeEvent* StrikeEvents;                             // +0x54
    long GetStrikeEventIndexFromEventName(const CCharString& name);
};

long CTCWeaponTrail::GetStrikeEventIndexFromEventName(const CCharString& name)
{
    if (name == STRIKE_EVENT_BEGIN_LEGACY)
        return 0;
    if (name == SECONDARY_STRIKE_EVENT_BEGIN_LEGACY)
        return 1;
    if (strncmp(name.GetAsCharArray(), STRIKE_EVENT_WEAPON_START_IDENTIFIER.GetAsCharArray(), STRIKE_EVENT_WEAPON_START_IDENTIFIER.GetLength()) == 0)
        return 0;
    if (strncmp(name.GetAsCharArray(), STRIKE_EVENT_START_IDENTIFIER.GetAsCharArray(), STRIKE_EVENT_START_IDENTIFIER.GetLength()) == 0) {
        CCharString suffix = name.GetSubString(STRIKE_EVENT_START_IDENTIFIER.GetLength(), name.GetLength()).GetAsLowerCase();
        CCharString eventName = "weapon_pos_" + suffix;
        for (long i = 0; i < NoStrikeEvents; ++i) {
            if (StrikeEvents[i].Name == eventName)
                return i;
        }
    }
    return 0;
}