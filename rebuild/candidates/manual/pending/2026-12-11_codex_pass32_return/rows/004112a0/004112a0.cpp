// Leaf: ?TransferIn@?$CPersistTraits@VCActionInputControl@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCActionInputControl@@@Z
// Flags: /d2inlT145 /d2inlS15
// Inline-budget: T145 keeps the closing CBasicString comparison out of line. S15 expands the three controller enum readers.
// The debug parser reports the failed punctuation expression before each early return. These checks retain its release behavior.
// Ego_r 0040D4E0 and FableWin 01898F80. The retail key-binding vector passes a 28-byte element.
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
#define FABLE_RETAIL_ACTION_INPUT_TRAITS_PASS32
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_ACTION_INPUT_STRING_COMPARISON_PASS32
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CActionInputControl.h"
#include "engine/CStringParser.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

#define FABLE_READ_REQUIRED(expr) \
    do { \
        if (!(expr)) { \
            return; \
        } \
    } while (0)

template<> void CPersistTraits<CActionInputControl>::TransferIn(CPersistContext& persist_context, CStringParser& parser, CActionInputControl& val)
{
    if (parser.SkipPastNextItemIfIs("CActionInputControl")) {
        CPersistTraits<EGameAction> game_action_traits;
        CPersistTraits<EControllerType> controller_type_traits;
        FABLE_READ_REQUIRED(parser.ReadAsSymbol() == "(");
        game_action_traits.TransferIn(persist_context, parser, val.GameAction);
        FABLE_READ_REQUIRED(parser.ReadAsSymbol() == ",");
        controller_type_traits.TransferIn(persist_context, parser, val.ControllerType);
        FABLE_READ_REQUIRED(parser.ReadAsSymbol() == ",");
        switch (val.ControllerType) {
        case CONTROLLER_KEYBOARD: {
            CPersistTraits<EInputKey> key_traits;
            key_traits.TransferIn(persist_context, parser, val.KeyboardKey);
            break;
        }
        case CONTROLLER_XBOX_PAD: {
            CPersistTraits<EXboxControllerButton> xbox_button_traits;
            xbox_button_traits.TransferIn(persist_context, parser, val.XboxButton);
            break;
        }
        case CONTROLLER_MOUSE: {
            CPersistTraits<EMouseButtonControl> mouse_button_traits;
            mouse_button_traits.TransferIn(persist_context, parser, val.MouseButton);
            break;
        }
        default:
            persist_context.PersistError(parser, "Unknown controller type specified in CActionInputControl");
            return;
        }
        if (parser.SkipPastNextItemIfIs(",")) {
            FABLE_RETAIL_ASSERT(val.IsDirectional());
            CPersistTraits<C2DVector> vec_traits;
            vec_traits.TransferIn(persist_context, parser, val.ControlDirection);
        }
        FABLE_READ_REQUIRED(parser.ReadAsSymbol() == ")");
    } else {
        persist_context.PersistError(parser, "Unknown command for CActionInputControl");
    }
}

#undef FABLE_READ_REQUIRED
