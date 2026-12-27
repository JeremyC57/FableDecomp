// Contract default (HP8 header health, 2026-11-29): this header needs FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE + FABLE_RETAIL_CTCBASE + FABLE_RETAIL_DEF_CLASS_BASE; its
// 11 landed includers supply them first (no includer's preprocessed text changes), so the header compiles alone
// (gen_port probe rows 0x00669390).
#ifndef FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#endif
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#ifndef FABLE_ENGINE_CTCEMOTEICON_H
#define FABLE_ENGINE_CTCEMOTEICON_H
#include "engine/CTCBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "fable_string.h"
namespace NTCMessages {class CMessageClearPrimitives;}
// Layout: original Ego2d5a2/FW complete48-byte owner; native fields12..40.
class CTCEmoteIcon:public CTCBase {
public:
#if defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) || defined(FABLE_RETAIL_EXPRESSION_INIT_PASS29) || defined(FABLE_RETAIL_CTCEMOTEICON_LIFETIME)
 enum EEmotePriority { EMOTE_PRIORITY_DEBUG_HIGH=0,EMOTE_PRIORITY_FOLLOWING=1,EMOTE_PRIORITY_TROPHY_MINIGAME=2,EMOTE_PRIORITY_WIFE=3,EMOTE_PRIORITY_ATTRACTION=4,EMOTE_PRIORITY_EXPRESSION=5,EMOTE_PRIORITY_BRIBE=6,EMOTE_PRIORITY_DEBUG_LOW=7,EMOTE_PRIORITY_NONE=8 };
#ifdef FABLE_RETAIL_CTCEMOTEICON_LIFETIME
 enum EEmoteType { EMOTE_TYPE_TEXT=0,EMOTE_TYPE_ICON=1,EMOTE_TYPE_NULL=2 };   // Ego_r.pdb and FableWin.pdb
#else
 enum EEmoteType;
#endif
#elif defined(_MSC_VER)
 enum EEmotePriority;
 enum EEmoteType;
#else
 enum EEmotePriority{};
 enum EEmoteType{};
#endif
public: void SetEmoteText(CTCEmoteIcon::EEmotePriority p0,const CWideString & p1,float p2,float p3);
public: void SetEmoteIcon(CTCEmoteIcon::EEmotePriority p0,long p1,float p2,float p3,unsigned char p4);
public: virtual void OnCreate();
public: virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0);
public: virtual bool HasFrameUpdate() const;
public: virtual void FrameUpdate();
public: virtual void HandleMessage(const NTCMessages::CMessageBase & p0);
public: void CatchMessage(const NTCMessages::CMessageClearPrimitives & p0);
public: bool IsActive() const;
public: bool IsText() const;
public: bool IsIcon() const;
public: const CWideString & GetText() const;
public: long GetIcon() const;
#ifdef FABLE_RETAIL_CTCTALK_VOICED_GROUP_PASS24
public: void SetReplaceable(bool replaceable) { Replaceable=replaceable; }
#else
public: void SetReplaceable(bool p0);
#endif
public: bool IsReplaceable() const;
public: void SetActiveTimer(float p0);
public: void SetAsEnabled(bool p0);
public: void SetAsDrawable(bool p0);
public: void ClearPrimitives();
private: long ActiveTimer;
private: CWideString EmoteText;
private: long EmoteIcon;
private: float EmoteScale;
private: CTCEmoteIcon::EEmoteType EmoteType;
private: CTCEmoteIcon::EEmotePriority EmotePriority;
private: unsigned char EmoteAlpha;
private: bool Replaceable;
private: bool Enabled;
private: CEnginePrimitiveHandle PrimitiveHandle;
private: void DrawEmoteTypeText(const CEnginePrimitivePrepareInfo & p0) const;
private: void DrawEmoteTypeIcon(const CEnginePrimitivePrepareInfo & p0);
#if defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) || defined(FABLE_RETAIL_CTCEMOTEICON_STATTYPE)
// FABLE_RETAIL_CTCEMOTEICON_STATTYPE (chunk Q25, row 0x00847520): the inline body alone, for a GetTC<CTCEmoteIcon> TU that does not
// want the ONHIT enumerators (retail tests bit 0x45 in place, 0x00847779).
public: static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_EMOTEICON;}
#else
public: static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType();
#endif
public: virtual ETCInterfaceType GetInterfaceType() const;
public: static CTCBase * FABLE_FASTCALL Alloc(CThing & p0);
#ifdef FABLE_RETAIL_CTCEMOTEICON_LIFETIME
public: static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCEmoteIcon", -1); }
#else
public: static CCharString FABLE_FASTCALL StatGetClassTypeName();
#endif
public: virtual CCharString GetClassTypeName() const;
#ifndef FABLE_RETAIL_CTCEMOTEICON_LIFETIME
public: CTCEmoteIcon(const CTCEmoteIcon & p0);
#endif
private: CTCEmoteIcon(CThing & p0);
#ifndef FABLE_RETAIL_CTCEMOTEICON_LIFETIME   // opt-in (rows 0x0071AFE0 0x0071B120 0x0071B100 0x0071B0D0 0x0071B0E0 0x004D3C61): copy constructor, destructor 0x0071B120 and assignment are the compiler's own (both PDBs)
public: virtual ~CTCEmoteIcon();
public: CTCEmoteIcon & operator=(const CTCEmoteIcon & p0);
#endif
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CTCEmoteIcon)==48);
#endif
