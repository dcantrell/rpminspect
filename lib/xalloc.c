/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */

#include <stdlib.h>
#include <assert.h>

/* Always 0-initialized, unless the compiler disagrees. */
void *xcalloc(size_t n, size_t s)
{
    void *ret = NULL;

    ret = calloc(n, s);
    assert(ret != NULL);
    return ret;
}

void *xalloc(size_t s)
{
    return xcalloc(1, s);
}

/* Note that xrealloc(NULL, ...) works the way you'd want. */
void *xrealloc(void *p, size_t s)
{
    void *ret;

    if (p == NULL) {
        return xalloc(s);
    }

    ret = realloc(p, s);
    assert(ret);
    return ret;
}

#ifdef _HAVE_REALLOCARRAY
void *xreallocarray(void *p, size_t n, size_t s)
{
    void *ret;

    if (p == NULL) {
        return xcalloc(n, s);
    }

    ret = reallocarray(p, n, s);
    assert(ret);
    return ret;
}
#endif

/*
 * Local Variables:
 * mode: c
 * c-file-style: "ellemtel"
 * c-basic-offset: 4
 * indent-tabs-mode: nil
 * End:
 */
/* vim: set ts=4 sw=4 sts=4 et cindent: */
