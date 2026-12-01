/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdio.h>
#include <stdlib.h>

int some_function(void) {
    return 47;
}

int main(void) {
    char *s = "Hello, world.";
    printf("%s\n", s);
    return EXIT_SUCCESS;
}

/*
 * Local Variables:
 * mode: c
 * c-file-style: "ellemtel"
 * c-basic-offset: 4
 * indent-tabs-mode: nil
 * End:
 */
/* vim: set ts=4 sw=4 sts=4 et cindent: */
