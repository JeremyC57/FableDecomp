// CTCInventoryExperience::OnItemSelected(long, bool&) -- nothing to do here: reports the selection as not handled
// Leaf: ?OnItemSelected@CTCInventoryExperience@@UAEXJAA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057A253, 10 bytes: `mov eax,[esp+8] ; mov byte ptr [eax],0 ; ret 8`.
// Name: slot 33 of CTCInventoryExperience's vftable 0x0124F11C (word 0x0124F1A0, its only reference); slot 33 is OnItemSelected in the landed inventory classes
//   (0x005D8797, 0x005FA39C, 0x00583E26, 0x005B48A2), slots 34 and 35 are the landed OnItemSelectedInHand and OnItemDeselected. Ego_r.pdb and
//   FableWin.pdb list the override for this class. The same bytes stand once per class.
class CTCInventoryExperience {                 // only the member defined here, as in the landed 0x0072DD20
public:
    virtual void OnItemSelected(long itemDefIndex, bool& handled);
};
void CTCInventoryExperience::OnItemSelected(long itemDefIndex, bool& handled)
{
    handled = false;
}
