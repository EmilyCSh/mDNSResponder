// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Emily <info@emy.sh>

#ifndef DNSSD_EMBED_COMPAT_H
#define DNSSD_EMBED_COMPAT_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define mdns_malloc malloc
#define mdns_calloc calloc
#define mdns_strdup strdup
#define mdns_free(ptr) \
	do { \
		if ((ptr) != NULL) { \
			free(ptr); \
			(ptr) = NULL; \
		} \
	} while (0)

#define MDNS_UUID_SIZE 16

#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#define MDNS_STATIC_ARRAY_PARAM static
#else
#define MDNS_STATIC_ARRAY_PARAM
#endif

#define mdns_require_quiet(cond, label) \
	do { \
		if (!(cond)) { \
			goto label; \
		} \
	} while (0)

#define mdns_assign(dst, val) \
	do { \
		if ((dst) != NULL) { \
			*(dst) = (val); \
		} \
	} while (0)

#define DNSSD_EMBED_STR_(x) #x
#define DNSSD_EMBED_STR(x) DNSSD_EMBED_STR_(x)

#ifdef mDNSResponderVersion
#define MDNSRESPONDER_SCCS_VERSION_STRING(name) "@(#) " #name " " DNSSD_EMBED_STR(mDNSResponderVersion)
#else
#define MDNSRESPONDER_SCCS_VERSION_STRING(name) "@(#) " #name
#endif

#endif
