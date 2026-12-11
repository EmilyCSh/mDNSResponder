// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Emily <info@emy.sh>

// The DNS-SD client library as a single translation unit, for embedding in a C library.
// Built by the "embed" target of mDNSPosix/Makefile, which renames every symbol listed in
// dnssd_embed_syms.h to a hidden __-prefixed name; the public names become weak aliases.

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#ifndef DNSSD_EMBED
#define DNSSD_EMBED 1
#endif
#include <stdlib.h>
#include <syslog.h>

#ifndef DNSSD_CLIENT_TIMEOUT
#define DNSSD_CLIENT_TIMEOUT 5
#endif

// A C library must not log on behalf of the application, nor let the
// environment redirect setuid programs to another daemon socket.
#define syslog(...) ((void)0)
#define getenv(name) secure_getenv(name)

#include "dnssd_embed_compat.h"
#include "dnssd_clientstub.c"
#include "dnssd_ipc.c"
#include "dnssd_clientlib.c"

DNSSD_EXPORT const char * DNSSD_API
DNSServiceErrorCodeToString(DNSServiceErrorType error_code);

const char * DNSSD_API
DNSServiceErrorCodeToString(DNSServiceErrorType error_code)
{
	switch (error_code) {
	case kDNSServiceErr_NoError:                   return "NoError";
	case kDNSServiceErr_Unknown:                   return "Unknown";
	case kDNSServiceErr_NoSuchName:                return "NoSuchName";
	case kDNSServiceErr_NoMemory:                  return "NoMemory";
	case kDNSServiceErr_BadParam:                  return "BadParam";
	case kDNSServiceErr_BadReference:              return "BadReference";
	case kDNSServiceErr_BadState:                  return "BadState";
	case kDNSServiceErr_BadFlags:                  return "BadFlags";
	case kDNSServiceErr_Unsupported:               return "Unsupported";
	case kDNSServiceErr_NotInitialized:            return "NotInitialized";
	case kDNSServiceErr_AlreadyRegistered:         return "AlreadyRegistered";
	case kDNSServiceErr_NameConflict:              return "NameConflict";
	case kDNSServiceErr_Invalid:                   return "Invalid";
	case kDNSServiceErr_Firewall:                  return "Firewall";
	case kDNSServiceErr_Incompatible:              return "Incompatible";
	case kDNSServiceErr_BadInterfaceIndex:         return "BadInterfaceIndex";
	case kDNSServiceErr_Refused:                   return "Refused";
	case kDNSServiceErr_NoSuchRecord:              return "NoSuchRecord";
	case kDNSServiceErr_NoAuth:                    return "NoAuth";
	case kDNSServiceErr_NoSuchKey:                 return "NoSuchKey";
	case kDNSServiceErr_NATTraversal:              return "NATTraversal";
	case kDNSServiceErr_DoubleNAT:                 return "DoubleNAT";
	case kDNSServiceErr_BadTime:                   return "BadTime";
	case kDNSServiceErr_BadSig:                    return "BadSig";
	case kDNSServiceErr_BadKey:                    return "BadKey";
	case kDNSServiceErr_Transient:                 return "Transient";
	case kDNSServiceErr_ServiceNotRunning:         return "ServiceNotRunning";
	case kDNSServiceErr_NATPortMappingUnsupported: return "NATPortMappingUnsupported";
	case kDNSServiceErr_NATPortMappingDisabled:    return "NATPortMappingDisabled";
	case kDNSServiceErr_NoRouter:                  return "NoRouter";
	case kDNSServiceErr_PollingMode:               return "PollingMode";
	case kDNSServiceErr_Timeout:                   return "Timeout";
	case kDNSServiceErr_DefunctConnection:         return "DefunctConnection";
	case kDNSServiceErr_PolicyDenied:              return "PolicyDenied";
	case kDNSServiceErr_NotPermitted:              return "NotPermitted";
	case kDNSServiceErr_StaleData:                 return "StaleData";
	default:                                       return "<INVALID ERROR CODE>";
	}
}

#define DNSSD_EMBED_SYM(n) extern __typeof(__##n) dnssd_embed_alias_##n __asm__(#n) \
    __attribute__((__weak__, __alias__("__" #n), __visibility__("default")));
#include "dnssd_embed_syms.h"
