// CThingFilter_IsUnconscious::operator()(const CThing& thing) const -- always false in retail: no thing counts as unconscious for the search filters
// Leaf: ??RCThingFilter_IsUnconscious@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A73E0: `xor al,al ; ret 4` (the thing is not read).
// Name evidence: Ego_r.pdb 0x005A2E50 + FableWin.pdb 0x01F93D10 ??RCThingFilter_IsUnconscious@@QBE_NABVCThing@@@Z; the landed caller 0x007F70D0
//   (CThingSearchTools::GetPBestThingInRoughArea<CFilter_Bind4<..., std::unary_negate<CThingFilter_IsUnconscious> >, ...>) binds this spelling
//   at 0x006A73E0 (reloc_bindings.tsv). Was the stand-in fn_operator (a byte-identical label shared with CQuestManager::IsQuestFailed 0x004AF280).
// Class: no shared CThingFilter_IsUnconscious header exists; a local declaration with the PDB signature (an empty filter functor).
class CThing;

class CThingFilter_IsUnconscious {
public:
    bool operator()(const CThing& thing) const;
};

bool CThingFilter_IsUnconscious::operator()(const CThing& thing) const
{
    return false;
}
