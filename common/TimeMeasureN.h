// TimeMeasureN.h : measure code execution time, nano second
#pragma once
#include <time.h>
//#include <sys/time.h>

typedef unsigned long long timestamp_t;

//获取纳秒时间戳
inline timestamp_t  GetNanoTimestamp()
{
	struct timespec tmp_t;
	clock_gettime(CLOCK_REALTIME, &tmp_t);
	return 1000000000 * tmp_t.tv_sec + tmp_t.tv_nsec;
}


class CTimeMeasureNano
{
public:
	CTimeMeasureNano()
	{
		m_start_t = { 0, 0 };
		m_end_t = { 0, 0 };

		struct timespec tmp_t;
		clock_gettime(CLOCK_REALTIME, &tmp_t);
	}

	~CTimeMeasureNano() {}

inline void MarkBegin()	
{
	//clock_gettime(CLOCK_REALTIME, &m_start_t);
	clock_gettime(CLOCK_REALTIME, &m_start_t);
}

inline long MarkEnd()
{
	clock_gettime(CLOCK_REALTIME, &m_end_t);
	m_nTimeConsumeNano = 1000000000 * (m_end_t.tv_sec - m_start_t.tv_sec) + (m_end_t.tv_nsec - m_start_t.tv_nsec);
	return m_nTimeConsumeNano;
}

inline long GetTimeConsumeNano() { return m_nTimeConsumeNano; }


private:
	struct timespec m_start_t;
	struct timespec m_end_t;
	unsigned long m_nTimeConsumeNano;
};
