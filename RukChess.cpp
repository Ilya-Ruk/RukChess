// Chess.cpp

#include "stdafx.h"

#include "BitBoard.h"
#include "Board.h"
#include "Book.h"
#include "Def.h"
#include "Game.h"
#include "Gen.h"
#include "Hash.h"
#include "NNUE2.h"
#include "Tests.h"
#include "Tuning.h"
#include "UCI.h"
#include "Utils.h"

int main(int argc, char** argv)
{
    // Print program name, program version and copyright information

    printf("%s %s\n", PROGRAM_NAME, PROGRAM_VERSION);
    printf("Copyright (C) %s %s\n", YEAR, AUTHOR);

    // Initialize threads

    /*
        https://learn.microsoft.com/en-us/cpp/parallel/openmp/3-run-time-library-functions?view=msvc-170#microsoft-specific
    */
    omp_set_dynamic(0);

    HardwareMaxThreads = omp_get_max_threads(); // Save hardware max. threads
    HardwareMaxThreads = MIN(HardwareMaxThreads, MAX_THREADS);

    MaxThreads = DEFAULT_THREADS;

    printf("\n");
    printf("Max. threads %d\n", HardwareMaxThreads);
    printf("Threads %d\n", MaxThreads);

    // Initialize main board

    BOOL InitMainBoardResult = InitMainBoard();

    if (InitMainBoardResult == FALSE) {
        printf("Main board not initialized!\n");

        Sleep(3000);

        goto Done;
    }

    // Initialize board list

    BOOL InitBoardListResult = InitBoardList();

    if (InitBoardListResult == FALSE) {
        printf("Board list not initialized!\n");

        Sleep(3000);

        goto Done;
    }

    // Initialize threads bind

#ifdef BIND_THREAD_V1
    InitThreadNode();
#endif // BIND_THREAD_V1

    // Initialize bit boards

    InitBitBoards();

    // Initialize hash table

    InitHashTable(DEFAULT_HASH_TABLE_SIZE);

    printf("\n");
    printf("Max. hash table size %d Mb\n", MAX_HASH_TABLE_SIZE);
    printf("Hash table size %d Mb\n", DEFAULT_HASH_TABLE_SIZE);

    // Initialize hash boards

    SetRandState(0ULL); // For reproducibility
    InitHashBoards();

    // Initialize LMP

#ifdef LATE_MOVE_PRUNING
    for (int Depth = 0; Depth < 7; Depth++) {
        LateMovePruningTable[Depth] = (int)round(2.98484 + pow(Depth, 1.74716)); // Hakkapeliitta
    }
#endif // LATE_MOVE_PRUNING

    // Initialize LMR

#ifdef LATE_MOVE_REDUCTION
    for (int Depth = 0; Depth < 64; Depth++) {
        for (int MoveNumber = 0; MoveNumber < 64; MoveNumber++) {
            LateMoveReductionTable[Depth][MoveNumber] = (int)MAX(log(Depth + 1) * log(MoveNumber + 1) / 1.70, 1.0); // Hakkapeliitta
        }
    }
#endif // LATE_MOVE_REDUCTION

    // Initialize random generator

    SetRandState(Clock());

    // Load network

    if (argc > 1) {
        LoadNetwork(argv[1]);
    }
    else {
        LoadNetwork(DEFAULT_NNUE_FILE_NAME);
    }

    // Load book

    if (argc > 2) {
        LoadBook(argv[2]);
    }
    else {
        LoadBook(DEFAULT_BOOK_FILE_NAME);
    }

    // Universal Chess Interface (UCI) or Terminal User Interface (TUI)?

    printf("\n");
    printf("Use UCI commands or press Enter to display the menu\n");

    char Buf[64];

    fgets(Buf, sizeof(Buf), stdin);

    if (strncmp(Buf, "uci", 3) == 0) { // UCI
        PrintMode = PRINT_MODE_UCI;

        UCI();

        PrintMode = PRINT_MODE_NORMAL;

        goto Done;
    }

    // TUI

    if (!IsHashTableInitialized()) {
        printf("Hash table not initialized!\n");

        Sleep(3000);

        goto Done;
    }

    if (!IsNetworkLoaded()) {
        printf("Network not loaded!\n");

        Sleep(3000);

        goto Done;
    }

    while (TRUE) {
        printf("Menu:\n");

        printf("\n");

        printf(" 1: New white game\n");
        printf(" 2: New black game\n");
        printf(" 3: New auto game\n");

        printf(" 4: Load game from file (chess.fen) and white game\n");
        printf(" 5: Load game from file (chess.fen) and black game\n");
        printf(" 6: Load game from file (chess.fen) and auto game\n");

        printf(" 7: Built-in drive generator test\n");
        printf(" 8: Load game from file (chess.fen) and drive generator test\n");

        printf(" 9: Bratko-Kopec test (24 positions)\n");
        printf("10: Win-At-Chess test (300 positions)\n");

        printf("11: Built-in search performance test\n");
        printf("12: Built-in evaluate performance test\n");

        printf("13: Generate book file (book.txt) from PGN file (book.pgn)\n");

        printf("14: Converting PGN file (games.pgn) to FEN file (games.fen)\n");

        printf("15: Generate FEN file (games.fen)\n");

        printf("16: Exit\n");

        printf("\n");

        printf("Choice: ");

        int Choice;

        scanf_s("%d", &Choice);

        switch (Choice) {
            case 1:
                InputParametrs();
                SetFen(BoardList[0], StartFen);
                Game(WHITE, BLACK);
                break;

            case 2:
                InputParametrs();
                SetFen(BoardList[0], StartFen);
                Game(BLACK, WHITE);
                break;

            case 3:
                InputParametrs();
                SetFen(BoardList[0], StartFen);
                GameAuto();
                break;

            case 4:
                InputParametrs();
                LoadGame(BoardList[0]);
                Game(WHITE, BLACK);
                break;

            case 5:
                InputParametrs();
                LoadGame(BoardList[0]);
                Game(BLACK, WHITE);
                break;

            case 6:
                InputParametrs();
                LoadGame(BoardList[0]);
                GameAuto();
                break;

            case 7:
                GeneratorTest1();
                break;

            case 8:
                LoadGame(BoardList[0]);
                GeneratorTest2();
                break;

            case 9:
                InputParametrs();
                BratkoKopecTest();
                break;

            case 10:
                InputParametrs();
                WinAtChessTest();
                break;

            case 11:
                InputParametrs();
                SearchPerformanceTest();
                break;

            case 12:
                EvaluatePerformanceTest();
                break;

            case 13:
                GenerateBook();
                break;

            case 14:
                Pgn2Fen();
                break;

            case 15:
                InputParametrs();
                GenerateFen();
                break;

            case 16: // Exit
                goto Done;
        } // switch

        printf("\n");
    } // while

Done:

    FreeBook();

    FreeHashTable();

    FreeBoardList();

    FreeMainBoard();

    return 0;
}