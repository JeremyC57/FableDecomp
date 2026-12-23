// Behaviour test for the atexit destructor (0x0122A460) of CAIStateGroup_OpinionReactionRoot::Behaviours: at exit it destroys the Name of
// the 79 entries, the last one first, each exactly once.
// The row's own source is included, so the compiler generates the initializer and the atexit destructor of the table here too. CExitCheck is
// constructed before the table, so its destructor runs after the table's atexit destructor and sees what that did.
#include <stdio.h>
enum { kStrings = 79 };
static int g_built = 0, g_destroyed = 0;
static const void* g_builtAt[kStrings];             // the table's strings in the order of their construction
static const void* g_destroyedAt[kStrings];
static void Built(const void* string) { if (g_built < kStrings) g_builtAt[g_built] = string; ++g_built; }
static void Destroyed(const void* string) { if (g_destroyed < kStrings) g_destroyedAt[g_destroyed] = string; ++g_destroyed; }
static bool g_mainPassed = false;
struct CExitCheck { ~CExitCheck(); };
static CExitCheck g_exitCheck;
#include "../src/compiled/01/22/CAIStateGroupOpinionReactionRoot_dynamicinitializerforBehavioursobjectsymbolE1ofi_01221d20.cpp"

CCharString::CCharString(const char*, long) : PStringData(0) {}                        // the converted literal, a temporary
CCharString::CCharString(const CCharString&) : PStringData(0) { Built(this); }         // the entry's Name
CCharString::~CCharString() { Destroyed(this); }
// The table stores the addresses of these handlers; the test calls none of them.
#define HANDLER(name) bool CAIStateGroup_OpinionReactionRoot::name() { return false; }
HANDLER(AngryPointUpdate)
HANDLER(BackAwayIsRunnable)
HANDLER(BackAwayUpdate)
HANDLER(BellyLaughUpdate)
HANDLER(BooIsRunnable)
HANDLER(BooUpdate)
HANDLER(BowingLargeUpdate)
HANDLER(BowingSmallUpdate)
HANDLER(CallingChildrenIsRunnable)
HANDLER(CallingChildrenUpdate)
HANDLER(CheerLargeIsRunnable)
HANDLER(CheerLargeUpdate)
HANDLER(CheerSmallUpdate)
HANDLER(ClapLargeUpdate)
HANDLER(ClapSmallUpdate)
HANDLER(CommentAboutHeroIsRunnable)
HANDLER(CommentAboutHeroUpdate)
HANDLER(CommentAtHeroIsRunnable)
HANDLER(CommentAtHeroUpdate)
HANDLER(CommentToSelfIsRunnable)
HANDLER(CommentToSelfUpdate)
HANDLER(CowerUpdate)
HANDLER(DismissUpdate)
HANDLER(FleeIsRunnable)
HANDLER(FleeUpdate)
HANDLER(FollowCloseIsRunnable)
HANDLER(FollowCloseUpdate)
HANDLER(FollowFarIsRunnable)
HANDLER(FollowFarUpdate)
HANDLER(FriendlyGreetUpdate)
HANDLER(GetOutUpdate)
HANDLER(GrovelLargeUpdate)
HANDLER(GrovelSmallUpdate)
HANDLER(HeroImitationPlayIsRunnable)
HANDLER(HeroImitationPlayUpdate)
HANDLER(HeroTitleAtHeroIsRunnable)
HANDLER(HeroTitleAtHeroUpdate)
HANDLER(HeroTitleToSelfIsRunnable)
HANDLER(HeroTitleToSelfUpdate)
HANDLER(HideUpdate)
HANDLER(MarriageCommentIsRunnable)
HANDLER(MarriageCommentUpdate)
HANDLER(OfferGiftFriendlyUpdate)
HANDLER(OfferGiftWorshipUpdate)
HANDLER(PickFightUpdate)
HANDLER(PointIsRunnable)
HANDLER(PointLaughUpdate)
HANDLER(PointUpdate)
HANDLER(RespectfulGreetIsRunnable)
HANDLER(RespectfulGreetUpdate)
HANDLER(ShakeFistUpdate)
HANDLER(ShoutAweIsRunnable)
HANDLER(ShoutAweUpdate)
HANDLER(SniggerUpdate)
HANDLER(ThumbsDownIsRunnable)
HANDLER(ThumbsDownUpdate)
HANDLER(WatchUpdate)
HANDLER(WifeClothingDislikeUpdate)
HANDLER(WifeClothingHateUpdate)
HANDLER(WifeClothingIsRunnable)
HANDLER(WifeClothingLikeUpdate)
HANDLER(WifeClothingLoveUpdate)
HANDLER(WifeClothingNeutralUpdate)
HANDLER(WifeFeelingDislikeUpdate)
HANDLER(WifeFeelingHateUpdate)
HANDLER(WifeFeelingLikeUpdate)
HANDLER(WifeFeelingLoveUpdate)
HANDLER(WifeFeelingNeutralUpdate)
HANDLER(WifeGeneralDislikeUpdate)
HANDLER(WifeGeneralHateUpdate)
HANDLER(WifeGeneralLikeUpdate)
HANDLER(WifeGeneralLoveUpdate)
HANDLER(WifeGeneralNeutralUpdate)
HANDLER(WifeGiftWantedIsRunnable)
HANDLER(WifeGiftWantedUpdate)
HANDLER(WifeJustMarriedIsRunnable)
HANDLER(WifeJustMarriedUpdate)
HANDLER(WifeNotWhileJustMarriedIsRunnable)
HANDLER(WifeToHerselfDislikeUpdate)
HANDLER(WifeToHerselfHateUpdate)
HANDLER(WifeToHerselfLikeUpdate)
HANDLER(WifeToHerselfLoveUpdate)
HANDLER(WifeToHerselfNeutralUpdate)

CExitCheck::~CExitCheck()
{
    bool ok = g_mainPassed && g_built == kStrings && g_destroyed == kStrings;
    for (int index = 0; ok && index < kStrings; ++index)
        ok = g_destroyedAt[index] == g_builtAt[kStrings - 1 - index];
    printf(ok ? "AUTO_TINY_0122a460_TEST PASS\n" : "AUTO_TINY_0122a460_TEST FAIL\n");
}

int main()
{
    if (g_built != kStrings || g_destroyed != kStrings) return 1;       // only the 79 temporaries of the converted literals are gone
    g_destroyed = 0;
    g_mainPassed = true;
    return 0;
}
