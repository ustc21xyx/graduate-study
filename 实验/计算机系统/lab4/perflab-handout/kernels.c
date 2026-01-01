/********************************************************
 * Kernels to be optimized for the CS:APP Performance Lab
 ********************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "defs.h"

/* 
 * Please fill in the following team struct 
 */
team_t team = {
    "SA25011091",              /* Team name */

    "徐云翔",     /* First member full name */
    "SA25011091",  /* First member email address */

    "",                   /* Second member full name (leave blank if none) */
    ""                    /* Second member email addr (leave blank if none) */
};

/***************
 * ROTATE KERNEL
 ***************/

/******************************************************
 * Your different versions of the rotate kernel go here
 ******************************************************/

/* 
 * naive_rotate - The naive baseline version of rotate 
 */
char naive_rotate_descr[] = "naive_rotate: Naive baseline implementation";
void naive_rotate(int dim, pixel *src, pixel *dst) 
{
    int i, j;

    for (i = 0; i < dim; i++)
	for (j = 0; j < dim; j++)
	    dst[RIDX(dim-1-j, i, dim)] = src[RIDX(i, j, dim)];
}

/* 
 * rotate - Your current working version of rotate
 * IMPORTANT: This is the version you will be graded on
 */
char rotate_descr[] = "rotate: Blocked 16x16, dst-sequential";
void rotate(int dim, pixel *src, pixel *dst) 
{
    int i, j, ii, jj;
    int bsize = 16;
    for (i = 0; i < dim; i += bsize) {
        for (j = 0; j < dim; j += bsize) {
            for (jj = j; jj < j + bsize; jj++) {
                for (ii = i; ii < i + bsize; ii++) {
                    dst[RIDX(dim-1-jj, ii, dim)] = src[RIDX(ii, jj, dim)];
                }
            }
        }
    }
}

/*********************************************************************
 * register_rotate_functions - Register all of your different versions
 *     of the rotate kernel with the driver by calling the
 *     add_rotate_function() for each test function. When you run the
 *     driver program, it will test and report the performance of each
 *     registered test function.  
 *********************************************************************/

void register_rotate_functions() 
{
    add_rotate_function(&naive_rotate, naive_rotate_descr);   
    add_rotate_function(&rotate, rotate_descr);   
    /* ... Register additional test functions here */
}


/***************
 * SMOOTH KERNEL
 **************/

/***************************************************************
 * Various typedefs and helper functions for the smooth function
 * You may modify these any way you like.
 **************************************************************/

/* A struct used to compute averaged pixel value */
typedef struct {
    int red;
    int green;
    int blue;
    int num;
} pixel_sum;

/* Compute min and max of two integers, respectively */
static int min(int a, int b) { return (a < b ? a : b); }
static int max(int a, int b) { return (a > b ? a : b); }

/* 
 * initialize_pixel_sum - Initializes all fields of sum to 0 
 */
static void initialize_pixel_sum(pixel_sum *sum) 
{
    sum->red = sum->green = sum->blue = 0;
    sum->num = 0;
    return;
}

/* 
 * accumulate_sum - Accumulates field values of p in corresponding 
 * fields of sum 
 */
static void accumulate_sum(pixel_sum *sum, pixel p) 
{
    sum->red += (int) p.red;
    sum->green += (int) p.green;
    sum->blue += (int) p.blue;
    sum->num++;
    return;
}

/* 
 * assign_sum_to_pixel - Computes averaged pixel value in current_pixel 
 */
static void assign_sum_to_pixel(pixel *current_pixel, pixel_sum sum) 
{
    current_pixel->red = (unsigned short) (sum.red/sum.num);
    current_pixel->green = (unsigned short) (sum.green/sum.num);
    current_pixel->blue = (unsigned short) (sum.blue/sum.num);
    return;
}

/* 
 * avg - Returns averaged pixel value at (i,j) 
 */
static pixel avg(int dim, int i, int j, pixel *src) 
{
    int ii, jj;
    pixel_sum sum;
    pixel current_pixel;

    initialize_pixel_sum(&sum);
    for(ii = max(i-1, 0); ii <= min(i+1, dim-1); ii++) 
	for(jj = max(j-1, 0); jj <= min(j+1, dim-1); jj++) 
	    accumulate_sum(&sum, src[RIDX(ii, jj, dim)]);

    assign_sum_to_pixel(&current_pixel, sum);
    return current_pixel;
}

/******************************************************
 * Your different versions of the smooth kernel go here
 ******************************************************/

/*
 * naive_smooth - The naive baseline version of smooth 
 */
char naive_smooth_descr[] = "naive_smooth: Naive baseline implementation";
void naive_smooth(int dim, pixel *src, pixel *dst) 
{
    int i, j;

    for (i = 0; i < dim; i++)
	for (j = 0; j < dim; j++)
	    dst[RIDX(i, j, dim)] = avg(dim, i, j, src);
}

/*
 * smooth - Your current working version of smooth. 
 * IMPORTANT: This is the version you will be graded on
 */
char smooth_descr[] = "smooth: Optimized version";
void smooth(int dim, pixel *src, pixel *dst) 
{
    int i, j;
    int dim1 = dim - 1;
    pixel *P1, *P2, *P3;
    pixel *dst_row;

    // Helper macro to sum pixels
    #define ACC(s, p) { s.red += p.red; s.green += p.green; s.blue += p.blue; }

    // Corners
    // Top-left (0,0)
    {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(0, 0, dim)]);
        ACC(sum, src[RIDX(0, 1, dim)]);
        ACC(sum, src[RIDX(1, 0, dim)]);
        ACC(sum, src[RIDX(1, 1, dim)]);
        dst[RIDX(0, 0, dim)].red = sum.red >> 2;
        dst[RIDX(0, 0, dim)].green = sum.green >> 2;
        dst[RIDX(0, 0, dim)].blue = sum.blue >> 2;
    }
    // Top-right (0, dim-1)
    {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(0, dim1, dim)]);
        ACC(sum, src[RIDX(0, dim1-1, dim)]);
        ACC(sum, src[RIDX(1, dim1, dim)]);
        ACC(sum, src[RIDX(1, dim1-1, dim)]);
        dst[RIDX(0, dim1, dim)].red = sum.red >> 2;
        dst[RIDX(0, dim1, dim)].green = sum.green >> 2;
        dst[RIDX(0, dim1, dim)].blue = sum.blue >> 2;
    }
    // Bottom-left (dim-1, 0)
    {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(dim1, 0, dim)]);
        ACC(sum, src[RIDX(dim1, 1, dim)]);
        ACC(sum, src[RIDX(dim1-1, 0, dim)]);
        ACC(sum, src[RIDX(dim1-1, 1, dim)]);
        dst[RIDX(dim1, 0, dim)].red = sum.red >> 2;
        dst[RIDX(dim1, 0, dim)].green = sum.green >> 2;
        dst[RIDX(dim1, 0, dim)].blue = sum.blue >> 2;
    }
    // Bottom-right (dim-1, dim-1)
    {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(dim1, dim1, dim)]);
        ACC(sum, src[RIDX(dim1, dim1-1, dim)]);
        ACC(sum, src[RIDX(dim1-1, dim1, dim)]);
        ACC(sum, src[RIDX(dim1-1, dim1-1, dim)]);
        dst[RIDX(dim1, dim1, dim)].red = sum.red >> 2;
        dst[RIDX(dim1, dim1, dim)].green = sum.green >> 2;
        dst[RIDX(dim1, dim1, dim)].blue = sum.blue >> 2;
    }

    // Top edge (row 0, cols 1 to dim-2)
    for (j = 1; j < dim1; j++) {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(0, j-1, dim)]);
        ACC(sum, src[RIDX(0, j, dim)]);
        ACC(sum, src[RIDX(0, j+1, dim)]);
        ACC(sum, src[RIDX(1, j-1, dim)]);
        ACC(sum, src[RIDX(1, j, dim)]);
        ACC(sum, src[RIDX(1, j+1, dim)]);
        dst[RIDX(0, j, dim)].red = sum.red / 6;
        dst[RIDX(0, j, dim)].green = sum.green / 6;
        dst[RIDX(0, j, dim)].blue = sum.blue / 6;
    }

    // Bottom edge (row dim-1, cols 1 to dim-2)
    for (j = 1; j < dim1; j++) {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(dim1, j-1, dim)]);
        ACC(sum, src[RIDX(dim1, j, dim)]);
        ACC(sum, src[RIDX(dim1, j+1, dim)]);
        ACC(sum, src[RIDX(dim1-1, j-1, dim)]);
        ACC(sum, src[RIDX(dim1-1, j, dim)]);
        ACC(sum, src[RIDX(dim1-1, j+1, dim)]);
        dst[RIDX(dim1, j, dim)].red = sum.red / 6;
        dst[RIDX(dim1, j, dim)].green = sum.green / 6;
        dst[RIDX(dim1, j, dim)].blue = sum.blue / 6;
    }

    // Left edge (col 0, rows 1 to dim-2)
    for (i = 1; i < dim1; i++) {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(i-1, 0, dim)]);
        ACC(sum, src[RIDX(i-1, 1, dim)]);
        ACC(sum, src[RIDX(i, 0, dim)]);
        ACC(sum, src[RIDX(i, 1, dim)]);
        ACC(sum, src[RIDX(i+1, 0, dim)]);
        ACC(sum, src[RIDX(i+1, 1, dim)]);
        dst[RIDX(i, 0, dim)].red = sum.red / 6;
        dst[RIDX(i, 0, dim)].green = sum.green / 6;
        dst[RIDX(i, 0, dim)].blue = sum.blue / 6;
    }

    // Right edge (col dim-1, rows 1 to dim-2)
    for (i = 1; i < dim1; i++) {
        pixel_sum sum = {0, 0, 0, 0};
        ACC(sum, src[RIDX(i-1, dim1, dim)]);
        ACC(sum, src[RIDX(i-1, dim1-1, dim)]);
        ACC(sum, src[RIDX(i, dim1, dim)]);
        ACC(sum, src[RIDX(i, dim1-1, dim)]);
        ACC(sum, src[RIDX(i+1, dim1, dim)]);
        ACC(sum, src[RIDX(i+1, dim1-1, dim)]);
        dst[RIDX(i, dim1, dim)].red = sum.red / 6;
        dst[RIDX(i, dim1, dim)].green = sum.green / 6;
        dst[RIDX(i, dim1, dim)].blue = sum.blue / 6;
    }

    // Body (rows 1 to dim-2, cols 1 to dim-2)
    for (i = 1; i < dim1; i++) {
        P1 = src + RIDX(i-1, 0, dim);
        P2 = src + RIDX(i, 0, dim);
        P3 = src + RIDX(i+1, 0, dim);
        dst_row = dst + RIDX(i, 0, dim);
        for (j = 1; j < dim1; j++) {
            pixel_sum sum = {0, 0, 0, 0};
            
            // Row i-1
            sum.red += P1[j-1].red + P1[j].red + P1[j+1].red;
            sum.green += P1[j-1].green + P1[j].green + P1[j+1].green;
            sum.blue += P1[j-1].blue + P1[j].blue + P1[j+1].blue;

            // Row i
            sum.red += P2[j-1].red + P2[j].red + P2[j+1].red;
            sum.green += P2[j-1].green + P2[j].green + P2[j+1].green;
            sum.blue += P2[j-1].blue + P2[j].blue + P2[j+1].blue;

            // Row i+1
            sum.red += P3[j-1].red + P3[j].red + P3[j+1].red;
            sum.green += P3[j-1].green + P3[j].green + P3[j+1].green;
            sum.blue += P3[j-1].blue + P3[j].blue + P3[j+1].blue;

            dst_row[j].red = sum.red / 9;
            dst_row[j].green = sum.green / 9;
            dst_row[j].blue = sum.blue / 9;
        }
    }
}


/********************************************************************* 
 * register_smooth_functions - Register all of your different versions
 *     of the smooth kernel with the driver by calling the
 *     add_smooth_function() for each test function.  When you run the
 *     driver program, it will test and report the performance of each
 *     registered test function.  
 *********************************************************************/

void register_smooth_functions() {
    add_smooth_function(&smooth, smooth_descr);
    add_smooth_function(&naive_smooth, naive_smooth_descr);
    /* ... Register additional test functions here */
}

