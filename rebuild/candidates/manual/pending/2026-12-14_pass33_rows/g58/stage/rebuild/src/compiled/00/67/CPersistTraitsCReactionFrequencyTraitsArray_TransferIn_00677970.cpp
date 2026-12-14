// CPersistTraits<CReactionFrequencyTraitsArray>::TransferIn(CPersistContext& context, CStringParser& parser, CReactionFrequencyTraitsArray& value) -- text load of the per-reaction frequency table: for each reaction entry read the LinearTime / PeriodicFrequency / ControlledCount format and create the low and high traits objects
// Leaf: ?TransferIn@?$CPersistTraits@VCReactionFrequencyTraitsArray@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCReactionFrequencyTraitsArray@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00677970, 2272 bytes. Name: Ego_d + Ego_r + FableWin. Codex pass 33 row (text read as data).
// Callees bind the PDB spellings the rename kits give them: the traits constructors 0x006FEE20 / 0x006FF9A0 (pass 33 kit g55) and
//   CPersistTraits<unsigned long>::TransferIn 0x005D8167 for the ControlledCount count (kit g57: the address's identity, by placement).
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#ifndef FABLE_TEST_MODEL_00677970
// CPersistTraits<CReactionFrequencyTraitsArray>::TransferIn reads the three reaction-frequency formats.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00677970, 2272 bytes, `ret 0Ch` (traits `this` unused), frame 0x18.

#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY

#define FABLE_RETAIL_OPINION_FILTER_PASS27
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY
#include <string.h>
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

#include "engine/CReactionFrequencyTraitsArray.h"
#include "engine/CReactionFrequencyTraits_LinearTime.h"
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"
#include "engine/CReactionFrequencyTraits_ControlledCount.h"
#include "engine/CMainGameComponent.h"

#include "engine/EOpinionReactionType.h"
#pragma optimize("s",on)
// The size-optimised persisted count reader shares the native 005d8167 body.
template<> inline void CPersistTraits<unsigned long>::TransferIn(CPersistContext& context,
                                                                 CStringParser& parser,
                                                                 unsigned long& value)
{
    long result;
    CPersistTraitsSLONG::TransferIn(context, parser, result);
    value = static_cast<unsigned long>(result);
}
#pragma optimize("",on)
template<> inline void CPersistTraits<bool>::TransferIn(CPersistContext& context, CStringParser& parser, bool& value)
{
    CCharString token = parser.ReadAsString();
    if (token.EqualsCaseInsensitive("TRUE") || token.EqualsCaseInsensitive("BTRUE"))
        value = true;
    else if (token.EqualsCaseInsensitive("FALSE") || token.EqualsCaseInsensitive("BFALSE"))
        value = false;
    else
        context.PersistError(parser, "Unknown boolean value entry " + token);
}

#endif
void CPersistTraits<CReactionFrequencyTraitsArray>::TransferIn(CPersistContext& persist_context, CStringParser& parser, CReactionFrequencyTraitsArray& val)
{
    if (parser.SkipPastNextItemIfIs(".Set")) {
        if (!(parser.ReadAsSymbol() == "("))
            return;
        EOpinionReactionType reaction;
        CPersistTraits<EOpinionReactionType> reaction_traits;
        reaction_traits.TransferIn(persist_context, parser, reaction);
        if (!(parser.ReadAsSymbol() == ","))
            return;
        parser.SkipWhitespace();
        CCharString matchtype = parser.ReadAsStringUntilString("(");
        if (!(parser.ReadAsSymbol() == "("))
            return;
        if (matchtype == "Linear") {
            parser.SkipWhitespace();
            CPersistTraits<float> float_traits;
            float min_wait;
            float_traits.TransferIn(persist_context, parser, min_wait);
            if (!(parser.ReadAsSymbol() == ","))
                return;
            parser.SkipWhitespace();
            float max_wait;
            float_traits.TransferIn(persist_context, parser, max_wait);
            unsigned long constant_fps = CMainGameComponent::GetConstantFPS();
            val.LowHigh[0][reaction] = new CReactionFrequencyTraits_LinearTime(min_wait * constant_fps, max_wait * constant_fps);
            val.LowHigh[1][reaction] = new CReactionFrequencyTraits_LinearTime(min_wait * constant_fps * 0.2f, max_wait * constant_fps * 0.2f);
            if (!(parser.ReadAsSymbol() == ")"))
                return;
        } else if (matchtype == "PeriodicFrequency") {
            parser.SkipWhitespace();
            CPersistTraits<float> float_traits;
            float ramp_up_time;
            float_traits.TransferIn(persist_context, parser, ramp_up_time);
            if (!(parser.ReadAsSymbol() == ","))
                return;
            parser.SkipWhitespace();
            float stay_high_time;
            float_traits.TransferIn(persist_context, parser, stay_high_time);
            if (!(parser.ReadAsSymbol() == ","))
                return;
            parser.SkipWhitespace();
            float low_freq_per_min;
            float_traits.TransferIn(persist_context, parser, low_freq_per_min);
            if (!(parser.ReadAsSymbol() == ","))
                return;
            parser.SkipWhitespace();
            float high_freq_per_min;
            float_traits.TransferIn(persist_context, parser, high_freq_per_min);
            val.LowHigh[0][reaction] = new CReactionFrequencyTraits_PeriodicFrequency(ramp_up_time, stay_high_time, low_freq_per_min, high_freq_per_min);
            val.LowHigh[1][reaction] = new CReactionFrequencyTraits_PeriodicFrequency(ramp_up_time * 0.2f, stay_high_time * 0.2f, low_freq_per_min * 5.0f, high_freq_per_min * 2.0f);
            if (!(parser.ReadAsSymbol() == ")"))
                return;
        } else if (matchtype == "ControlledCount") {
            parser.SkipWhitespace();
            CPersistTraits<unsigned long> ulong_traits;
            unsigned long max_count;
            ulong_traits.TransferIn(persist_context, parser, max_count);
            if (!(parser.ReadAsSymbol() == ","))
                return;
            parser.SkipWhitespace();
            CPersistTraits<float> float_traits;
            float min_gap_secs;
            float_traits.TransferIn(persist_context, parser, min_gap_secs);
            if (!(parser.ReadAsSymbol() == ","))
                return;
            parser.SkipWhitespace();
            float recharge_time_secs;
            float_traits.TransferIn(persist_context, parser, recharge_time_secs);
            CCharString next_str = parser.ReadAsSymbol();
            if (next_str == ")") {
                val.LowHigh[0][reaction] = new CReactionFrequencyTraits_ControlledCount(max_count, min_gap_secs, recharge_time_secs, true);
                val.LowHigh[1][reaction] = new CReactionFrequencyTraits_ControlledCount(max_count * 5, min_gap_secs * 0.2f, recharge_time_secs * 0.2f, true);
            } else if (next_str == ",") {
                parser.SkipWhitespace();
                CPersistTraits<bool> bool_traits;
                bool allow_individual_repeats;
                bool_traits.TransferIn(persist_context, parser, allow_individual_repeats);
                val.LowHigh[0][reaction] = new CReactionFrequencyTraits_ControlledCount(max_count, min_gap_secs, recharge_time_secs, allow_individual_repeats);
                val.LowHigh[1][reaction] = new CReactionFrequencyTraits_ControlledCount(max_count * 5, min_gap_secs * 0.2f, recharge_time_secs * 0.2f, allow_individual_repeats);
                if (!(parser.ReadAsSymbol() == ")"))
                    return;
            }
        }
        parser.SkipWhitespace();
        if (!(parser.ReadAsSymbol() == ")"))
            return;
    } else {
        persist_context.PersistError(parser, "Unknown command for TOpinionTransientOffsetList");
    }
}
#ifndef FABLE_TEST_MODEL_00677970


#endif
