// SPDX-License-Identifier: Apache-2.0

// The DNS-SD client library as a single translation unit, for embedding in a C library.
// Built by the "embed" target of mDNSPosix/Makefile, which renames every symbol listed in
// dnssd_embed_syms.h to a hidden __-prefixed name; the public names become weak aliases.

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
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

#include "dnssd_clientstub.c"
#include "dnssd_ipc.c"
#include "dnssd_clientlib.c"
#include "dnssd_errstring.c"

#define DNSSD_EMBED_SYM(n) extern __typeof(__##n) dnssd_embed_alias_##n __asm__(#n) \
    __attribute__((__weak__, __alias__("__" #n), __visibility__("default")));
#include "dnssd_embed_syms.h"
