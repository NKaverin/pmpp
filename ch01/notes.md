# Chapter 1 notes

## Machine
- CPU: Intel i5-11400H, 6 cores. Per core: L1 data 48 kb, L2 1.25 mb, L3 12 mb (shared by all cores).
- RAM: 3200 MT/s. 2 slots, peak 51.2 gb/s.

## STREAM, one core, 16m elements
- Counted gb/s: scale 20.6, add 23.1, triad 23.3
- Actual gb/s, with the read before each write: 30.8 to 31.0 for scale, add and triad, about 60% of the 51.2 peak
- MSVC replaced two loops: copy with a call to memcpy (34.1 gb/s), fill with rep stos (35.7 gb/s). Both write without reading first, so counted = actual
- Streaming stores, 16M elements: fill_nt 34.7, copy_nt 28.6 gb/s
- In L1 (8 kb): fill (rep stos) 244 gb/s, fill_nt 37 gb/s. Streaming stores go to RAM even when the data fits in cache