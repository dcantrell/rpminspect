/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <CUnit/Basic.h>
#include "rpminspect.h"
#include "test-main.h"

void test_process_inspection_flag_exclude_security(void) {
    uint64_t selected = ~0;

    /* inspections with security checks can be disabled */
    RI_ASSERT_TRUE(has_security_checks("virus"));
    RI_ASSERT_TRUE(process_inspection_flag("virus", true, &selected));
    RI_ASSERT_FALSE((selected & INSPECT_VIRUS) != 0);
    RI_ASSERT_TRUE((selected & INSPECT_LICENSE) != 0);
}

void test_process_inspection_flag_exclude(void) {
    uint64_t selected = ~0;

    RI_ASSERT_FALSE(has_security_checks("license"));
    RI_ASSERT_TRUE(process_inspection_flag("license", true, &selected));
    RI_ASSERT_FALSE((selected & INSPECT_LICENSE) != 0);
    RI_ASSERT_TRUE((selected & INSPECT_VIRUS) != 0);
}

void test_process_inspection_flag_include(void) {
    uint64_t selected = 0;

    RI_ASSERT_TRUE(process_inspection_flag("virus", false, &selected));
    RI_ASSERT_TRUE((selected & INSPECT_VIRUS) != 0);
    RI_ASSERT_FALSE((selected & INSPECT_LICENSE) != 0);
}

void test_process_inspection_flag_all(void) {
    uint64_t selected = 0;

    RI_ASSERT_TRUE(process_inspection_flag("ALL", false, &selected));
    RI_ASSERT_TRUE(selected == (uint64_t) ~0);
    RI_ASSERT_TRUE(process_inspection_flag("ALL", true, &selected));
    RI_ASSERT_TRUE(selected == 0);
}

void test_process_inspection_flag_unknown(void) {
    uint64_t selected = 0;

    RI_ASSERT_FALSE(process_inspection_flag("notaninspection", true, &selected));
    RI_ASSERT_TRUE(selected == 0);
}

CU_pSuite get_suite(void) {
    CU_pSuite pSuite = NULL;

    /* add a suite to the registry */
    pSuite = CU_add_suite("flags", NULL, NULL);
    if (pSuite == NULL) {
        return NULL;
    }

    /* add tests to the suite */
    if (CU_add_test(pSuite, "test process_inspection_flag() exclude security inspection", test_process_inspection_flag_exclude_security) == NULL) {
        return NULL;
    }

    if (CU_add_test(pSuite, "test process_inspection_flag() exclude", test_process_inspection_flag_exclude) == NULL) {
        return NULL;
    }

    if (CU_add_test(pSuite, "test process_inspection_flag() include", test_process_inspection_flag_include) == NULL) {
        return NULL;
    }

    if (CU_add_test(pSuite, "test process_inspection_flag() ALL", test_process_inspection_flag_all) == NULL) {
        return NULL;
    }

    if (CU_add_test(pSuite, "test process_inspection_flag() unknown inspection", test_process_inspection_flag_unknown) == NULL) {
        return NULL;
    }

    return pSuite;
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
