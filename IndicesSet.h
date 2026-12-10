/**
 * @file IndicesSet-v2.h
 * @brief Abstract Data Type (ADT) for an efficient Bitset-based set of indices in range [0, range - 1].
 *
 * This module manages sets of non-negative integer indices bounded by a fixed range [0, range - 1].
 * It is implemented using an internal 64-bit word array (bitset), offering O(1) membership checks,
 * bitwise set operations (union, intersection, difference), fast in-place resets, reentrant iterators,
 * and binary subset generation for exhaustive search algorithms.
 *
 * This module is part of the programming project for the course
 * Algoritmos e Estruturas de Dados (AED), DETI / UA.
 *
 * @author AED Team <jmadeira@ua.pt, jmr@ua.pt>
 * @date 2026/2027
 */

#ifndef IndicesSet_H
#define IndicesSet_H

#include <inttypes.h>
#include <stdbool.h>

/**
 * @brief Opaque structure representing a set of indices in range [0, range - 1].
 */
typedef struct _IndicesSet IndicesSet;

/* ========================================================================= */
/* Creation and Destruction                                                  */
/* ========================================================================= */

/**
 * @brief Creates a new empty set of indices for a given range [0, range - 1].
 *
 * @param range Maximum boundary size of the set (elements are 0..range-1).
 * @return Pointer to the newly allocated IndicesSet, or NULL on allocation failure.
 */
IndicesSet* IndicesSetCreateEmpty(uint16_t range);

/**
 * @brief Creates a new full set of indices (all elements 0..range-1 active).
 *
 * @param range Maximum boundary size of the set (elements are 0..range-1).
 * @return Pointer to the newly allocated IndicesSet, or NULL on allocation failure.
 */
IndicesSet* IndicesSetCreateFull(uint16_t range);

/**
 * @brief Creates a new set that is the complement of set p.
 *
 * @param p Pointer to the source IndicesSet.
 * @return Pointer to the new complement IndicesSet, or NULL if p is NULL or on allocation failure.
 */
IndicesSet* IndicesSetCreateComplement(const IndicesSet* p);

/**
 * @brief Creates an exact deep copy of set p.
 *
 * @param p Pointer to the source IndicesSet.
 * @return Pointer to the newly duplicated IndicesSet, or NULL if p is NULL or on allocation failure.
 */
IndicesSet* IndicesSetCreateCopy(const IndicesSet* p);

/**
 * @brief Destroys the set pointed to by *pp and frees all associated memory.
 *
 * Sets *pp to NULL after deallocation to prevent dangling pointers.
 *
 * @param pp Address of the pointer to the IndicesSet to be destroyed.
 */
void IndicesSetDestroy(IndicesSet** pp);

/* Non-destructive functional-style set creation */

/**
 * @brief Creates a new set containing the union of p1 and p2 (p1 U p2).
 *
 * @param p1 Pointer to the first set.
 * @param p2 Pointer to the second set.
 * @return Pointer to the newly allocated union set, or NULL if sets have incompatible ranges or on allocation failure.
 */
IndicesSet* IndicesSetCreateUnion(const IndicesSet* p1, const IndicesSet* p2);

/**
 * @brief Creates a new set containing the intersection of p1 and p2 (p1 INTERSECT p2).
 *
 * @param p1 Pointer to the first set.
 * @param p2 Pointer to the second set.
 * @return Pointer to the newly allocated intersection set, or NULL if sets have incompatible ranges or on allocation failure.
 */
IndicesSet* IndicesSetCreateIntersection(const IndicesSet* p1, const IndicesSet* p2);

/**
 * @brief Creates a new set containing the difference of p1 and p2 (p1 \\ p2).
 *
 * @param p1 Pointer to the first set.
 * @param p2 Pointer to the second set.
 * @return Pointer to the newly allocated difference set, or NULL if sets have incompatible ranges or on allocation failure.
 */
IndicesSet* IndicesSetCreateDifference(const IndicesSet* p1, const IndicesSet* p2);

/* ========================================================================= */
/* Individual Element Operations                                             */
/* ========================================================================= */

/**
 * @brief Checks if element v is present in set p.
 *
 * @param p Pointer to the IndicesSet.
 * @param v Element index to check (0 <= v < range).
 * @return true if v is active in set p; false if absent or out of bounds.
 */
bool IndicesSetContains(const IndicesSet* p, uint16_t v);

/**
 * @brief Adds element v to set p.
 *
 * @param p Pointer to the IndicesSet.
 * @param v Element index to add (0 <= v < range).
 * @return true if the element was successfully added; false if already present or out of bounds.
 */
bool IndicesSetAdd(IndicesSet* p, uint16_t v);

/**
 * @brief Removes element v from set p.
 *
 * @param p Pointer to the IndicesSet.
 * @param v Element index to remove (0 <= v < range).
 * @return true if the element was successfully removed; false if not present or out of bounds.
 */
bool IndicesSetRemove(IndicesSet* p, uint16_t v);

/* Fast In-Place Mass Reset Operations */

/**
 * @brief Clears all elements in set p (makes the set empty in-place).
 *
 * @param p Pointer to the IndicesSet to clear.
 */
void IndicesSetClear(IndicesSet* p);

/**
 * @brief Fills all elements 0..range-1 in set p (makes the set full in-place).
 *
 * @param p Pointer to the IndicesSet to fill.
 */
void IndicesSetFill(IndicesSet* p);

/**
 * @brief Inverts all bits in set p in-place (computes its complement in-place).
 *
 * @param p Pointer to the IndicesSet to invert.
 */
void IndicesSetInvert(IndicesSet* p);

/* ========================================================================= */
/* Basic Properties and Predicates                                           */
/* ========================================================================= */

/**
 * @brief Gets the maximum range boundary [0, range - 1] of set p.
 *
 * @param p Pointer to the IndicesSet.
 * @return Maximum boundary size (range).
 */
uint16_t IndicesSetGetRange(const IndicesSet* p);

/**
 * @brief Checks if set p is empty (contains 0 elements).
 *
 * @param p Pointer to the IndicesSet.
 * @return true if the set contains no active elements; false otherwise.
 */
bool IndicesSetIsEmpty(const IndicesSet* p);

/**
 * @brief Gets the current count of active elements in set p.
 *
 * @param p Pointer to the IndicesSet.
 * @return Total number of active elements.
 */
uint32_t IndicesSetGetNumElems(const IndicesSet* p);

/**
 * @brief Checks if p1 is a subset of p2 (p1 <= p2).
 *
 * @param p1 Pointer to the candidate subset.
 * @param p2 Pointer to the candidate superset.
 * @return true if every active element in p1 is also active in p2; false otherwise.
 */
bool IndicesSetIsSubset(const IndicesSet* p1, const IndicesSet* p2);

/**
 * @brief Checks if p1 and p2 contain the exact same set of active elements.
 *
 * @param p1 Pointer to the first set.
 * @param p2 Pointer to the second set.
 * @return true if p1 and p2 have identical active elements; false otherwise.
 */
bool IndicesSetIsEqual(const IndicesSet* p1, const IndicesSet* p2);

/**
 * @brief Checks if p1 and p2 differ in at least one element.
 *
 * @param p1 Pointer to the first set.
 * @param p2 Pointer to the second set.
 * @return true if p1 and p2 are not equal; false if they are identical.
 */
bool IndicesSetIsDifferent(const IndicesSet* p1, const IndicesSet* p2);

/**
 * @brief Checks if p1 and p2 are disjoint (their intersection is empty).
 *
 * @param p1 Pointer to the first set.
 * @param p2 Pointer to the second set.
 * @return true if p1 and p2 share no active elements; false otherwise.
 */
bool IndicesSetAreDisjoint(const IndicesSet* p1, const IndicesSet* p2);

/* ========================================================================= */
/* In-Place Set Algebra (p1 is updated in-place, p2 remains untouched)      */
/* ========================================================================= */

/**
 * @brief Updates p1 to be the union of p1 and p2 (p1 = p1 U p2).
 *
 * @param p1 Pointer to the target set (updated in-place).
 * @param p2 Pointer to the source set (untouched).
 * @return true if operation succeeded; false if ranges are incompatible or pointers are NULL.
 */
bool IndicesSetUnion(IndicesSet* p1, const IndicesSet* p2);

/**
 * @brief Updates p1 to be the intersection of p1 and p2 (p1 = p1 INTERSECT p2).
 *
 * @param p1 Pointer to the target set (updated in-place).
 * @param p2 Pointer to the source set (untouched).
 * @return true if operation succeeded; false if ranges are incompatible or pointers are NULL.
 */
bool IndicesSetIntersection(IndicesSet* p1, const IndicesSet* p2);

/**
 * @brief Updates p1 to be the difference of p1 and p2 (p1 = p1 \\ p2).
 *
 * @param p1 Pointer to the target set (updated in-place).
 * @param p2 Pointer to the source set (untouched).
 * @return true if operation succeeded; false if ranges are incompatible or pointers are NULL.
 */
bool IndicesSetDifference(IndicesSet* p1, const IndicesSet* p2);

/* ========================================================================= */
/* Iterators                                                                 */
/* ========================================================================= */

/**
 * @brief Returns the first active element index in set p.
 *
 * @param p Pointer to the IndicesSet.
 * @return The smallest active index in [0, range - 1], or -1 if the set is empty.
 */
int IndicesSetGetFirstElem(const IndicesSet* p);

/**
 * @brief Stateless / Reentrant Iterator: Gets the next active element in set p.
 *
 * Given the previously retrieved element index prev_v, searches for the next active element
 * in range [prev_v + 1, range - 1]. Allows safe nested iteration loops without internal state corruption.
 *
 * @param p Pointer to the IndicesSet.
 * @param prev_v Previously retrieved index (pass -1 to search from the beginning).
 * @return Next active element index, or -1 when there are no more active elements.
 */
int IndicesSetGetNextElemFrom(const IndicesSet* p, int prev_v);

/**
 * @brief Binary Subset Generator: Advances set p to the next subset in binary table order.
 *
 * Cycles through all 2^range subsets in binary lexicographical sequence.
 *
 * @param p Pointer to the IndicesSet to advance in-place.
 * @return true if a valid new subset was produced; false on wrap-around back to the empty set.
 */
bool IndicesSetNextSubset(IndicesSet* p);

/* ========================================================================= */
/* Integrity and Invariants Verification                                     */
/* ========================================================================= */

/**
 * @brief Audits and verifies all internal invariants of set p.
 *
 * Verifies non-NULL pointers, positive range, zeroing of padding bits beyond
 * range - 1 in the last word, and consistency of active element count.
 *
 * @param p Pointer to the IndicesSet to check.
 * @return true if all invariants hold; false if internal structure is corrupted.
 */
bool IndicesSetCheckInvariants(const IndicesSet* p);

/* ========================================================================= */
/* Debug / Display                                                           */
/* ========================================================================= */

/**
 * @brief Prints the contents of set p to standard output in text format (e.g., "{ 1 4 7 }").
 *
 * @param p Pointer to the IndicesSet.
 */
void IndicesSetDisplay(const IndicesSet* p);

#endif // IndicesSet_H
