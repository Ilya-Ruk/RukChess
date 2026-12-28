// Game.cpp

#include "stdafx.h"

#include "Game.h"

#include "Board.h"
#include "Book.h"
#include "Def.h"
#include "Gen.h"
#include "Hash.h"
#include "Heuristic.h"
#include "Move.h"
#include "Search.h"
#include "Types.h"
#include "Utils.h"

#define GEN_SKIP_MOVES 8 // Half moves

int HardwareMaxThreads;

int MaxDepth;
U64 MaxNodes;
U64 MaxTime;
int MaxThreads;

U64 ReduceTime = (U64)DEFAULT_REDUCE_TIME;

U64 TimeStart;
U64 TimeStop;
U64 TotalTime;

U64 TargetTime[MAX_TIME_STEPS];

int CompletedDepth;

volatile BOOL StopSearch;

int PrintMode = PRINT_MODE_NORMAL;

void PrintSearchInfo(const int Depth, const int BestScore, const MoveItem* BestMoves)
{
    if (PrintMode == PRINT_MODE_GEN_FEN) {
        return;
    }

    U64 CurrentTime = Clock();

    U64 Nodes = 0ULL;

    int SelDepth = 0;

    for (int Thread = 0; Thread < MaxThreads; Thread++) {
        Nodes += SearchDataList[Thread]->Nodes;

        SelDepth = MAX(SelDepth, SearchDataList[Thread]->SelDepth);
    }

    TotalTime = CurrentTime - TimeStart;

    if (PrintMode == PRINT_MODE_UCI) {
        printf("info depth %d seldepth %d nodes %llu time %llu", Depth, SelDepth, Nodes, TotalTime);

        if (BestScore <= -INF + MAX_PLY) {
            printf(" score mate %d", (-INF - BestScore) / 2);
        }
        else if (BestScore >= INF - MAX_PLY) {
            printf(" score mate %d", (INF - BestScore + 1) / 2);
        }
        else {
            printf(" score cp %d", BestScore);
        }

        if (TotalTime >= 1000ULL) {
            printf(" nps %llu", 1000ULL * Nodes / TotalTime);
        }

        if (TimeStop == 0ULL || (TimeStop - CurrentTime) >= 3000ULL) {
            printf(" hashfull %d", FullHash());
        }

        printf(" pv");
    }
    else { // PRINT_MODE_NORMAL/PRINT_MODE_TESTS
        if (Depth == 1) {
            printf("\n");
        }

        printf("Depth %2d / %2d Score %6.2f Nodes %9llu Hashfull %5.2f%% Time %6.2f", Depth, SelDepth, (double)BestScore / 100.0, Nodes, (double)FullHash() / 10.0, (double)TotalTime / 1000.0);

        printf(" PV");
    }

    for (int Ply = 0; Ply < MAX_PLY && BestMoves[Ply].Move; Ply++) {
        printf(" %s%s", BoardName[MOVE_FROM(BestMoves[Ply].Move)], BoardName[MOVE_TO(BestMoves[Ply].Move)]);

        if (BestMoves[Ply].Type & MOVE_PAWN_PROMOTE) {
            printf("%c", PiecesCharBlack[MOVE_PROMOTE_PIECE_TYPE(BestMoves[Ply].Move)]);
        }
    }

    printf("\n");
}

BOOL PrintSearchResult(const BOOL InCheck, const int BestScore, const MoveItem BestMove)
{
    if (PrintMode == PRINT_MODE_GEN_FEN) {
        return FALSE;
    }

    U64 Nodes = 0ULL;

#ifdef USE_STATISTIC
    U64 HashCount = 0ULL;
    U64 EvaluateCount = 0ULL;
    U64 CutoffCount = 0ULL;
    U64 QuiescenceCount = 0ULL;
#endif // USE_STATISTIC

    for (int Thread = 0; Thread < MaxThreads; Thread++) {
        Nodes += SearchDataList[Thread]->Nodes;

#ifdef USE_STATISTIC
        HashCount += SearchDataList[Thread]->HashCount;
        EvaluateCount += SearchDataList[Thread]->EvaluateCount;
        CutoffCount += SearchDataList[Thread]->CutoffCount;
        QuiescenceCount += SearchDataList[Thread]->QuiescenceCount;
#endif // USE_STATISTIC
    }

    if (PrintMode == PRINT_MODE_UCI) {
        printf("info nodes %llu", Nodes);

        if (TotalTime >= 1000ULL) {
            printf(" nps %llu", 1000ULL * Nodes / TotalTime);
        }

        if (TimeStop == 0ULL || (TimeStop - Clock()) >= 3000ULL) {
            printf(" hashfull %d", FullHash());
        }

        printf("\n");

        if (BestMove.Move) {
            printf("bestmove %s%s", BoardName[MOVE_FROM(BestMove.Move)], BoardName[MOVE_TO(BestMove.Move)]);

            if (BestMove.Type & MOVE_PAWN_PROMOTE) {
                printf("%c", PiecesCharBlack[MOVE_PROMOTE_PIECE_TYPE(BestMove.Move)]);
            }
        }
        else { // No legal moves
            printf("bestmove 0000");
        }

        printf("\n");

        return FALSE;
    }
    else if (PrintMode == PRINT_MODE_NORMAL) {
        if (!BestMove.Move) { // No legal moves
            if (InCheck) { // Checkmate
                printf("\n");

                if (BoardList[0]->CurrentColor == WHITE) {
                    printf("0-1 {Black mates}!\n");
                }
                else { // BLACK
                    printf("1-0 {White mates}!\n");
                }
            }
            else { // Stalemate
                printf("\n");
                printf("1/2-1/2 {Draw by stalemate}!\n");
            }

            return FALSE;
        }

        char NotateMoveStr[16];

        NotateMove(BoardList[0], BestMove, NotateMoveStr);

        MakeMove(BoardList[0], BestMove);

        PrintBoard(BoardList[0]);

        printf("\n");

        if (BoardList[0]->CurrentColor == WHITE) {
            printf("%d: ... %s%s", BoardList[0]->HalfMoveNumber / 2, BoardName[MOVE_FROM(BestMove.Move)], BoardName[MOVE_TO(BestMove.Move)]);
        }
        else { // BLACK
            printf("%d: %s%s", BoardList[0]->HalfMoveNumber / 2 + 1, BoardName[MOVE_FROM(BestMove.Move)], BoardName[MOVE_TO(BestMove.Move)]);
        }

        if (BestMove.Type & MOVE_PAWN_PROMOTE) {
            printf("%c", PiecesCharBlack[MOVE_PROMOTE_PIECE_TYPE(BestMove.Move)]);
        }

        printf(" (%s)\n", NotateMoveStr);

        printf("\n");
        printf("Score %.2f Nodes %llu Hashfull %.2f%% Time %.2f", (double)BestScore / 100.0, Nodes, (double)FullHash() / 10.0, (double)TotalTime / 1000.0);

        if (TotalTime >= 1000ULL) {
            printf(" NPS %llu", 1000ULL * Nodes / TotalTime);
        }

        printf("\n");

#ifdef USE_STATISTIC
        printf("\n");
        printf("Hash hit %llu Evaluate %llu Cutoff %llu Quiescence %llu\n", HashCount, EvaluateCount, CutoffCount, QuiescenceCount);
#endif // USE_STATISTIC

        if (ABS(BestScore) >= INF - 1) { // Checkmate
            printf("\n");

            if (BoardList[0]->CurrentColor == WHITE) {
                printf("0-1 {Black mates}!\n");
            }
            else { // BLACK
                printf("1-0 {White mates}!\n");
            }

            return FALSE;
        }

        if (IsInsufficientMaterial(BoardList[0])) {
            printf("\n");
            printf("1/2-1/2 {Draw by insufficient mating material}!\n");

            return FALSE;
        }

        if (BoardList[0]->FiftyMove >= 100) {
            printf("\n");
            printf("1/2-1/2 {Draw by fifty moves rule}!\n");

            return FALSE;
        }

        if (PositionRepeat2(BoardList[0]) == 2) {
            printf("\n");
            printf("1/2-1/2 {Draw by 3-fold repetition}!\n");

            return FALSE;
        }

        return TRUE;
    }
    else { // PRINT_MODE_TESTS
        return FALSE;
    }
}

BOOL ComputerMove(void)
{
    BOOL InCheck = IsInCheck(BoardList[0], BoardList[0]->CurrentColor);

    int BestScore = 0;
    MoveItem BestMove = (MoveItem){ 0, 0, 0 };

    TimeStart = Clock();

    if (MaxTime > 0ULL) {
        TimeStop = TimeStart + MaxTime;
    }
    else {
        TimeStop = 0ULL;
    }

    CompletedDepth = 0;

    StopSearch = FALSE;

    int TimeStep = 0;

    AddHashStoreIteration();

    if (GetBookMove(BoardList[0], &BestMove)) {
        SearchDataList[0]->BestScore = 32767;

        SearchDataList[0]->BestMoves[0] = BestMove;
        SearchDataList[0]->BestMoves[1] = (MoveItem){ 0, 0, 0 }; // End of move list

        goto Done;
    }

#pragma omp parallel num_threads(MaxThreads)
    {
        int ThreadId = omp_get_thread_num();

#if defined(BIND_THREAD_V1) || defined(BIND_THREAD_V2)
        BindThread(ThreadId);
#endif // BIND_THREAD_V1 || BIND_THREAD_V2

        BoardItem* ThreadBoard = BoardList[ThreadId];

        ThreadBoard->ThreadId = ThreadId;

        SearchDataItem* ThreadSearchData = SearchDataList[ThreadId];

        ThreadSearchData->Nodes = 0ULL;

#ifdef USE_STATISTIC
        ThreadSearchData->HashCount = 0ULL;
        ThreadSearchData->EvaluateCount = 0ULL;
        ThreadSearchData->CutoffCount = 0ULL;
        ThreadSearchData->QuiescenceCount = 0ULL;
#endif // USE_STATISTIC

        ThreadSearchData->SelDepth = 0;

        ThreadSearchData->BestMoves[0] = (MoveItem){ 0, 0, 0 }; // End of move list

        ClearHeuristic(ThreadSearchData);

#ifdef KILLER_MOVE
        ClearKillerMove(ThreadSearchData);
#endif // KILLER_MOVE

#ifdef COUNTER_MOVE
        ClearCounterMove(ThreadSearchData);
#endif // COUNTER_MOVE

        int ThreadScore = 0;

        for (int Depth = 1; Depth <= MaxDepth; Depth++) {
#ifdef ASPIRATION_WINDOW
            if (Depth >= ASPIRATION_WINDOW_START_DEPTH) {
                int Delta = ASPIRATION_WINDOW_INIT_DELTA;

                int Alpha = ThreadScore - Delta;
                int Beta = ThreadScore + Delta;

                if (Alpha < -2000) {
                    Alpha = -INF;
                }

                if (Beta > 2000) {
                    Beta = INF;
                }

                while (TRUE) {
                    ThreadScore = Search(ThreadBoard, ThreadSearchData, Alpha, Beta, Depth, 0, ThreadSearchData->BestMoves, TRUE, InCheck, FALSE, 0);

                    if (StopSearch) {
                        break; // while
                    }

                    Delta += Delta / 4 + 5;

                    if (ThreadScore <= Alpha) {
                        Beta = (Alpha + Beta) / 2;

                        Alpha = ThreadScore - Delta;

                        if (Alpha < -2000) {
                            Alpha = -INF;
                        }
                    }
                    else if (ThreadScore >= Beta) {
                        Beta = ThreadScore + Delta;

                        if (Beta > 2000) {
                            Beta = INF;
                        }
                    }
                    else { // ThreadScore > Alpha && ThreadScore < Beta
                        break; // while
                    }
                }
            }
            else {
#endif // ASPIRATION_WINDOW
                ThreadScore = Search(ThreadBoard, ThreadSearchData, -INF, INF, Depth, 0, ThreadSearchData->BestMoves, TRUE, InCheck, FALSE, 0);
#ifdef ASPIRATION_WINDOW
            }
#endif // ASPIRATION_WINDOW

            if (StopSearch) {
                break; // for (depth)
            }

            if (ThreadId == 0) { // Master thread
                CompletedDepth = Depth;

                PrintSearchInfo(CompletedDepth, ThreadScore, ThreadSearchData->BestMoves);

                if (CompletedDepth >= MIN_SEARCH_DEPTH) {
                    if (BestMove.Move == ThreadSearchData->BestMoves[0].Move) { // Move not changed
                        if (TimeStep > 0) {
                            TimeStep--;
                        }
                    }
                    else { // Move changed
                        TimeStep = MAX_TIME_STEPS - 1;
                    }
                }

                U64 TargetTimeLocal = TargetTime[TimeStep];

                if (TargetTimeLocal > 0ULL && CompletedDepth >= MIN_SEARCH_DEPTH && BestScore > ThreadScore) {
                    TargetTimeLocal = (U64)((double)TargetTimeLocal * MIN((1.0 + (double)(BestScore - ThreadScore) / 80.0), 2.0));
                }

                BestScore = ThreadScore;
                BestMove = ThreadSearchData->BestMoves[0];

                if (TargetTimeLocal > 0ULL && CompletedDepth >= MIN_SEARCH_DEPTH && (Clock() - TimeStart) >= TargetTimeLocal) { // Target time is up
                    break; // for (depth)
                }
            }

            if (!ThreadSearchData->BestMoves[0].Move) { // No legal moves
                break; // for (depth)
            }

            if (ThreadScore < -INF + Depth || ThreadScore > INF - Depth) { // Checkmate
                break; // for (depth)
            }
        } // for

        if (ThreadId == 0) { // Master thread
            StopSearch = TRUE; // Stop helper threads
        }
    } // pragma omp parallel

    SearchDataList[0]->BestScore = BestScore;

    SearchDataList[0]->BestMoves[0] = BestMove;
    SearchDataList[0]->BestMoves[1] = (MoveItem){ 0, 0, 0 }; // End of move list

Done:

    TimeStop = Clock();
    TotalTime = TimeStop - TimeStart;

    return PrintSearchResult(InCheck, BestScore, BestMove);
}

void ComputerMoveThread(void* ignored)
{
    ComputerMove();

    _endthread();
}

BOOL HumanMove(void)
{
    while (TRUE) {
        BOOL InCheck = IsInCheck(BoardList[0], BoardList[0]->CurrentColor);

        printf("\n");
        printf("Enter move (e2e4, e7e8q, undo, save, exit) %c ", (InCheck ? '!' : '>'));

        char ReadStr[64];

        ReadStr[0] = '\0'; // Nul

        scanf_s("%9s", ReadStr, (unsigned)_countof(ReadStr));

        if (
            strcmp(ReadStr, "undo") == 0
            && BoardList[0]->HalfMoveNumber >= 2
            && BoardList[0]->MoveTable[BoardList[0]->HalfMoveNumber - 1].Hash
            && BoardList[0]->MoveTable[BoardList[0]->HalfMoveNumber - 2].Hash
        ) {
            UnmakeMove(BoardList[0]);
            UnmakeMove(BoardList[0]);

            PrintBoard(BoardList[0]);

            continue; // Next string
        }

        if (strcmp(ReadStr, "save") == 0) {
            SaveGame(BoardList[0]);

            continue; // Next string
        }

        if (strcmp(ReadStr, "exit") == 0) {
            return FALSE;
        }

        if (strlen(ReadStr) == 4 || strlen(ReadStr) == 5) { // Move (e2e4, e7e8q)
            int FileFrom = ReadStr[0] - 'a';
            int RankFrom = 7 - (ReadStr[1] - '1');

            int From = SQUARE_CREATE(FileFrom, RankFrom);

            int FileTo = ReadStr[2] - 'a';
            int RankTo = 7 - (ReadStr[3] - '1');

            int To = SQUARE_CREATE(FileTo, RankTo);

            int PromotePieceType;

            if (ReadStr[4] == 'N' || ReadStr[4] == 'n') {
                PromotePieceType = KNIGHT;
            }
            else if (ReadStr[4] == 'B' || ReadStr[4] == 'b') {
                PromotePieceType = BISHOP;
            }
            else if (ReadStr[4] == 'R' || ReadStr[4] == 'r') {
                PromotePieceType = ROOK;
            }
            else if (ReadStr[4] == 'Q' || ReadStr[4] == 'q') {
                PromotePieceType = QUEEN;
            }
            else {
                PromotePieceType = 0;
            }

            int Move = MOVE_CREATE(From, To, PromotePieceType);

            int GenMoveCount;
            MoveItem MoveList[MAX_GEN_MOVES];

            GenMoveCount = 0;
            GenerateAllMoves(BoardList[0], NULL, NULL, MoveList, &GenMoveCount);

            for (int MoveNumber = 0; MoveNumber < GenMoveCount; MoveNumber++) {
                if (MoveList[MoveNumber].Move == Move) {
                    char NotateMoveStr[16];

                    NotateMove(BoardList[0], MoveList[MoveNumber], NotateMoveStr);

                    MakeMove(BoardList[0], MoveList[MoveNumber]);

                    if (IsInCheck(BoardList[0], CHANGE_COLOR(BoardList[0]->CurrentColor))) { // Illegal move
                        UnmakeMove(BoardList[0]);

                        break; // for
                    }

                    PrintBoard(BoardList[0]);

                    printf("\n");

                    if (BoardList[0]->CurrentColor == WHITE) {
                        printf("%d: ... %s%s", BoardList[0]->HalfMoveNumber / 2, BoardName[MOVE_FROM(MoveList[MoveNumber].Move)], BoardName[MOVE_TO(MoveList[MoveNumber].Move)]);
                    }
                    else { // BLACK
                        printf("%d: %s%s", BoardList[0]->HalfMoveNumber / 2 + 1, BoardName[MOVE_FROM(MoveList[MoveNumber].Move)], BoardName[MOVE_TO(MoveList[MoveNumber].Move)]);
                    }

                    if (MoveList[MoveNumber].Type & MOVE_PAWN_PROMOTE) {
                        printf("%c", PiecesCharBlack[MOVE_PROMOTE_PIECE_TYPE(MoveList[MoveNumber].Move)]);
                    }

                    printf(" (%s)\n", NotateMoveStr);

                    if (IsInsufficientMaterial(BoardList[0])) {
                        printf("\n");
                        printf("1/2-1/2 {Draw by insufficient mating material}!\n");

                        return FALSE;
                    }

                    if (BoardList[0]->FiftyMove >= 100) {
                        printf("\n");
                        printf("1/2-1/2 {Draw by fifty moves rule}!\n");

                        return FALSE;
                    }

                    if (PositionRepeat2(BoardList[0]) == 2) {
                        printf("\n");
                        printf("1/2-1/2 {Draw by 3-fold repetition}!\n");

                        return FALSE;
                    }

                    return TRUE;
                } // if
            } // for
        } // if
    } // while
}

void InputParametrs(void)
{
    // Max. depth

    printf("\n");
    printf("Max. depth (min. 1 max. %d; 0 - %d): ", MAX_PLY, MAX_PLY);

    int InputDepth;

    scanf_s("%d", &InputDepth);

    MaxDepth = (InputDepth >= 1 && InputDepth <= MAX_PLY) ? InputDepth : MAX_PLY;

    // Max. nodes

    printf("Max. nodes (min. 1; 0 - No limit): ");

    int InputNodes;

    scanf_s("%d", &InputNodes);

    MaxNodes = InputNodes >= 1 ? (U64)InputNodes : 0ULL;

    // Max. time and target time

    printf("Max. time (min. 1; 0 - No limit), sec.: ");

    int InputMaxTime;

    scanf_s("%d", &InputMaxTime);

    MaxTime = (InputMaxTime >= 1) ? ((U64)InputMaxTime * 1000ULL) : 0ULL;

    if (MaxTime > 0ULL) {
        MaxTime = (MaxTime > ReduceTime) ? (MaxTime - ReduceTime) : 1ULL;
    }

    memset(TargetTime, 0, sizeof(TargetTime));

    // Hash table size

    printf("Hash table size (min. 1 max. %d; 0 - %d), Mb: ", MAX_HASH_TABLE_SIZE, DEFAULT_HASH_TABLE_SIZE);

    int InputHashSize;

    scanf_s("%d", &InputHashSize);

    InputHashSize = (InputHashSize >= 1 && InputHashSize <= MAX_HASH_TABLE_SIZE) ? InputHashSize : DEFAULT_HASH_TABLE_SIZE;

    InitHashTable(InputHashSize);

    // Max. threads

    printf("Threads (min. 1 max. %d; 0 - %d): ", HardwareMaxThreads, DEFAULT_THREADS);

    int InputThreads;

    scanf_s("%d", &InputThreads);

    MaxThreads = (InputThreads >= 1 && InputThreads <= HardwareMaxThreads) ? InputThreads : DEFAULT_THREADS;

    InitBoardList();
}

void Game(const int HumanColor, const int ComputerColor)
{
    PrintBoard(BoardList[0]);

    while (TRUE) {
        if (BoardList[0]->CurrentColor == HumanColor) {
            if (!HumanMove()) {
                return;
            }
        }

        if (BoardList[0]->CurrentColor == ComputerColor) {
            if (!ComputerMove()) {
                return;
            }
        }
    }
}

void GameAuto(void)
{
    PrintBoard(BoardList[0]);

    while (TRUE) {
        if (!ComputerMove()) {
            return;
        }
    }
}

void LoadGame(BoardItem* Board)
{
    FILE* File;

    fopen_s(&File, "chess.fen", "r");

    if (File == NULL) { // File open error
        printf("File 'chess.fen' open error!\n");

        return;
    }

    char Fen[MAX_FEN_LENGTH];

    fgets(Fen, sizeof(Fen), File);

    SetFen(Board, Fen);

    fclose(File);
}

void SaveGame(const BoardItem* Board)
{
    FILE* File;

    fopen_s(&File, "chess.fen", "w");

    if (File == NULL) { // File create (open) error
        printf("File 'chess.fen' create (open) error!\n");

        return;
    }

    char Fen[MAX_FEN_LENGTH];

    GetFen(Board, Fen);

    fprintf(File, "%s", Fen);

    fclose(File);
}

void GenerateFen(void)
{
    printf("\n");
    printf("Games (min. 1): ");

    int MaxGames;

    scanf_s("%d", &MaxGames);

    MaxGames = MAX(MaxGames, 1);

    FILE* File;

    fopen_s(&File, "games.fen", "w");

    if (File == NULL) { // File create (open) error
        printf("File 'games.fen' create (open) error!\n");

        return;
    }

    printf("\n");

    PrintMode = PRINT_MODE_GEN_FEN;

    for (int GameNumber = 1; GameNumber <= MaxGames; GameNumber++) {
        if ((GameNumber % 10) == 0) {
            printf("Game number %d\n", GameNumber);
        }

        // Prepare new game

        SetFen(BoardList[0], StartFen);

        ClearHashTable();

        GenFenItem Fens[MAX_GAME_MOVES + 1];
        int FensCount = 0;

        double Result = 0.5; // Draw (default)

        while (TRUE) {
            ComputerMove();

            int BestScore = SearchDataList[0]->BestScore;
            MoveItem BestMove = SearchDataList[0]->BestMoves[0];

            if (!BestMove.Move) { // No legal moves
                if (IsInCheck(BoardList[0], BoardList[0]->CurrentColor)) { // Checkmate
                    if (BoardList[0]->CurrentColor == WHITE) {
                        Result = 0.0; // Black win
                    }
                    else { // BLACK
                        Result = 1.0; // White win
                    }
                }
                else { // Stalemate
                    Result = 0.5; // Draw
                }

                break; // while
            }

            if (
                BoardList[0]->HalfMoveNumber >= GEN_SKIP_MOVES
                && BestScore != 32767 // Not book move
                && !IsInCheck(BoardList[0], BoardList[0]->CurrentColor)
                && !(BestMove.Type & (MOVE_CAPTURE | MOVE_PAWN_PROMOTE)) // Not capture/promote move
                && ABS(BestScore) <= 2000
            ) {
                GetFen(BoardList[0], Fens[FensCount].Fen);
                Fens[FensCount].Score = BestScore;

                FensCount++;
            }

            MakeMove(BoardList[0], BestMove);

            if (IsInsufficientMaterial(BoardList[0])) {
                Result = 0.5; // Draw

                break; // while
            }

            if (BoardList[0]->FiftyMove >= 100) {
                Result = 0.5; // Draw

                break; // while
            }

            if (PositionRepeat2(BoardList[0]) == 2) {
                Result = 0.5; // Draw

                break; // while
            }
        } // while

        // Save game

        for (int Index = 0; Index < FensCount; Index++) {
            fprintf(File, "%s|%d|%.1f\n", Fens[Index].Fen, Fens[Index].Score, Result);
        }
    } // for

    PrintMode = PRINT_MODE_NORMAL;

    fclose(File);
}