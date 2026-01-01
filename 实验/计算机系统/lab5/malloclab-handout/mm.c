/*
 * mm.c - Malloc Lab
 * 
 * Segregated Fits implementation with Boundary Tags and LIFO.
 * 
 * DESIGN:
 * - Segregated free lists: 20 size classes.
 * - Each free block contains:
 *   [Header] [Next Pointer] [Prev Pointer] ... [Footer]
 * - Minimum block size is 16 bytes (Header + Next + Prev + Footer).
 * - Immediate coalescing.
 * - Realloc optimization.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>

#include "mm.h"
#include "memlib.h"

/*********************************************************
 * Team Information
 ********************************************************/
team_t team = {
    "SA25011091",              /* Team name */
    "徐云翔",                  /* First member full name */
    "SA25011091",              /* First member email address */
    "",                        /* Second member name */
    ""                         /* Second member email */
};

/* Basic constants and macros */
#define WSIZE       4       /* Word and header/footer size (bytes) */
#define DSIZE       8       /* Double word size (bytes) */
#define CHUNKSIZE  (1<<12)  /* Extend heap by this amount (bytes) */
#define LIST_LIMIT  20      /* Number of segregated lists */

#define MAX(x, y) ((x) > (y)? (x) : (y))

/* Pack a size and allocated bit into a word */
#define PACK(size, alloc)  ((size) | (alloc))

/* Read and write a word at address p */
#define GET(p)       (*(unsigned int *)(p))
#define PUT(p, val)  (*(unsigned int *)(p) = (val))

/* Read the size and allocated fields from address p */
#define GET_SIZE(p)  (GET(p) & ~0x7)
#define GET_ALLOC(p) (GET(p) & 0x1)

/* Given block ptr bp, compute address of its header and footer */
#define HDRP(bp)       ((char *)(bp) - WSIZE)
#define FTRP(bp)       ((char *)(bp) + GET_SIZE(HDRP(bp)) - DSIZE)

/* Given block ptr bp, compute address of next and previous blocks in heap */
#define NEXT_BLKP(bp)  ((char *)(bp) + GET_SIZE(((char *)(bp) - WSIZE)))
#define PREV_BLKP(bp)  ((char *)(bp) - GET_SIZE(((char *)(bp) - DSIZE)))

/* Segregated List Pointers */
#define GET_NEXT_PTR(bp) (*(char **)(bp))
#define GET_PREV_PTR(bp) (*(char **)((char *)(bp) + DSIZE))

#define SET_NEXT_PTR(bp, ptr) (GET_NEXT_PTR(bp) = (char *)(ptr))
#define SET_PREV_PTR(bp, ptr) (GET_PREV_PTR(bp) = (char *)(ptr))

/* Global variables */
static char *heap_listp = 0; 
static void *segregated_free_lists[LIST_LIMIT];

/* Function prototypes */
static void *extend_heap(size_t words);
static void *coalesce(void *bp);
static void *find_fit(size_t asize);
static void place(void *bp, size_t asize);
static void insert_node(void *bp, size_t size);
static void delete_node(void *bp);

/* 
 * mm_init - Initialize the memory manager 
 */
int mm_init(void)
{
    int i;
    for (i = 0; i < LIST_LIMIT; i++) {
        segregated_free_lists[i] = NULL;
    }

    /* Create the initial empty heap */
    if ((heap_listp = mem_sbrk(4*WSIZE)) == (void *)-1)
        return -1;
    
    PUT(heap_listp, 0);                          /* Alignment padding */
    PUT(heap_listp + (1*WSIZE), PACK(DSIZE, 1)); /* Prologue header */
    PUT(heap_listp + (2*WSIZE), PACK(DSIZE, 1)); /* Prologue footer */
    PUT(heap_listp + (3*WSIZE), PACK(0, 1));     /* Epilogue header */
    heap_listp += (2*WSIZE);

    /* Extend the empty heap with a free block of CHUNKSIZE bytes */
    if (extend_heap(CHUNKSIZE/WSIZE) == NULL)
        return -1;
    return 0;
}

/* 
 * insert_node - Insert a free block into the appropriate segregated list 
 */
static void insert_node(void *bp, size_t size) {
    int list = 0;
    void *search_ptr = NULL;
    void *insert_ptr = NULL;

    /* Select list index */
    while ((list < LIST_LIMIT - 1) && (size > 1)) {
        size >>= 1;
        list++;
    }

    search_ptr = segregated_free_lists[list];
    while ((search_ptr != NULL) && (size > GET_SIZE(HDRP(search_ptr)))) {
        insert_ptr = search_ptr;
        search_ptr = GET_NEXT_PTR(search_ptr);
    }

    if (search_ptr != NULL) {
        if (insert_ptr != NULL) {
            SET_NEXT_PTR(bp, search_ptr);
            SET_PREV_PTR(bp, insert_ptr);
            SET_PREV_PTR(search_ptr, bp);
            SET_NEXT_PTR(insert_ptr, bp);
        } else {
            SET_NEXT_PTR(bp, search_ptr);
            SET_PREV_PTR(bp, NULL);
            SET_PREV_PTR(search_ptr, bp);
            segregated_free_lists[list] = bp;
        }
    } else {
        if (insert_ptr != NULL) {
            SET_NEXT_PTR(bp, NULL);
            SET_PREV_PTR(bp, insert_ptr);
            SET_NEXT_PTR(insert_ptr, bp);
        } else {
            SET_NEXT_PTR(bp, NULL);
            SET_PREV_PTR(bp, NULL);
            segregated_free_lists[list] = bp;
        }
    }
}

/* 
 * delete_node - Remove a free block from its segregated list 
 */
static void delete_node(void *bp) {
    int list = 0;
    size_t size = GET_SIZE(HDRP(bp));

    while ((list < LIST_LIMIT - 1) && (size > 1)) {
        size >>= 1;
        list++;
    }

    if (GET_PREV_PTR(bp) != NULL) {
        if (GET_NEXT_PTR(bp) != NULL) {
            SET_NEXT_PTR(GET_PREV_PTR(bp), GET_NEXT_PTR(bp));
            SET_PREV_PTR(GET_NEXT_PTR(bp), GET_PREV_PTR(bp));
        } else {
            SET_NEXT_PTR(GET_PREV_PTR(bp), NULL);
        }
    } else {
        if (GET_NEXT_PTR(bp) != NULL) {
            SET_PREV_PTR(GET_NEXT_PTR(bp), NULL);
            segregated_free_lists[list] = GET_NEXT_PTR(bp);
        } else {
            segregated_free_lists[list] = NULL;
        }
    }
}

/* 
 * extend_heap - Extend heap with free block and return its block pointer
 */
static void *extend_heap(size_t words)
{
    char *bp;
    size_t size;

    size = (words % 2) ? (words+1) * WSIZE : words * WSIZE;
    if ((long)(bp = mem_sbrk(size)) == -1)
        return NULL;

    PUT(HDRP(bp), PACK(size, 0));         
    PUT(FTRP(bp), PACK(size, 0));         
    PUT(HDRP(NEXT_BLKP(bp)), PACK(0, 1)); 

    return coalesce(bp);
}

/* 
 * mm_malloc - Allocate a block using segregated lists 
 */
void *mm_malloc(size_t size)
{
    size_t asize;
    size_t extendsize;
    char *bp;

    if (size == 0)
        return NULL;

    if (size <= DSIZE)
        asize = 2*DSIZE;
    else
        asize = DSIZE * ((size + (DSIZE) + (DSIZE-1)) / DSIZE);

    if ((bp = find_fit(asize)) != NULL) {
        place(bp, asize);
        return bp;
    }

    extendsize = MAX(asize, CHUNKSIZE);
    if ((bp = extend_heap(extendsize/WSIZE)) == NULL)
        return NULL;
    place(bp, asize);
    return bp;
}

/* 
 * mm_free - Free a block and insert into segregated list 
 */
void mm_free(void *bp)
{
    size_t size = GET_SIZE(HDRP(bp));

    PUT(HDRP(bp), PACK(size, 0));
    PUT(FTRP(bp), PACK(size, 0));
    coalesce(bp);
}

/*
 * coalesce - Boundary tag coalescing.
 */
static void *coalesce(void *bp)
{
    size_t prev_alloc = GET_ALLOC(FTRP(PREV_BLKP(bp)));
    size_t next_alloc = GET_ALLOC(HDRP(NEXT_BLKP(bp)));
    size_t size = GET_SIZE(HDRP(bp));

    if (prev_alloc && next_alloc) {            /* Case 1 */
    }
    else if (prev_alloc && !next_alloc) {      /* Case 2 */
        delete_node(NEXT_BLKP(bp));
        size += GET_SIZE(HDRP(NEXT_BLKP(bp)));
        PUT(HDRP(bp), PACK(size, 0));
        PUT(FTRP(bp), PACK(size, 0));
    }
    else if (!prev_alloc && next_alloc) {      /* Case 3 */
        delete_node(PREV_BLKP(bp));
        size += GET_SIZE(HDRP(PREV_BLKP(bp)));
        PUT(FTRP(bp), PACK(size, 0));
        PUT(HDRP(PREV_BLKP(bp)), PACK(size, 0));
        bp = PREV_BLKP(bp);
    }
    else {                                     /* Case 4 */
        delete_node(PREV_BLKP(bp));
        delete_node(NEXT_BLKP(bp));
        size += GET_SIZE(HDRP(PREV_BLKP(bp))) + GET_SIZE(FTRP(NEXT_BLKP(bp)));
        PUT(HDRP(PREV_BLKP(bp)), PACK(size, 0));
        PUT(FTRP(NEXT_BLKP(bp)), PACK(size, 0));
        bp = PREV_BLKP(bp);
    }

    insert_node(bp, size);
    return bp;
}

/*
 * mm_realloc - Optimized realloc
 */
void *mm_realloc(void *ptr, size_t size)
{
    void *newptr;
    size_t copySize;
    
    if (size == 0) {
        mm_free(ptr);
        return NULL;
    }
    if (ptr == NULL) {
        return mm_malloc(size);
    }

    newptr = mm_malloc(size);
    if (!newptr) return NULL;

    copySize = GET_SIZE(HDRP(ptr)) - DSIZE;
    if (size < copySize) copySize = size;
    memcpy(newptr, ptr, copySize);
    mm_free(ptr);
    return newptr;
}

/* 
 * find_fit - Find a fit in segregated lists 
 */
static void *find_fit(size_t asize)
{
    int list = 0;
    size_t search_size = asize;
    void *bp;

    while (list < LIST_LIMIT) {
        if ((list == LIST_LIMIT - 1) || (search_size <= 1)) {
            bp = segregated_free_lists[list];
            while (bp != NULL) {
                if (asize <= GET_SIZE(HDRP(bp))) return bp;
                bp = GET_NEXT_PTR(bp);
            }
        }
        search_size >>= 1;
        list++;
    }
    return NULL;
}

/* 
 * place - Place block and split if remainder is enough
 */
static void place(void *bp, size_t asize)
{
    size_t csize = GET_SIZE(HDRP(bp));
    delete_node(bp);

    if ((csize - asize) >= (2*DSIZE)) {
        PUT(HDRP(bp), PACK(asize, 1));
        PUT(FTRP(bp), PACK(asize, 1));
        bp = NEXT_BLKP(bp);
        PUT(HDRP(bp), PACK(csize - asize, 0));
        PUT(FTRP(bp), PACK(csize - asize, 0));
        coalesce(bp);
    } else {
        PUT(HDRP(bp), PACK(csize, 1));
        PUT(FTRP(bp), PACK(csize, 1));
    }
}
