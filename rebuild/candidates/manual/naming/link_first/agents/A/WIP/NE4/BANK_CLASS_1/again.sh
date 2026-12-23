# again.sh : tree $L/bcT back to the state of $L/a2T, then edit.py
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env
python3 $KEEP/BANK_CLASS_1/sync.py $L/a2T $L/bcT; cd $L/bcT; python3 $KEEP/BANK_CLASS_1/edit.py
