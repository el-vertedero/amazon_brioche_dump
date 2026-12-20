// SPDX-License-Identifier: MediaTekProprietary
#pragma once

#include <assert.h>
#include <compiler.h>
#include <platform/debug.h>
#include <stdio.h>
#ifdef __ANDROID__
#include <cutils/log.h>
#endif

#define DEBUG 0

#if defined(DEBUG)
#define DEBUGLEVEL DEBUG
#else
#define DEBUGLEVEL 0
#endif

/* debug levels */
#define CRITICAL 0
#define ALWAYS 0
#define INFO 1
#define SPEW 2

#if __ANDROID__
#define dprintf(level, x...) do { if ((level) <= DEBUGLEVEL) { ALOGE(x); } } while (0)
#else
#define dprintf(level, x...) do { \
	if ((level) <= DEBUGLEVEL) { \
        	int __ret = 0; \
		__ret = fprintf(stderr, x); \
		if (__ret < 0) \
			(void) printf("ERROR fprintf %s %d\n", __func__, __LINE__); \
	} \
} while (0)
#endif
