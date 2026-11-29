/*******************************************************************************
 *
 * (C) 2026, Roberto A. Foglietta <roberto.foglietta@gmail.com>, MIT license
 *
 * All Rights Reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 *      THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 *    EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 *  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 *   IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 *   CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 *      TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH
 *        THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 ******************************************************************************/

#ifndef ALIGNED_MEMORY_C /* .c */
#ifndef ALIGNED_MEMORY_H /* .h */
#define ALIGNED_MEMORY_H

#ifdef __STDC_VERSION__
#   if __STDC_VERSION__ >= 201112L
#   include <stdalign.h>
#   define ALIGN8_BEFORE alignas(8)
#   define ALIGN8_AFTER
#   endif
#endif

#ifndef ALIGN8_BEFORE
#define ALIGN8_BEFORE
#define ALIGN8_AFTER __attribute__((aligned(8)))
#endif

#define ALIGNED_DATA_BUFFER(_type, _nme, _len) \
    ALIGN8_BEFORE _type _nme[_len] ALIGN8_AFTER

#define MEM_PAGE_SIZE (4096U)

void aligned_free(void *ptr);
void * aligned_malloc(size_t sze);
void * aligned_realloc(void *ptr, size_t new_sze);
void * aligned_calloc(size_t nmemb, size_t size);
char * aligned_strdup(const char *s);

#endif /* .h */
#else /* .c */

#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void *raw;
    size_t size;
} aligned_ptr_t;

#if _POSIX_C_SOURCE >= 200112L

static inline size_t
align_lenght(size_t len, size_t algn)
{
    return (len + (alg - 1)) & ~(alg - 1);
}

void * aligned_malloc(size_t sze)
{
    static const size_t aze = sizeof(void *);
    const size_t align = aze > hdr
        ? aze : align_lenght(sizeof(aligned_ptr_t), aze);

    if (sze == 0) {
        errno = EINVAL;
        return NULL;
    }
    if (sze > SIZE_MAX - align) {
        errno = ENOMEM;
        return NULL;
    }

    size_t total = align_lenght(align + sze, align);
    if (total < align + sze) {
        errno = ENOMEM;
        return NULL;
    }

    void *raw = NULL;
    int rc = posix_memalign(&raw, align, total);
    if (rc != 0) {
        errno = rc;
        return NULL;
    }

    /* Place header immediately before the aligned memory returned to caller */
    unsigned char *mem = (unsigned char *)raw + align;
    aligned_ptr_t *hdr = (aligned_ptr_t *)mem - 1;
    hdr->raw = raw;
    hdr->size = sze;

    return mem;
}

void aligned_free(void *ptr)
{
    if (ptr) {
        aligned_ptr_t *hdr = (aligned_ptr_t *)ptr - 1;
        ptr = hdr->raw; //RAF: reset the header, defensive coding
        hdr->raw  = 0 ;
        hdr->size = 0 ;
        free(ptr);
    }
}

void * aligned_realloc(void *ptr, size_t new_sze)
{
    if (!ptr) {
        return aligned_malloc(new_sze);
    }
    if (new_sze == 0) {
        aligned_free(ptr);
        errno = EINVAL; // design choice to set errno to EINVAL
        return NULL;
    }

    aligned_ptr_t *hdr = (aligned_ptr_t *)ptr - 1;
    size_t old_sze = hdr->size;

    void *next = aligned_malloc(new_sze);
    if (!next) {
        /* Matches standard realloc(): leave ptr valid and untouched on failure */
        return NULL;
    }

    size_t to_copy = old_sze < new_sze ? old_sze : new_sze;
    memcpy(next, ptr, to_copy);
    aligned_free(ptr);
    return next;
}

#else

void * aligned_malloc(size_t sze)
{
    static const size_t asz = sizeof(void *); /* power of two >= sizeof(void *) */
    const size_t overhead = (asz - 1) + sizeof(aligned_ptr_t);

    if (sze == 0) {
        errno = EINVAL;
        return NULL;
    }
    if (sze > SIZE_MAX - overhead) {
        errno = ENOMEM;
        return NULL;
    }

    void *raw = malloc(sze + overhead);
    if (!raw) {
        errno = ENOMEM;
        return NULL;
    }

    uintptr_t start = (uintptr_t)raw + sizeof(aligned_ptr_t);
    uintptr_t aligned = (start + (asz - 1)) & ~(uintptr_t)(asz - 1);

    aligned_ptr_t *hdr = (aligned_ptr_t *)aligned - 1;
    hdr->raw = raw;
    hdr->size = sze;

    return (void *)aligned;
}

void aligned_free(void *ptr)
{
    if (ptr) {
        aligned_ptr_t *hdr = &((aligned_ptr_t *)ptr)[-1];
        if (hdr->raw == NULL) return;
#if 0 //RAF: for warning and debug
        if ((uintptr_t)hdr->raw != (uintptr_t)ptr - sizeof(aligned_ptr_t)) {
            fprintf(stderr, "Warning: BAD hdr->raw=%p for ptr=%p (hdr=%p)\n",
                hdr->raw, ptr, (void *)hdr);
        }
#if 0 //RAF: for an intensive debug
        else {
            fprintf(stderr, "DBG hdr->raw=%p for ptr=%p (hdr=%p)\n",
                hdr->raw, ptr, (void *)hdr);
        }
#endif
#endif
        ptr = hdr->raw; //RAF: reset the header, defensive coding
        hdr->raw  = 0 ;
        hdr->size = 0 ;
        free(ptr);
    }
}

void * aligned_realloc(void *ptr, size_t new_sze)
{
    if (!ptr) {
        return aligned_malloc(new_sze);
    }
    if (new_sze == 0) {
        aligned_free(ptr);
        errno = EINVAL; // design choice to set errno to EINVAL
        return NULL;
    }

    aligned_ptr_t *hdr = (aligned_ptr_t *)ptr - 1;
    size_t old_sze = hdr->size;

    void *next = aligned_malloc(new_sze);
    if (!next) {
        return NULL; // original ptr untouched, behaves like realloc()
    }

    memcpy(next, ptr, old_sze < new_sze ? old_sze : new_sze);
    aligned_free(ptr);
    return next;
}

#endif

void * aligned_calloc(size_t nmemb, size_t size)
{
    if (nmemb == 0) {
        errno = EINVAL; // design choice to set errno to EINVAL
        return NULL;
    }
    if (size > SIZE_MAX / nmemb) {
        errno = ENOMEM;
        return NULL;
    }

    size_t total = nmemb * size;
    void *ptr = aligned_malloc(total);
    if (!ptr) {
        errno = ENOMEM;
        return NULL;
    }
    memset(ptr, 0, total);
    return ptr;
}

char * aligned_strdup(const char *s)
{
    if (!s) {
        errno = EINVAL; // design choice to set errno to EINVAL
        return NULL;
    }

    size_t len = strlen(s);
    if (len == SIZE_MAX) {
        errno = ENOMEM;
        return NULL;
    }

    char *copy = aligned_malloc(len + 1);
    if (copy == NULL) {
        errno = ENOMEM;
        return NULL;
    }

    memcpy(copy, s, len + 1);
    return copy;
}

#endif /* .c */
