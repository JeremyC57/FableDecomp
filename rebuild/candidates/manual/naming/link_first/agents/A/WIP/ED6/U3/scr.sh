# scr.sh DIR : result of the two screen builders
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6
bash $K/L1/tc.sh $1 | cut -c1-300; python3 $K/UI/ownfull.py $1 "005c8459=?ConstructScreen@CTCInventoryWeapons@@UAEPAVCComponent@NUISystem@@PAV23@@Z" "005c9a95=?ConstructScreenPC@CTCInventoryWeapons@@UAEPAVCComponent@NUISystem@@PAV23@@Z" | grep strong | grep Screen | cut -c1-130
