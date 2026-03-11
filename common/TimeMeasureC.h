// TimeMeasureC.h : measure time by cpu cycle count
#pragma once
#include <sys/time.h>
#include <cstdint>

class CTimeMeasureC
{
public:
static inline void SetCpuMHz(uint32_t cpuMHz=2000)
{
	cpu_mhz = cpuMHz;
}

static inline void MarkBegin()
{
	__asm__ __volatile__( "rdtsc" : "=a"(lo), "=d"(hi) ); //多核安全版本rdtscp
	m_start_t =  ((uint64_t)lo) | (((uint64_t)hi) << 32);
}

static inline uint64_t MarkEnd()
{
	__asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi)); //多核安全版本rdtscp
	m_end_t = ((uint64_t)lo) | (((uint64_t)hi) << 32);
	return m_end_t - m_start_t;
}

static inline uint64_t MarkEndNS()
{
	__asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi)); //多核安全版本rdtscp
	m_end_t = ((uint64_t)lo) | (((uint64_t)hi) << 32);
	return(m_end_t - m_start_t) * 1000.0 / cpu_mhz;
}

private:
	static uint32_t cpu_mhz; 
	static uint64_t m_start_t;
	static uint64_t m_end_t;
	static uint32_t lo;
	static uint32_t hi; 
	
};


