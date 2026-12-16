// CTCInventoryClothing::GetItemDescription(CWideString& out, long defIndex, bool hidePrice) -- append a clothing item's stat block to `out`: the armour rating "<label> <item> ([+]<change>)", the suit-parts count when the item is part of a suit, the price unless hidden, then attractiveness, scariness and alignment as "<label> [+]<item value> ([+]<change>)" against what the hero wears now, and finally the item's description text
// Leaf: ?GetItemDescription@CTCInventoryClothing@@UBEXAAVCWideString@@J_N@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B5CF8, 1542 bytes, `ret 0Ch`. Frame-pointer size TU: optimize("s", on).
// Callees: ArgPasser::ArgPasser 0x005B336A, CTCInventoryClothing::CalculateArmorValues(ArgPasser&, long) 0x005B4EBA,
//   CDataBank::GetTextBySymbol 0x009C95E0 (text bank at CMainGameComponent::Get() 0x013B86A0 +0x14), GFIntToWideString 0x00405F00,
//   CTCInventoryItem::GetDetails 0x005D9630 (both `__fastcall`, CWideString by hidden pointer), CWideString(const wchar*) 0x0099B6B0 /
//   += 0x0099B8D0 / operator+ 0x0099BE70 (`__fastcall`) / ~ 0x0099B510, CCharString 0x0099EBF0 / ~ 0x0099EAE0, __ftol2 0x00BFEA70 (the float-to-long casts).
// Shape: the GetItemDescriptionNoArmourRating 0x005B62FE body (this chunk) with the armour and price lines; each piece is `out += <temporary>` (the temporary built into the dead `out` / defIndex argument slots, `out`
//   itself kept in esi); the change is ONE local re-assigned per stat, computed before each label (its first value
//   lives in ebx until VC re-uses ebx for the L")\n" literal, the later ones in the dead `out` slot); `x > 0.0f` is `test ah,41h ; jne`.
// Layout: ArgPasser (Ego_r.pdb, 0x30 bytes): is_suit, num/max_suit_parts, item/cur armour, attractiveness, scariness,
//   goodstrength pairs, total_price. engine/CTCInventoryClothing.h is the PDB layout and no member is read here, so `this`
//   is a method-only local model.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
// WN1B (wfn1, 2026-12-01; one-binder closure): the description callee 0x005D9630 is the static `__fastcall`
//   CTCInventoryItem::GetDetails(long) (Ego_r.pdb / FableWin.pdb ?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z, the target's
//   self), declared by engine/CTCInventoryItem.h's FABLE_RETAIL_CTCINVENTORYITEM_DETAILS opt-in (as the landed 0x005C3444 binds it).
//   Was the free stand-in ?GetItemDefDescription@@YI?AVCWideString@@J@Z. Leaf line now the full self (was the bare
//   GetItemDescription@CTCInventoryClothing).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_DETAILS
class CWideString;
#include "engine/CTCInventoryItem.h"
#pragma optimize("s", on)
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
class CWideString { public:
    void* PStringData;
    CWideString(const unsigned short* text);            // 0x0099B6B0
    ~CWideString();                                     // 0x0099B510
    const CWideString& operator+=(const CWideString& other);   // 0x0099B8D0
};
CWideString __fastcall GFIntToWideString(long value);     // 0x00405F00
CWideString __fastcall operator+(const CWideString& left, const CWideString& right); // 0x0099BE70
namespace NGameText {
class CDataBank { public:
    const CWideString GetTextBySymbol(const CCharString& symbol) const;   // 0x009C95E0
};
}
using NGameText::CDataBank;
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad00[0x14];
    CDataBank*    TextBank;                             // +0x14
};
// NF113 (PRIORITY q4956): the row-local model respelled in place: ArgPasser is nested in CTCInventoryClothing (Ego_r.pdb / FableWin.pdb
//   ??0ArgPasser@CTCInventoryClothing@@QAE@XZ, ?CalculateArmorValues@CTCInventoryClothing@@ABEXAAUArgPasser@1@J@Z: private const, the
//   spelling engine/CTCInventoryClothing.h declares and the landed 0x005B6767 binds); was a file-scope ArgPasser and a public non-const
//   CalculateArmorValues.
class CTCInventoryClothing { public:
    struct ArgPasser {                                  // Ego_r.pdb, 0x30 bytes
        bool  is_suit;                                      // +0x00
        long  num_suit_parts;                               // +0x04
        long  max_suit_parts;                               // +0x08
        long  total_item_armor_value_final;                 // +0x0c
        long  total_cur_armor_value_final;                  // +0x10
        float total_item_attractiveness_value_final;        // +0x14
        float total_cur_attractiveness_value_final;         // +0x18
        float total_item_scariness_value_final;             // +0x1c
        float total_cur_scariness_value_final;              // +0x20
        float total_item_goodstrength_value_final;          // +0x24
        float total_cur_goodstrength_value_final;           // +0x28
        long  total_price;                                  // +0x2c
        ArgPasser();                                    // 0x005B336A
    };
    virtual void GetItemDescription(CWideString& out, long defIndex, bool hidePrice) const;
private:
    void CalculateArmorValues(ArgPasser& values, long defIndex) const;   // 0x005B4EBA
};
void CTCInventoryClothing::GetItemDescription(CWideString& out, long defIndex, bool hidePrice) const
{
    ArgPasser values;
    CalculateArmorValues(values, defIndex);
    CDataBank* bank = CMainGameComponent::Get()->TextBank;
    long change = values.total_item_armor_value_final - values.total_cur_armor_value_final;
    out += bank->GetTextBySymbol("TEXT_GUI_MENU_ARMOUR_RATING");
    out += CWideString(L" ");
    out += GFIntToWideString(values.total_item_armor_value_final);
    out += CWideString(L" (");
    if (change > 0)
        out += CWideString(L"+");
    out += GFIntToWideString(change);
    out += CWideString(L")\n");
    if (values.is_suit) {
        out += bank->GetTextBySymbol("TEXT_GUI_MENU_PARTS_ACQUIRED");
        out += CWideString(L" ");
        out += GFIntToWideString(values.num_suit_parts);
        out += CWideString(L"/");
        out += GFIntToWideString(values.max_suit_parts);
        out += CWideString(L"\n");
    }
    if (!hidePrice) {
        out += bank->GetTextBySymbol("TEXT_GUI_MENU_PRICE");
        out += CWideString(L" ") + GFIntToWideString(values.total_price);
        out += CWideString(L"\n");
    }
    change = (long)(values.total_item_attractiveness_value_final - values.total_cur_attractiveness_value_final);
    out += bank->GetTextBySymbol("TEXT_GUI_MENU_ATTRACTIVENESS");
    out += CWideString(L" ");
    if (values.total_item_attractiveness_value_final > 0.0f)
        out += CWideString(L"+");
    out += GFIntToWideString((long)values.total_item_attractiveness_value_final);
    out += CWideString(L" (");
    if (change > 0)
        out += CWideString(L"+");
    out += GFIntToWideString(change);
    out += CWideString(L")\n");
    change = (long)(values.total_item_scariness_value_final - values.total_cur_scariness_value_final);
    out += bank->GetTextBySymbol("TEXT_GUI_MENU_SCARINESS");
    out += CWideString(L" ");
    if (values.total_item_scariness_value_final > 0.0f)
        out += CWideString(L"+");
    out += GFIntToWideString((long)values.total_item_scariness_value_final);
    out += CWideString(L" (");
    if (change > 0)
        out += CWideString(L"+");
    out += GFIntToWideString(change);
    out += CWideString(L")\n");
    change = (long)(values.total_item_goodstrength_value_final - values.total_cur_goodstrength_value_final);
    out += bank->GetTextBySymbol("TEXT_GUI_MENU_ALIGNMENT_MODIFIER");
    out += CWideString(L" ");
    if (values.total_item_goodstrength_value_final > 0.0f)
        out += CWideString(L"+");
    out += GFIntToWideString((long)values.total_item_goodstrength_value_final);
    out += CWideString(L" (");
    if (change > 0)
        out += CWideString(L"+");
    out += GFIntToWideString(change);
    out += CWideString(L")\n");
    out += CTCInventoryItem::GetDetails(defIndex);
}