# slT.sh : the trial tree $L/slT = the parts of $L/bcT that the kit touches
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; B=$L/bcT; A=$L/slT; mkdir -p $A/rebuild/src/compiled/00 $A/rebuild/src/compiled/01 $A/rebuild/tests/00 $A/rebuild/tests/01
for d in rebuild/include $(cd $B; ls -d rebuild/{src/compiled,tests}/00/{c0,c1,c2,c3,a3} rebuild/{src/compiled,tests}/01/21); do rsync -a --delete $B/$d/ $A/$d/ 2>/dev/null || { mkdir -p $A/$d; cp -a $B/$d/. $A/$d/; }; done
ln -sfn $W/tools $A/tools; ln -sfn $W/rebuild/oracles $A/rebuild/oracles; ln -sfn $W/rebuild/build_candidates.ps1 $A/rebuild/build_candidates.ps1; ln -sfn $W/ghidra_out $A/ghidra_out
