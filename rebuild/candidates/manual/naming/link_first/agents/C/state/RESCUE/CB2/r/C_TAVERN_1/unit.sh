# unit.sh : trial of the unit file 005eb9e0 of C_TAVERN_1 and each of its functions against Fable.exe
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; V=$L/r/C_TAVERN_1
timeout 280 bash $L/r/trn.sh C_TAVERN_1 t3 005eb9e0 > /dev/null 2>&1; tr '|' '\n' < $V/t3 | cut -c1-240 | grep -v "NEW\| ref" | head
. $L/e.sh; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; cd $S/wt_cb2_h
for x in '005eb180 ^\?SetStateAfterInstructions@CTCTavernGame@@' '005e9b20 ^\?SetState@CTCTavernGame@@' '005eb080 ^\?SetStateAfterOK@CTCTavernGame@@' '005eb9e0 ^\?FrameUpdate@CTCTavernGame@@' '005ec0f0 ^\?EnterGame@CTCTavernGame@@'; do set -- $x; python3 $L/tools/eqretail.py $V/e/005eb9e0.obj $1 "$2" 2>/dev/null | sed -n 1p | cut -c1-200; done
