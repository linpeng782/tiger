// TimeMeasureC.cpp : measure time by cpu cycle count
#include "TimeMeasureC.h"

// static vars
uint32_t CTimeMeasureC::cpu_mhz = 2000;
uint64_t CTimeMeasureC::m_start_t= 0;
uint64_t CTimeMeasureC::m_end_t	= 0;
uint32_t CTimeMeasureC::lo = 0;
uint32_t CTimeMeasureC::hi = 0;
