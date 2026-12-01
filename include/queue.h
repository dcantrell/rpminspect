/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef _QUEUE_H
#define _QUEUE_H

/* For systems that need the queue.h from glibc */
#ifdef _COMPAT_QUEUE
#include "compat/queue.h"
#else
#include <sys/queue.h>
#endif

#endif

#ifdef __cplusplus
}
#endif

/*
 * Local Variables:
 * mode: c
 * c-file-style: "python"
 * c-basic-offset: 4
 * indent-tabs-mode: nil
 * End:
 */
/* vim: set ts=4 sw=4 sts=4 et cindent: */
