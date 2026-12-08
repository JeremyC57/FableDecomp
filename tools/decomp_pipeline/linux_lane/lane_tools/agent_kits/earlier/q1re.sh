# q1re.sh: re-compare every kept h/n pair of the Q49-1 census with the keyed coffeq; one line per object: EQUAL|DIFF <keys>
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF50; cd $A/q1/obj
for f in $(ls h); do [ -f n/$f ] || continue; r=$(python3 $A/gen/coffeq.py h/$f n/$f 2>/dev/null); echo "$(echo "$r" | head -1 | awk '{print $1}')	${f%.obj}	$(echo "$r" | grep -v align | tail -n +2 | tr -s ' ' | tr '\n' ' ')	$(echo "$r" | grep -c '  align')"; done
