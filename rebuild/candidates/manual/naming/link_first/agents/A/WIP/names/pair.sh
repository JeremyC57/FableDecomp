#!/bin/bash
# pair.sh <recording>: play it in retail, then in the build; results in run_rec/<recording>_{retail,build}.txt
R=$S/run_rec; for x in Fable.exe:retail FableDecomp.exe:build; do bash $S/recorder/test.sh play ${x%:*} $1 ${2:-240}; cp $R/game/$1_play.txt $R/$1_${x#*:}.txt; done; echo pair done
