# apply.sh : clean tree -> (ITEM_TABLE_1 when HEAD does not have it) -> ITEM_TABLE_2 (sourced env, worktree root)
bash $KEEP/restore.sh; grep -q "class CSingleItemTable" rebuild/include/libpk/CItem.h || git apply $KEEP/ITEM_TABLE_1/edits.patch; python3 $KEEP/ITEM_TABLE_2/edit.py
