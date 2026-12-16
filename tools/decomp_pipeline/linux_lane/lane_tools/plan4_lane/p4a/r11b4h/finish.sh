#!/bin/bash
# finish.sh : after stage.py, add the unchanged emitter owners, relabel, labels, proof, land_check stub
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/p4a/r11b4h/kit; T=$'\t'
cp $S/p4a/r11b4/kit/land_check.sh $K/
for p in "007a09b0 ??0CTCWillLightning@@QAE@AAVCThing@@@Z" "007a71b0 ??0CTCBattleCharge@@QAE@AAVCThing@@@Z" "007a73f0 ??1CTCBattleCharge@@UAE@XZ" "007c3f10 ??1CTCHealLife@@UAE@XZ" "007cdc20 ??1CTCBurntEffect@@UAE@XZ" "007cdfe0 ??0CTCBurntEffect@@QAE@AAVCThing@@@Z" "007cf0b0 ??1CTCCreatureTintEffect@@UAE@XZ" "007cf110 ??0CTCCreatureTintEffect@@QAE@AAVCThing@@@Z"; do set -- $p; echo "$1$T$2" >> $K/OWNERS.tsv; echo $1 >> $K/HDR_AS_HEAD.txt; done
{ echo "address${T}module${T}name${T}manifest_name_now${T}manifest_module_now"; for l in "0079d7d0 CTCBulletTime" "007a0d80 CTCWillLightning" "007a7be0 CTCBattleCharge" "007c9170 CTCFireballSpell" "007c4420 CTCHealLife" "007cd990 CTCBurntEffect" "007cf0a0 CTCCreatureTintEffect"; do set -- $l; echo "$1${T}$2${T}OnRemove${T}FinalCleanup${T}$2"; done; } > $K/MANIFEST_RELABEL.tsv
{ echo "address${T}name${T}evidence"; for l in "0079d7d0 CTCBulletTime" "007a0d80 CTCWillLightning" "007a7be0 CTCBattleCharge" "007c9170 CTCFireballSpell" "007c4420 CTCHealLife" "007cd990 CTCBurntEffect" "007cf0a0 CTCCreatureTintEffect"; do set -- $l; v=$(awk -F'\t' -v a=$1 '$4==a{print $2}' $S/p4a/tv/rtti.tsv); echo "$1${T}$2::OnRemove${T}PLAN4 P4A_R11B4H: Ego_r.pdb + FableWin.pdb ?OnRemove@$2@@UAEXXZ (public virtual); R11b: the sole owner of $2 vftable 0x$v slot 2, the CTCBase OnRemove slot (anchor 0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb); no direct callers"; done; } > $K/LABELS.tsv
head -1 $S/p4a/r11b4/proof_all.tsv > $K/R11B_PROOF.tsv; grep -P "^(0079d7d0|007a0d80|007a7be0|007c9170|007c4420|007cd990|007cf0a0)\t" $S/p4a/r11b4/proof_all.tsv >> $K/R11B_PROOF.tsv
[ -f $S/p4a/r11b4h/cfg/VT_ACCEPT.tsv ] && cp $S/p4a/r11b4h/cfg/VT_ACCEPT.tsv $K/
[ -d $S/p4a/r11b4h/cfg/logs ] && cp $S/p4a/r11b4h/cfg/logs/* $K/logs/
echo finished $(grep -c . $K/OWNERS.tsv) owners
