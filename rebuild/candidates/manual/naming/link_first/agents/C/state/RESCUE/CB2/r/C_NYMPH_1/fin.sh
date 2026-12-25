cd /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; . /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e_g.sh; export L
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/hk.sh C_NYMPH_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/hk.out 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/vt6.sh C_NYMPH_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/vt6.run 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/prekit.sh C_NYMPH_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/prekit.txt 2>&1
python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/newspell.py C_NYMPH_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/newspell.txt 2>&1
TT=wt_cb2_h bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/ktest.sh C_NYMPH_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/kt.log 2>&1
bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/acc.sh C_NYMPH_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/access.txt 2>&1
python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/g1.py C_NYMPH_1 > /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/g1.txt 2>&1
echo FIN_DONE >> /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NYMPH_1/g1.txt
