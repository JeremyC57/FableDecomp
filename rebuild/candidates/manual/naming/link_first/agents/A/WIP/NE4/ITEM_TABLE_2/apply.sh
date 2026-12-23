# apply.sh : clean tree -> ITEM_TABLE_2 (sourced env, worktree root)
bash $KEEP/restore.sh; python3 $KEEP/ITEM_TABLE_2/edit.py && python3 $KEEP/ITEM_TABLE_2/callers.py && python3 $KEEP/ITEM_TABLE_2/edit_tests.py
