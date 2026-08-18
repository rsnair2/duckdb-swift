/* expat_config.h — hand-authored for the duckdb-swift static excel link.
   Tuned for macOS/clang: uses arc4random_buf for entropy (no Linux getrandom),
   XML_GE/XML_DTD/XML_NS enabled to match upstream defaults. */
#ifndef EXPAT_CONFIG_H
#define EXPAT_CONFIG_H 1

#define BYTEORDER 1234

/* macOS provides arc4random_buf; it does NOT provide the Linux getrandom(2)
   syscall, so leave HAVE_GETRANDOM / HAVE_SYSCALL_GETRANDOM undefined. */
#define HAVE_ARC4RANDOM_BUF 1
/* #undef HAVE_ARC4RANDOM */
/* #undef HAVE_GETRANDOM */
/* #undef HAVE_SYSCALL_GETRANDOM */

#define HAVE_DLFCN_H 1
#define HAVE_FCNTL_H 1
#define HAVE_GETPAGESIZE 1
#define HAVE_INTTYPES_H 1
#define HAVE_MMAP 1
#define HAVE_STDINT_H 1
#define HAVE_STDIO_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRINGS_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1

#define PACKAGE "expat"
#define PACKAGE_NAME "expat"
#define PACKAGE_STRING "expat 2.6.4"
#define PACKAGE_TARNAME "expat"
#define PACKAGE_VERSION "2.6.4"
#define PACKAGE_BUGREPORT "https://github.com/libexpat/libexpat/issues"
#define PACKAGE_URL ""
#define VERSION "2.6.4"
#define STDC_HEADERS 1

#define XML_CONTEXT_BYTES 1024
#define XML_DEV_URANDOM 1
#define XML_DTD 1
#define XML_GE 1
#define XML_NS 1

#endif /* ndef EXPAT_CONFIG_H */
