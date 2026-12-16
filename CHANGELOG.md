# RukChess change log

## RukChess 4.4.0 (dev)

1. Convert PGN file to FEN file: don`t save first 8 half moves, in check positions and capture/promote moves
2. Corrected the code

## RukChess 4.3.1 (16.12.2026)

Time control bugfix

## RukChess 4.3.0 (11.12.2026)

1. Disabled pruning in IID
2. Increased MAX_HEURISTIC_SCORE to 16384
3. Updated BONUS formula
4. Changed DEFAULT_HASH_TABLE_SIZE from 512 to 256
5. Changed QUANTIZATION_PRECISION_IN from 64 to 32
6. Separated search data from the board
7. Added dynamic memory allocation for the board and search data
8. Accumulator update on demand
9. Optimized AVX2 code
10. Added max. nodes check (and UCI command)
11. Added save best moves in QuiescenceSearch function
12. Corrected time management system
13. Added UCI option ClearHash
14. New book file (820408 positions)
15. Project updated to Microsoft VS 2026
16. Corrected the code

## RukChess 4.2.0 (11.01.2026)

1. Disabled CHECK_EXTENSION
2. Added COUNTER_MOVE_HISTORY_EXTENSION
3. Changed MAX_HEURISTIC_SCORE to 8192
4. Changed BONUS formula
5. Corrected the code

## RukChess 4.1.0 (08.06.2025)

1. Pure shared hash table
2. Increased hidden layer from 256 to 512
3. New neural net "[Net 183, Epoch 111, Hash 0x7342fb032855](https://github.com/Ilya-Ruk/RukChessNets/blob/master/Nets%20183/rukchess_111.nnue)"
4. Corrected the code

## RukChess 4.0.2 (15.02.2025)

1. Changed MAX_MOVES_TO_GO from 25 to 40
2. Save best moves in all threads
3. Added array (ThreadBoardList) to store board for thread
4. Added the ability to specify the name of the book file in a parameter to the program
5. Corrected the code

## RukChess 4.0.1 (19.12.2024)

1. Time control bugfix (https://github.com/Ilya-Ruk/RukChess/issues/5)
2. Added UCI option ReduceTime
3. Changed MAX_MOVES_TO_GO from 40 to 25 (revert in 4.0.2)
4. Changed DEFAULT_REDUCE_TIME from 150 to 25 milliseconds
5. Changed time control from 32767 to 4095 nodes
6. Corrected the code

## RukChess 4.0.0 (10.12.2024)

1. OMP bugfix
2. Using C17
3. Deleted PV-splitting
4. Deleted Root splitting
5. Deleted ABDADA
6. Deleted common tables
7. Lazy SMP is default
8. Deleted simplified evaluation function and sort moves by piece`s square score
9. Deleted sort moves by SEE
10. Alpha-beta pruning with MVV/LVA and heuristic is default
11. Deleted NNUE evaluation function (old Stockfish net)
12. Deleted Adam SGD tuning
13. Quiescence search is default
14. NegaScout is default
15. Using hash move and hash score is default
16. NNUE evaluation function is default (deleted the Toga evaluation function with tuning code)
17. Deleted PVS sorting
18. Deleted LAST_LAYER_AS_FLOAT
19. Deleted Monte Carlo tree search
20. Mate distance pruning after draw conditions and if not root node
21. Added built-in performance test NNUE
22. Save best moves only in master thread (revert in 4.0.2)
23. Don't save best moves in QuiescenceSearch function (revert in 4.3.0)
24. Changed MAX_THREADS from 128 to 64 (MSVC limit for OpenMP)
25. Corrected ComputerMove function
26. Added allocate memory error check
27. Changed time control from 65535 to 32767 nodes
28. Corrected killer move
29. Corrected aspiration window search
30. Changed MIN_BOOK_GAMES from 50 to 30
31. Null move bugfix
32. ProbCut bugfix
33. Corrected singular extension (added condition !SkipMove)
34. Reduced hidden layer from 512 to 256 (revert in 4.1.0)
35. New neural net "[Net 159, Epoch 077, Hash 0x3ba7af1fe396](https://github.com/Ilya-Ruk/RukChessNets/blob/master/Nets%20159/rukchess_077.nnue)"
36. New book file (587604 positions)
37. Corrected the code

## RukChess 3.0.19 (08.05.2024)

1. Added COUNTER_MOVE_HISTORY
2. Corrected COUNTER_MOVE

## RukChess 3.0.18 (16.12.2023)

1. Added optimization for speed
2. Deleted QUIESCENCE_CHECK_EXTENSION_EXTENDED (not used)
3. Converted some C++ code to C
4. Deleted IIR (not used)
5. Added the ability to specify the name of the NNUE file in a parameter to the program
6. New neural net "[Net 122, Epoch 081, Hash 0x7cf57d4dc994](https://github.com/Ilya-Ruk/RukChessNets/blob/master/Nets%20122/rukchess_081.nnue)"
7. New book file (378640 positions)
8. Project updated to Microsoft VS 2022
9. Corrected the code

## RukChess 3.0.17 (17.11.2023)

1. Corrected and enabled ProbCut
2. Added ProbCut for ABDADA
3. Added UCI option BookFile
4. Added UCI option NnueFile

## RukChess 3.0.16 (23.10.2023)

1. Changed QUANTIZATION_PRECISION_IN from 32 to 64 (revert in 4.3.0)
2. Changed type of OutputBias from I16 to I32
3. Multipling OutputBias by QUANTIZATION_PRECISION_IN in ReadNetwork
4. Added search algorithm name to program name
5. Refactored Monte Carlo tree search (just for experimentation)
6. Cleaned up the code
7. New neural net "[Net 110, Epoch 022, Hash 0x6e5001eb7720](https://github.com/Ilya-Ruk/RukChessNets/blob/master/Nets%20110/rukchess_022.nnue)"

## RukChess 3.0.15 (05.02.2023)

1. Refactored the code
2. Corrected the code
3. Cleaned up the code
4. New neural net "[Net 070, Epoch 120, Hash 0x755b16a94877](https://github.com/Ilya-Ruk/RukChessNets/blob/master/Nets%20070/rukchess_120.nnue)"

## RukChess 3.0.14 (16.01.2023)

1. Added Monte Carlo tree search (just for experimentation)
2. Cleaned up the code

## RukChess 3.0.13 (01.01.2023)

1. Reverted correct SEE
2. Added CHANGELOG.md

## RukChess 3.0.12 (28.12.2022)

1. Removed unused code
2. Corrected the code
3. Formatted the code

## RukChess 3.0.11 (24.12.2022)

1. Disabled TuningAdamSGD
2. Corrected the code
3. Formatted the code

## RukChess 3.0.10 (21.12.2022)

1. Fixed bug in TuningAdamSGD
2. Corrected the code

## RukChess 3.0.9 (20.12.2022)

Fixed bug in TuningAdamSGD

## RukChess 3.0.8 (20.12.2022)

Refactored tuning code

## RukChess 3.0.7 (18.12.2022)

Removed king side (KS) and king quadrant (KQ) architectures from NNUE2

## RukChess 3.0.6 (17.12.2022)

1. Added evaluation function name to program name
2. Cleaned up the code

## RukChess 3.0.5 (16.11.2022)

Cleaned up the code

## RukChess 3.0.4 (01.11.2022)

Cleaned up the code

## RukChess 3.0.3 (18.10.2022)

Optimized NNUE2

## RukChess 3.0.2 (14.10.2022)

Optimized NNUE2

## RukChess 3.0.1 (03.10.2022)

1. Optimized SEE (revert in 3.0.13)
2. Optimized search
3. Fixed bug in LazySMP
4. Added README.md
5. Added LICENSE
6. Formatted the code
7. Cleaned up the code

## RukChess 3.0 (05.09.2022)

1. Initial commit
2. Neural net "[Net 001, Epoch 040, Hash 0x71eb63511cb1](https://github.com/Ilya-Ruk/RukChessNets/blob/master/Nets%20001/rukchess_040.nnue)"
