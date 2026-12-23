//
// Replaces vsnprintf with one that behaves like msvcrt's _vsnprintf, which
// osdep.h uses on Win32: too long output is not terminated and returns -1.
//

#ifndef MSVCRT_VSNPRINTF_H
#define MSVCRT_VSNPRINTF_H

// <cstdio> undefines vsnprintf, so it has to be included first.
#include <cstdio>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static inline int msvcrt_vsnprintf(char *s, size_t n, const char *format, va_list ap)
{
	char *tmp = NULL;
	int len = vasprintf(&tmp, format, ap);
	if (len < 0)
		return -1;
	memcpy(s, tmp, (size_t)len < n ? (size_t)len + 1 : n);
	free(tmp);
	return (size_t)len <= n ? len : -1;
}

#define vsnprintf msvcrt_vsnprintf

#endif
