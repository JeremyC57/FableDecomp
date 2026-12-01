# guard568.sh: source me. Stops the caller when the landing marker exists.
M=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS
if [ -e "$M" ]; then echo "LANDING_IN_PROGRESS present: stopping"; exit 3; fi
