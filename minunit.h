/* file: minunit.h */
#ifndef MINUNIT_H
#define MINUNIT_H

#include <stdio.h>

#define MU_TEST(method_name) static void method_name(void)
#define MU_TEST_SUITE(suite_name) static void suite_name(void)

#define MU_RUN_TEST(test) do {     test();     tests_run++; } while (0)

#define MU_RUN_SUITE(suite) do {     suite(); } while (0)

#define mu_assert(test, message) do {     if (!(test)) {         printf("FALHA: %s\n", message);         tests_failed++;         return;     } } while (0)

#define MU_REPORT() do {     printf("\n--- RELATORIO DE TESTES ---\n");     printf("Testes executados: %d\n", tests_run);     printf("Falhas: %d\n", tests_failed); } while (0)

#define MU_EXIT_CODE (tests_failed != 0)

static int tests_run = 0;
static int tests_failed = 0;

#endif
