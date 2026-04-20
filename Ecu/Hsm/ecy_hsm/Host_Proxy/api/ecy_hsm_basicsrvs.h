/**
 * @file
 ***********************************************************************************************
 * @brief HOST side implementation of standard library functions. The c file is in the
 * common folder. HSM and HOST have different header files because HSM side uses additional
 * functions.
 *
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

#ifndef ECY_HSM_BASICSRVS_H
#define ECY_HSM_BASICSRVS_H

/* *** includes *******************************************************************************/

#include "Std_Types.h"

/**
 * @brief Return number of bytes for a even bit length e.g. 32bit >> 3 = 4 full byte
 *
 * @param[in] _x    number of bits
 *
 */
#define ecy_hsm_BITS_TO_BYTES_LENGTH(_x)     (((uint32)(_x)) >> 3UL)

/**
 * @brief Return number of full bytes for a uneven bit length e.g. 27bit+7bit=34bit >> 3 = 4 full byte
 *
 * @param[in] _x    number of bits
 *
 */
#define ecy_hsm_BITS_TO_FULL_BYTE_LENGTH(_x) (((uint32)(_x) + 7U) >> 3U)

/**
 * @brief Return number of bits for a number of bytes e.g. 16 byte << 3 = 128 bits
 *
 * @note Due to the nature of shifting, this might overflow the 32 bit.
 *
 * @param[in] _x    number of bytes
 *
 */
#define ecy_hsm_BYTES_TO_BIT_LENGTH(_x)      (((uint32)(_x)) << 3UL)

/**
 * @brief Return true if pointer is aligned. False otherwise
 *
 * @param[in] _x    pointer
 * @param[in] _type data type
 *
 * @note pointer will be casted to uint32
 */
#define IS_POINTER_ALIGNED(_x, _type) \
    ( ((uint32)(_x) & (sizeof( _type)-1UL)) == 0U)

/**
 * @brief Return true if pointers are aligned.
 *
 * @param[in] _x    pointer
 * @param[in] _y    pointer
 * @param[in] _type data type
 *
 * @note  pointers will be casted to uint32
 */
#define ARE_POINTERS_ALIGNED(_x, _y, _type)    \
    (((((uint32)(_x)) | ((uint32)(_y))) & (sizeof(_type)-1UL)) == 0U)

/**
 * @brief Returns a pointer to destination in x from copied source element wise
 *
 * @param[out] x    pointer to destination
 * @param[in]  y    pointer to source
 * @param[in]  type data type
 */
#define COPY_1_ELEMENT(x, y, type)          \
{                                           \
    /* PRQA S 3410 5 */ /* <Deviation: rule_20.7_3410.*/ \
    type *xType = (type *)(x);              \
    const type * yType = (const type *)(y); \
    *xType++ = *yType++;                    \
    x = (void *)xType;                      \
    y = (const void *)yType;                \
}

/**
 * @brief Fills _x  with _a content of type _type element wise
 *
 * @param[out] _x    pointer to destination
 * @param[in]  _a    content to be filled
 * @param[in]  _type data type
 */
#define SET_1_ELEMENT(_x, _a, _type)        \
{                                           \
    /* PRQA S 3410 5 */ /* <Deviation: Expression enclosing parentheses omitted at left-hand
     *                                 side of assignment expression. This will not affect the functionality.*/ \
    volatile _type *xType = (volatile _type *)(_x);           \
    *xType = (_a);                          \
    xType++;                                \
    _x = (volatile void *)xType;            \
} /* end of define */

/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */

/**
 * @brief Implementation of ecy_memcpy copies the values of n bytes from the location pointed to
 * by s2 directly to the memory block pointed to by s1.
 *
 * @param[in] s1    start address of the destination memory block
 * @param[in] s2    start address of the source memory block
 * @param[in] n     length of the memory block
 * @return          Pointer to destination s1
 */
void *ecy_memcpy(void* s1, const void* s2, uint32 n);

/**
 * @brief Implementation of ecy_memset sets the first n bytes of the block of memory pointed by s to the
 * specified value c.

 * @details This will run from FLASH
 *
 * @param[out] s    Pointer to a memory block to set
 * @param[in]  c    Value to set each byte to
 * @param[in]  n    Number of bytes to set
 * @return          Pointer to destination s
 */
void *ecy_memset(void* s, uint8 c, uint32 n);

/**
 * @brief Implementation of ecy_memcmp compares two blocks of memory specified by s1 and s2.
 * The number of bytes to be compared is n.
 * @details This function will break in case the difference between pointers is not zero.
 *
 * @param[in] s1    Pointer to first memory block
 * @param[in] s2    Pointer to second memory block
 * @param[in] n     Number of bytes to compare
 * @return          Difference value resulting from pointers comparison

 */
sint32 ecy_memcmp(const void* s1, const void* s2, uint32 n);

/**
 * Implementation of memmove
 * @details copy first n bytes from s2 to s1. source and destination may overlap.
 *
 * @param[in] s1 Pointer to destination memory block
 * @param[in] s2 Pointer to source block
 * @param[in] n Number of bytes to move
 * @return    Pointer originally supplied in s
 */
void *ecy_memmove(void *s1, const void *s2, uint32 n);

/* *INDENT-OFF* */
#ifdef __cplusplus
    } /* extern "C" */
#endif
/* *INDENT-ON* */

#endif /* ECY_HSM_BASICSRVS_H */
