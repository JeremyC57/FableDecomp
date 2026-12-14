# 006BB4A0 · CGameTimeManager::IsVillageTimeBetween

Ego_r 006F6CD0 and FableWin 02460A00. VillageTime at +1C distinguishes this method from 006BB390. Also verified the unregistered 51-byte clock conversion at 006BB350.

The public village method and regular method precede the three-float private overload in both debug builds. The result includes the start and excludes the end, wrapping through midnight for equal or reversed arguments. The first test rounded the reciprocal differently on a 06:00 edge. The final oracle uses stored float reciprocals and a double sum, with all original boundary cases retained. All 14 references and the three conversion references match. The conversion is between the 76-byte clock getter and 006BB390, after four alignment bytes. Ego_r 006F6B30 identifies GetTimeFrom24HourClock. No extra primary claimed.
