# . env.sh : for the scripts of J (own copies of keep/ED7/used; KEEP = J, objects in n1/w/J/w/used/obj)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED2.env
export KEEP=$S/keep/ED6/J W=$S/wt_ed2 FABLE_ROOT=$S/wt_ed2 FABLE_REPO=$S/wt_ed2 PY=$S/lanes/ED1/venv/bin/python3 D=$S/lanes/ED2/n1/w/J/w/used PYTHONPATH=$S/keep/ED6/J
if tail -1 $S/landq.log | grep -q ' start' || pgrep -f 'respell_batch.py build' > /dev/null; then export J7=1; else export J7=2; fi
