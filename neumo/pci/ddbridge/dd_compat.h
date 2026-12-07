#include <linux/version.h>

#if (KERNEL_VERSION(3, 8, 0) <= LINUX_VERSION_CODE)
#define __devexit
#define __devinit
#define __devinitconst
#endif

#ifndef __has_attribute
#define __has_attribute(x) 0
#endif

#ifndef fallthrough
#if __has_attribute(__fallthrough__)
# define fallthrough                    __attribute__((__fallthrough__))
#else
# define fallthrough                    do {} while (0)  /* fallthrough */
#endif
#endif


/* as in dddvb include/dd_compat.h: RHEL 9+ backports the 6.2 const struct device * class callbacks
 * and the 6.4 single-argument class_create() into its 5.14 base */
#if defined(RHEL_RELEASE_CODE) && defined(RHEL_RELEASE_VERSION)
#if (RHEL_RELEASE_CODE >= RHEL_RELEASE_VERSION(9, 0))
#define DDDVB_HAS_CONST_DEVICE_CB 1
#define DDDVB_HAS_CLASS_CREATE_V2 1
#endif
#endif
#if !defined(DDDVB_HAS_CONST_DEVICE_CB) && (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 2, 0))
#define DDDVB_HAS_CONST_DEVICE_CB 1
#endif
#if !defined(DDDVB_HAS_CLASS_CREATE_V2) && (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 4, 0))
#define DDDVB_HAS_CLASS_CREATE_V2 1
#endif

/* The neumo API has no ATSC 3.0 and no ISDB-S3: dddvb's SYS_ATSC3 and SYS_ISDBS3 follow SYS_DVBC2,
 * where the neumo API has SYS_DVBS2X and SYS_DCII. Their code is left out unless DD_ATSC3_ISDBS3 is set
 * (with an API that has both). */

#ifndef DVB_DEVICE_CI
#define DVB_DEVICE_CI 0
#endif
#ifndef DVB_DEVICE_NS
#define DVB_DEVICE_NS 6
#endif
#ifndef DVB_DEVICE_NSD
#define DVB_DEVICE_NSD 7
#endif
#ifndef DVB_DEVICE_MOD
#define DVB_DEVICE_MOD 8
#endif
