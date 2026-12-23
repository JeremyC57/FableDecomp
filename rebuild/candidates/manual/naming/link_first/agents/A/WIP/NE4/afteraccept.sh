# afteraccept.sh KIT KEEPFOLDER "subject" : VT_ACCEPT into the kit, its records (vtk.sh write), then finish2.sh
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; cd $W; k=$1
cp $KEEP/$2/VT_ACCEPT.tsv $KITS/$k/; nice -n 10 bash $KEEP/vtk.sh $k $L/work_$k/obj write > $L/vtw_$k.log 2>&1; grep -c "recorded (VT_ACCEPT)" $L/vtw_$k.log; ls $KITS/$k/logs | grep -c "^vt_"; ls $KITS/$k/logs | grep -c "^vtnortti_"
bash $KEEP/finish2.sh $k $2 "$3"
