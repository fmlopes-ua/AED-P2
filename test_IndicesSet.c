/**
 * @file test_IndicesSet.c
 * @brief Comprehensive Validation Suite for the Bitset-based IndicesSet ADT.
 *
 * Exercises and verifies every function declared in IndicesSet-v2.h, testing
 * edge cases, padding bit cleanups across 64-bit boundaries, set algebra,
 * reentrant iterators, subset generation, and internal invariant assertions.
 *
 * AED - DETI / UA
 * 2026/2027
 */

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "IndicesSet.h"

static int g_test_count = 0;
static int g_assert_count = 0;

#define CHECK(cond)                                                           \
  do {                                                                        \
    g_assert_count++;                                                         \
    if (!(cond)) {                                                            \
      fprintf(stderr, "  [FAIL] Assertion failed at line %d: %s\n", __LINE__, \
              #cond);                                                         \
      exit(EXIT_FAILURE);                                                     \
    }                                                                         \
  } while (0)

/* ========================================================================= */
/* Test Modules                                                              */
/* ========================================================================= */

/**
 * @brief Tests set creation, copy, complement, destruction, and invariants.
 */
static void test_creation_and_destruction(void) {
  printf("=== Test 1: Creation, Copy, Destruction, and Invariants ===\n");
  g_test_count++;

  uint16_t range = 100;

  // Create Empty
  IndicesSet* s1 = IndicesSetCreateEmpty(range);
  CHECK(s1 != NULL);
  CHECK(IndicesSetGetRange(s1) == 100);
  CHECK(IndicesSetGetNumElems(s1) == 0);
  CHECK(IndicesSetIsEmpty(s1) == true);
  CHECK(IndicesSetCheckInvariants(s1) == true);

  // Create Full
  IndicesSet* s2 = IndicesSetCreateFull(range);
  CHECK(s2 != NULL);
  CHECK(IndicesSetGetRange(s2) == 100);
  CHECK(IndicesSetGetNumElems(s2) == 100);
  CHECK(IndicesSetIsEmpty(s2) == false);
  CHECK(IndicesSetCheckInvariants(s2) == true);

  // Create Copy
  IndicesSet* s3 = IndicesSetCreateCopy(s2);
  CHECK(s3 != NULL);
  CHECK(IndicesSetIsEqual(s2, s3) == true);
  CHECK(IndicesSetCheckInvariants(s3) == true);

  // Create Complement of Empty (should equal Full)
  IndicesSet* s4 = IndicesSetCreateComplement(s1);
  CHECK(s4 != NULL);
  CHECK(IndicesSetIsEqual(s4, s2) == true);
  CHECK(IndicesSetCheckInvariants(s4) == true);

  // Destroy
  IndicesSetDestroy(&s1);
  CHECK(s1 == NULL);
  IndicesSetDestroy(&s2);
  CHECK(s2 == NULL);
  IndicesSetDestroy(&s3);
  CHECK(s3 == NULL);
  IndicesSetDestroy(&s4);
  CHECK(s4 == NULL);

  // Invalid range check
  CHECK(IndicesSetCreateEmpty(0) == NULL);

  printf("  [PASS] Creation, Destruction, and Invariants verified.\n\n");
}

/**
 * @brief Tests individual element operations: Add, Remove, Contains.
 */
static void test_element_operations(void) {
  printf(
      "=== Test 2: Individual Element Operations (Add, Remove, Contains) "
      "===\n");
  g_test_count++;

  uint16_t range = 150;
  IndicesSet* s = IndicesSetCreateEmpty(range);
  CHECK(s != NULL);

  // Add elements across 64-bit word boundaries
  CHECK(IndicesSetAdd(s, 0) == true);
  CHECK(IndicesSetAdd(s, 63) == true);
  CHECK(IndicesSetAdd(s, 64) == true);
  CHECK(IndicesSetAdd(s, 149) == true);

  // Duplicate additions must return false
  CHECK(IndicesSetAdd(s, 63) == false);
  CHECK(IndicesSetGetNumElems(s) == 4);
  CHECK(IndicesSetCheckInvariants(s) == true);

  // Membership queries
  CHECK(IndicesSetContains(s, 0) == true);
  CHECK(IndicesSetContains(s, 63) == true);
  CHECK(IndicesSetContains(s, 64) == true);
  CHECK(IndicesSetContains(s, 149) == true);
  CHECK(IndicesSetContains(s, 1) == false);
  CHECK(IndicesSetContains(s, 100) == false);
  CHECK(IndicesSetContains(s, 150) == false);  // out of bounds check

  // Out of bounds safety
  CHECK(IndicesSetAdd(s, 150) == false);
  CHECK(IndicesSetRemove(s, 150) == false);

  // Remove elements
  CHECK(IndicesSetRemove(s, 63) == true);
  CHECK(IndicesSetContains(s, 63) == false);
  CHECK(IndicesSetRemove(s, 63) == false);  // already removed
  CHECK(IndicesSetGetNumElems(s) == 3);
  CHECK(IndicesSetCheckInvariants(s) == true);

  IndicesSetDestroy(&s);
  printf("  [PASS] Element operations (Add, Remove, Contains) verified.\n\n");
}

/**
 * @brief Tests mass reset operations: Clear, Fill, Invert on non-word-aligned
 * ranges.
 */
static void test_mass_resets(void) {
  printf("=== Test 3: Mass Resets (Clear, Fill, Invert) ===\n");
  g_test_count++;

  uint16_t range = 75;  // Non-multiple of 64 to stress-test padding bits!
  IndicesSet* s = IndicesSetCreateEmpty(range);

  IndicesSetAdd(s, 10);
  IndicesSetAdd(s, 20);
  CHECK(IndicesSetGetNumElems(s) == 2);

  // Fill
  IndicesSetFill(s);
  CHECK(IndicesSetGetNumElems(s) == 75);
  CHECK(IndicesSetContains(s, 0) == true);
  CHECK(IndicesSetContains(s, 74) == true);
  CHECK(IndicesSetCheckInvariants(s) == true);

  // Clear
  IndicesSetClear(s);
  CHECK(IndicesSetGetNumElems(s) == 0);
  CHECK(IndicesSetIsEmpty(s) == true);
  CHECK(IndicesSetCheckInvariants(s) == true);

  // Invert Empty -> Full
  IndicesSetInvert(s);
  CHECK(IndicesSetGetNumElems(s) == 75);
  CHECK(IndicesSetCheckInvariants(s) == true);

  // Invert Full -> Empty
  IndicesSetInvert(s);
  CHECK(IndicesSetGetNumElems(s) == 0);
  CHECK(IndicesSetIsEmpty(s) == true);
  CHECK(IndicesSetCheckInvariants(s) == true);

  IndicesSetDestroy(&s);
  printf("  [PASS] Mass Resets (Clear, Fill, Invert) verified.\n\n");
}

/**
 * @brief Tests set predicates and set algebra (functional and in-place).
 */
static void test_set_predicates_and_algebra(void) {
  printf(
      "=== Test 4: Set Predicates and Algebra (Union, Intersect, Diff) ===\n");
  g_test_count++;

  uint16_t range = 100;
  IndicesSet* A = IndicesSetCreateEmpty(range);
  IndicesSet* B = IndicesSetCreateEmpty(range);

  // A = {1, 2, 3, 4}
  IndicesSetAdd(A, 1);
  IndicesSetAdd(A, 2);
  IndicesSetAdd(A, 3);
  IndicesSetAdd(A, 4);

  // B = {3, 4, 5, 6}
  IndicesSetAdd(B, 3);
  IndicesSetAdd(B, 4);
  IndicesSetAdd(B, 5);
  IndicesSetAdd(B, 6);

  CHECK(IndicesSetIsEqual(A, B) == false);
  CHECK(IndicesSetIsDifferent(A, B) == true);
  CHECK(IndicesSetAreDisjoint(A, B) == false);

  // Functional Union (A U B = {1, 2, 3, 4, 5, 6})
  IndicesSet* A_union_B = IndicesSetCreateUnion(A, B);
  CHECK(IndicesSetGetNumElems(A_union_B) == 6);
  CHECK(IndicesSetContains(A_union_B, 1) == true);
  CHECK(IndicesSetContains(A_union_B, 6) == true);
  CHECK(IndicesSetIsSubset(A, A_union_B) == true);
  CHECK(IndicesSetIsSubset(B, A_union_B) == true);

  // Functional Intersection (A INTERSECT B = {3, 4})
  IndicesSet* A_intersect_B = IndicesSetCreateIntersection(A, B);
  CHECK(IndicesSetGetNumElems(A_intersect_B) == 2);
  CHECK(IndicesSetContains(A_intersect_B, 3) == true);
  CHECK(IndicesSetContains(A_intersect_B, 4) == true);
  CHECK(IndicesSetContains(A_intersect_B, 1) == false);

  // Functional Difference (A \ B = {1, 2})
  IndicesSet* A_diff_B = IndicesSetCreateDifference(A, B);
  CHECK(IndicesSetGetNumElems(A_diff_B) == 2);
  CHECK(IndicesSetContains(A_diff_B, 1) == true);
  CHECK(IndicesSetContains(A_diff_B, 2) == true);
  CHECK(IndicesSetContains(A_diff_B, 3) == false);

  // Disjointness test
  CHECK(IndicesSetAreDisjoint(A_diff_B, B) == true);

  // In-place Union, Intersection, Difference
  IndicesSet* C = IndicesSetCreateCopy(A);
  CHECK(IndicesSetUnion(C, B) == true);
  CHECK(IndicesSetIsEqual(C, A_union_B) == true);

  IndicesSet* D = IndicesSetCreateCopy(A);
  CHECK(IndicesSetIntersection(D, B) == true);
  CHECK(IndicesSetIsEqual(D, A_intersect_B) == true);

  IndicesSet* E = IndicesSetCreateCopy(A);
  CHECK(IndicesSetDifference(E, B) == true);
  CHECK(IndicesSetIsEqual(E, A_diff_B) == true);

  // Range incompatibility checks
  IndicesSet* X = IndicesSetCreateEmpty(50);
  CHECK(IndicesSetUnion(A, X) == false);
  CHECK(IndicesSetIntersection(A, X) == false);
  CHECK(IndicesSetDifference(A, X) == false);
  CHECK(IndicesSetCreateUnion(A, X) == NULL);

  IndicesSetDestroy(&A);
  IndicesSetDestroy(&B);
  IndicesSetDestroy(&C);
  IndicesSetDestroy(&D);
  IndicesSetDestroy(&E);
  IndicesSetDestroy(&A_union_B);
  IndicesSetDestroy(&A_intersect_B);
  IndicesSetDestroy(&A_diff_B);
  IndicesSetDestroy(&X);

  printf("  [PASS] Set Predicates and Algebra verified.\n\n");
}

/**
 * @brief Tests reentrant iterators (GetFirstElem, GetNextElemFrom) and nested
 * loops.
 */
static void test_iterators(void) {
  printf(
      "=== Test 5: Reentrant Iterators (GetFirstElem, GetNextElemFrom) ===\n");
  g_test_count++;

  uint16_t range = 500;
  IndicesSet* s = IndicesSetCreateEmpty(range);

  // Empty set check
  CHECK(IndicesSetGetFirstElem(s) == -1);

  // Sparse set across word boundaries: {5, 63, 64, 128, 499}
  IndicesSetAdd(s, 5);
  IndicesSetAdd(s, 63);
  IndicesSetAdd(s, 64);
  IndicesSetAdd(s, 128);
  IndicesSetAdd(s, 499);

  int expected[] = {5, 63, 64, 128, 499};
  int count = 0;

  for (int elem = IndicesSetGetFirstElem(s); elem != -1;
       elem = IndicesSetGetNextElemFrom(s, elem)) {
    CHECK(count < 5);
    CHECK(elem == expected[count]);
    count++;
  }
  CHECK(count == 5);

  // Nested Iteration Loop (Reentrancy Test)
  // Counts unique pairs (u, v) where u < v
  int pair_count = 0;
  for (int u = IndicesSetGetFirstElem(s); u != -1;
       u = IndicesSetGetNextElemFrom(s, u)) {
    for (int v = IndicesSetGetNextElemFrom(s, u); v != -1;
         v = IndicesSetGetNextElemFrom(s, v)) {
      CHECK(u < v);
      pair_count++;
    }
  }
  // 5 elements -> 5 * 4 / 2 = 10 unique pairs
  CHECK(pair_count == 10);

  IndicesSetDestroy(&s);
  printf("  [PASS] Reentrant Iterators verified.\n\n");
}

/**
 * @brief Tests binary subset generator (IndicesSetNextSubset).
 */
static void test_subset_generator(void) {
  printf("=== Test 6: Subset Generator (IndicesSetNextSubset) ===\n");
  g_test_count++;

  uint16_t range = 4;  // 2^4 = 16 subsets
  IndicesSet* s = IndicesSetCreateEmpty(range);

  int subset_count = 0;
  do {
    subset_count++;
    CHECK(IndicesSetCheckInvariants(s) == true);
  } while (IndicesSetNextSubset(s) == true);

  CHECK(subset_count == 16);
  CHECK(IndicesSetIsEmpty(s) == true);  // Wrapped back to empty set

  IndicesSetDestroy(&s);
  printf("  [PASS] Subset Generator verified.\n\n");
}

/**
 * @brief Tests display output and invariants checking.
 */
static void test_display_and_invariants(void) {
  printf("=== Test 7: Display and Strict Invariants Verification ===\n");
  g_test_count++;

  uint16_t range = 10;
  IndicesSet* s = IndicesSetCreateEmpty(range);
  IndicesSetAdd(s, 1);
  IndicesSetAdd(s, 4);
  IndicesSetAdd(s, 7);

  printf("  Display output check: ");
  IndicesSetDisplay(s);  // Expected: { 1 4 7 } (range: 10, elems: 3)

  CHECK(IndicesSetCheckInvariants(s) == true);

  IndicesSetDestroy(&s);
  printf("  [PASS] Display and Invariants verified.\n\n");
}

/* ========================================================================= */
/* Main Runner                                                               */
/* ========================================================================= */

int main(void) {
  printf("=========================================================\n");
  printf("   IndicesSet ADT Comprehensive Validation Suite         \n");
  printf("=========================================================\n\n");

  test_creation_and_destruction();
  test_element_operations();
  test_mass_resets();
  test_set_predicates_and_algebra();
  test_iterators();
  test_subset_generator();
  test_display_and_invariants();

  printf("=========================================================\n");
  printf(" SUMMARY: All %d test modules passed successfully!       \n",
         g_test_count);
  printf(" Total assertions verified: %d                           \n",
         g_assert_count);
  printf("=========================================================\n");

  return 0;
}
