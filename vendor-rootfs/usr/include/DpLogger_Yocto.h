// SPDX-License-Identifier: MediaTekProprietary
#ifndef __DP_LOGGER_YOCTO_H__
#define __DP_LOGGER_YOCTO_H__

#include <platform/debug.h>
#include <stdio.h>
#include <inttypes.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>

#define MDP_LOG_TAG "[MDP]"
#define MDP_PQ_LOG_TAG "[MDP][PQ]"

#define LOG_LEVEL_E 0
#define LOG_LEVEL_W 1
#define LOG_LEVEL_I 2
#define LOG_LEVEL_D 3

//extern int mdp_dp_log_level;

static inline long long log_time()
{
	struct timespec t;
	t.tv_sec = t.tv_nsec = 0;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return (long long)(t.tv_sec)*1000000000LL + t.tv_nsec;
}

static inline int log_tid()
{
	int data;
	return syscall(SYS_gettid);
}

#define log_ns2s(v)   (v/1000000000.0)

#define MDP_Printf_DP(level, format, arg...) \
do { \
	int __ret = 0; \
	__ret = fprintf(stderr,"%s"" %s, %d\n" format, MDP_LOG_TAG, __FUNCTION__, __LINE__, ##arg);  \
	if (__ret < 0) \
		(void) printf("%s %d\n", __func__, __LINE__); \
} while (0)

#define MDP_PQ_Printf_DP(level, format, arg...) \
do { \
	int __ret = 0; \
	__ret = fprintf(stderr,"[%.6f][%d]%s"" %s, %d\n" format, log_ns2s(log_time()), log_tid(), MDP_PQ_LOG_TAG, __FUNCTION__, __LINE__, ##arg);  \
	if (__ret < 0) \
		(void) printf("%s %d\n", __func__, __LINE__); \
} while (0)

#define MDP_LOGE(format, arg...) MDP_Printf_DP(LOG_LEVEL_E, format, ##arg)
#define MDP_LOGW(format, arg...) //MDP_Printf_DP(LOG_LEVEL_W, format, ##arg)
#define MDP_LOGI(format, arg...) //MDP_Printf_DP(LOG_LEVEL_I, format, ##arg)
#define MDP_LOGD(format, arg...) //MDP_Printf_DP(LOG_LEVEL_D, format, ##arg)

#define MDP_PQ_LOGE(format, arg...) MDP_PQ_Printf_DP(LOG_LEVEL_E, format, ##arg)
#define MDP_PQ_LOGW(format, arg...) MDP_PQ_Printf_DP(LOG_LEVEL_W, format, ##arg)
#define MDP_PQ_LOGI(format, arg...) MDP_PQ_Printf_DP(LOG_LEVEL_I, format, ##arg)
#define MDP_PQ_LOGD(format, arg...) MDP_PQ_Printf_DP(LOG_LEVEL_D, format, ##arg)


#define DPLOGE MDP_LOGE
#define DPLOGW MDP_LOGW
#define DPLOGI MDP_LOGI
#define DPLOGD MDP_LOGD

#define ALOGD  DPLOGD
#define ALOGE  DPLOGW
#define ALOGI  DPLOGI

#define PQ_LOGD(format, arg...) //MDP_PQ_LOGD(format"\n", ##arg)
#define PQ_LOGE(format, arg...) MDP_PQ_LOGE(format"\n", ##arg)
#define PQ_LOGI(format, arg...) //MDP_PQ_LOGI(format"\n", ##arg)

#endif  // __DP_LOGGER_YOCTO_H__
