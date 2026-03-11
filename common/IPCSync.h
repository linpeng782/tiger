//IPCsync.h : 进程同步类
#pragma once
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <pthread.h>

struct IPCMutexInfo
{
	pthread_mutexattr_t  attr;
	pthread_mutex_t mutex;
};

//互斥锁
class IPCMutex
{
public:
	IPCMutex()
	{
		m_pMutexInfo = nullptr;
		m_bAsMaster = false;
	}

	~IPCMutex()
	{
		
	}

	//bAsMaster为true的进程负责共享资源初始化和回收
inline void Init(bool bAsMaster=false)
{
	m_bAsMaster = bAsMaster;
	int fd = open("/tmp/mtx.ipc", O_RDWR | O_CREAT, (mode_t)0664);
	ftruncate(fd, sizeof(IPCMutexInfo));
	m_pMutexInfo = (IPCMutexInfo *)mmap(NULL, sizeof(IPCMutexInfo), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_LOCKED, fd, 0);
	close(fd);

	if (m_bAsMaster)
	{
		memset(m_pMutexInfo, 0, sizeof(IPCMutexInfo));
		pthread_mutexattr_init(&(m_pMutexInfo->attr));
		pthread_mutexattr_setpshared(&(m_pMutexInfo->attr), PTHREAD_PROCESS_SHARED);
		pthread_mutex_init(&(m_pMutexInfo->mutex), &(m_pMutexInfo->attr));
	}
}

inline	void Lock() 
{
	pthread_mutex_lock(&(m_pMutexInfo->mutex)); 
}

inline	void Unlock() 
{ 
	pthread_mutex_unlock(&(m_pMutexInfo->mutex));  
}

inline void Destroy()
{
	if (m_bAsMaster)
	{
		pthread_mutex_destroy(&(m_pMutexInfo->mutex));
	}

	munmap(m_pMutexInfo, sizeof(IPCMutexInfo));
	m_pMutexInfo = nullptr;
}

private:
	IPCMutexInfo* m_pMutexInfo;
	bool m_bAsMaster;
};

//读写锁(一写多读锁)
class IPCShareMutex
{
public:
	IPCShareMutex()
	{
		m_pRwlock = nullptr;
		m_bAsMaster = false;
	}

	~IPCShareMutex()
	{
		
	}

	//bAsMaster为true的进程负责共享资源初始化和回收
inline void Init(bool bAsMaster = false)
{
	m_bAsMaster = bAsMaster;

	int fd = open("/tmp/rw_mtx.ipc", O_RDWR | O_CREAT, (mode_t)0664);
	ftruncate(fd, sizeof(IPCMutexInfo));
	m_pRwlock = (pthread_rwlock_t *)mmap(NULL, sizeof(pthread_rwlock_t), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_LOCKED, fd, 0);
	close(fd);

	if (m_bAsMaster)
	{
		pthread_rwlockattr_t attr_pub;
		pthread_rwlockattr_init(&attr_pub);
		pthread_rwlockattr_setpshared(&attr_pub, PTHREAD_PROCESS_SHARED);
		pthread_rwlock_init(m_pRwlock, &attr_pub);
	}

}

inline	void WRLock() 
{ 
	pthread_rwlock_wrlock(m_pRwlock); 
}

inline	void RDLock() 
{ 
	pthread_rwlock_rdlock(m_pRwlock);
}

inline	void Unlock() 
{ 
	pthread_rwlock_unlock(m_pRwlock); 
}

inline void Destroy()
{
	if (m_bAsMaster)
	{
		pthread_rwlock_destroy(m_pRwlock);
	}
	
	munmap(m_pRwlock, sizeof(pthread_rwlock_t));
	m_pRwlock = nullptr;
}

private:
	pthread_rwlock_t* m_pRwlock;
	bool m_bAsMaster;
};