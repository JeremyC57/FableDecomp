#!/bin/bash
# anonsym.sh ADDR NAME : anonymous-namespace spellings containing NAME in the try.sh object of ADDR (for HAND.in)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh
strings -a $FABLE_P5_WORK/try/$1/$1.obj | grep -a "A0x" | grep -a -- "$2" | sort -u
