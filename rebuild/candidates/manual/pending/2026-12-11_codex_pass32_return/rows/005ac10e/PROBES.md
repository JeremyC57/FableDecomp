# CTCInventoryTrade::ConstructActualBuyInventoryPC

The donor source matches all 3,532 bytes and all 210 relocation fields. Restoring the original direct PTop_Level_List downcast on tc_inventory_trade.cpp line 5187 corrected the subtitle join. The function still uses the saved local to find its first child on line 5189. The retained caller, initializer and six subtitle procedures also match. The exact build, its 16-case comparison and the remaining pick-any review are documented in [donor/RESULTS.md](donor/RESULTS.md).

## Earlier measurements


The latest source and receipts are in [donor/RESULTS.md](donor/RESULTS.md). The primary has four differing bytes, with all 210 fields rebound. Its original three subtitle definitions reproduce the native BSS order plus all six startup and exit procedures.

The packet source fails to compile with the combined headers. The PC switch uses the shared CTCInventoryTrade::EItem_Menu_Type values MENU_TYPE_CLOTHING, MENU_TYPE_WEAPONS and MENU_TYPE_ITEMS. The same class header records the original spellings and arm values. The call at the start uses ResetInventoryTradeItems, the public name from both game symbol sets for 0059D9AD. The previous source printed ResetTradeLists. Both the hand-authored shop access and the UI casts now use the typed shared declarations. The Ego_d locals give the two iterator names found and findit.

The current primary builds to the full 3,532 bytes with 210 relocation fields. At 005ACB58 and 005ACB5B, retail reloads the category children into ESI before it reloads the frame into EDI. The compiler emits the two independent loads in reverse order. This produces four differing bytes. The original loop scopes and typed UI casts preserve the remainder of the primary. See ORIGINAL_FORMS.tsv. Full verification is pending.
