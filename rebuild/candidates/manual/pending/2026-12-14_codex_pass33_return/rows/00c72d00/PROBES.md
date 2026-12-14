# SetBuffer on a source

The SDK release and debug symbols distinguish the public const source overload from the protected buffer overload. Slots 2, 3 and 19 were checked in all three OpenAL tables. DISP32 at +af names the buffer overload. Apply the 00c72a40 replacement and remove the old guess together. The branch checker against the original catalog records the expected conflict. The replacement and integration maps document the resolution. No new header is needed.

The original test compilation hold is resolved with a single C++03 driver. All 16 cases pass with both the original and the shared resolver in both object orders, including the real root destructor, free function and protected overload. The guard removes their test doubles. The default standalone driver validates its own resolver and buffer observations before the optimized method. The checks cover cached and lazy calls, playing and paused sources, detach, queue creation, success and release on error.
