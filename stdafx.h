// stdafx.h

#pragma once

#ifndef STDAFX_H
#define STDAFX_H

#pragma warning(disable: 4100)  // Unreferenced formal parameter

#include "targetver.h"

#include <windows.h>            // Master include file for Windows applications (includes additional header files; see below)

//#include <winnt.h>              // SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX, GROUP_AFFINITY
//#include <sysinfoapi.h>         // GetLogicalProcessorInformationEx()
//#include <systemtopologyapi.h>  // GetNumaNodeProcessorMaskEx()
//#include <processtopologyapi.h> // SetThreadGroupAffinity()
//#include <winbase.h>            // SetThreadAffinityMask()
//#include <processthreadsapi.h>  // GetCurrentThread()
//#include <synchapi.h>           // Sleep()
//#include <profileapi.h>         // QueryPerformanceCounter(), QueryPerformanceFrequency()

#include <stdio.h>              // _IONBF, printf(), scanf_s(), fopen_s(), fseek(), ftell(), fclose(), fprintf(), fgets(), sprintf_s()
#include <stdlib.h>             // _countof(), atoi(), atoll(), strtoull(), malloc(), calloc(), free(), _aligned_malloc(), _aligned_free(), qsort()
#include <string.h>             // strcmp(), strncmp(), strchr(), strstr(), strcpy_s()
#include <sys/timeb.h>          // _timeb, _ftime_s()
#include <process.h>            // _beginthread(), _endthread()
#include <omp.h>                // Open MP
#include <intrin.h>             // __popcnt64(), _BitScanForward64(), _mm_prefetch()
#include <immintrin.h>          // _pdep_u64(), _pext_u64()
#include <math.h>               // round(), roundf(), pow(), log()
#include <assert.h>             // assert()
#include <malloc.h>             // malloc(), calloc(), free(), _aligned_malloc(), _aligned_free()

#endif // !STDAFX_H