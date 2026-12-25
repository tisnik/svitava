/*
 * Unit tests for functions defined in svitava.c
 */

#include <assert.h>
#include <string.h>

#include "svitava.c"

#define TEST_BEGIN      \
    puts(__FUNCTION__); \
    {

#define TEST_END \
    }

/**
 * Checks that image_size returns 0 when given a NULL image.
 *
 * Asserts that calling image_size(NULL) produces a size of 0.
 */
void test_image_size_null_image(void) {
    TEST_BEGIN
    size_t size = image_size(NULL);
    assert(size == 0);
    TEST_END
}

/**
 * Test image_size with valid image.
 */
void test_image_size_valid_image(void) {
    TEST_BEGIN
    image_t image = image_create(100, 50, RGB);
    assert(image.pixels != NULL);

    size_t size = image_size(&image);
    assert(size == 100 * 50 * 3);

    free(image.pixels);
    TEST_END
}

/**
 * Verify that creating an image with a width of zero produces an empty image.
 *
 * Asserts that the created image has width == 0, height == 0, bpp == 0, and
 * pixels == NULL.
 */
void test_image_create_zero_width(void) {
    TEST_BEGIN
    image_t image = image_create(0, 100, 4);
    assert(image.width == 0);
    assert(image.height == 0);
    assert(image.bpp == 0);
    assert(image.pixels == NULL);
    TEST_END
}

/**
 * Verify that creating an image with width greater than MAX_WIDTH yields a
 * zeroed image and no pixel buffer.
 */
void test_image_create_too_wide(void) {
    TEST_BEGIN
    image_t image = image_create(MAX_WIDTH + 1, 100, 4);
    assert(image.width == 0);
    assert(image.height == 0);
    assert(image.bpp == 0);
    assert(image.pixels == NULL);
    TEST_END
}

/**
 * Verify that creating an image with height set to zero produces an empty
 * image.
 *
 * Asserts that the returned image has width == 0, height == 0, bpp == 0,
 * and pixels == NULL.
 */
void test_image_create_zero_height(void) {
    TEST_BEGIN
    image_t image = image_create(100, 0, 4);
    assert(image.width == 0);
    assert(image.height == 0);
    assert(image.bpp == 0);
    assert(image.pixels == NULL);
    TEST_END
}

/**
 * Verify that creating an image with height greater than MAX_HEIGHT yields a
 * zeroed image and no pixel buffer.
 */
void test_image_create_too_high(void) {
    TEST_BEGIN
    image_t image = image_create(100, MAX_HEIGHT + 1, 4);
    assert(image.width == 0);
    assert(image.height == 0);
    assert(image.bpp == 0);
    assert(image.pixels == NULL);
    TEST_END
}

/**
 * Verify that calling image_create with an invalid image type produces a
 * zeroed image.
 *
 * Calls image_create(100, 100, 0) and asserts that the resulting image has width == 0,
 * height == 0, bpp == 0, and pixels == NULL.
 */
void test_image_create_wrong_image_type(void) {
    TEST_BEGIN
    image_t image = image_create(100, 100, 0);
    assert(image.width == 0);
    assert(image.height == 0);
    assert(image.bpp == 0);
    assert(image.pixels == NULL);
    TEST_END
}

/**
 * Tests that creating a 100x100 grayscale image allocates a non-NULL pixel
 * buffer.
 *
 * Asserts the pixel buffer returned by image_create(100, 100, GRAYSCALE) is
 * not NULL and frees it.
 */
void test_image_create_grayscale(void) {
    TEST_BEGIN
    image_t image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    free(image.pixels);
    TEST_END
}

/**
 * Tests that creating a 100x100 RGB image allocates a non-NULL pixel buffer.
 *
 * Asserts the pixel buffer returned by image_create(100, 100, RGB) is not NULL
 * and frees it.
 */
void test_image_create_rgb(void) {
    TEST_BEGIN
    image_t image = image_create(100, 100, RGB);
    assert(image.pixels != NULL);
    free(image.pixels);
    TEST_END
}

/**
 * Tests that creating a 100x100 RGBA image allocates a non-NULL pixel buffer.
 *
 * Asserts the pixel buffer returned by image_create(100, 100, RGBA) is not
 * NULL and frees it.
 */
void test_image_create_rgba(void) {
    TEST_BEGIN
    image_t image = image_create(100, 100, RGBA);
    assert(image.pixels != NULL);
    free(image.pixels);
    TEST_END
}

/**
 * Test image_create with maximum valid dimensions.
 */
void test_image_create_max_dimensions(void) {
    TEST_BEGIN
    image_t image = image_create(MAX_WIDTH, MAX_HEIGHT, GRAYSCALE);
    /* may or may not succeed depending on available memory */
    /* just verify it doesn't crash and returns a valid structure */
    if (image.pixels != NULL) {
        assert(image.width == MAX_WIDTH);
        assert(image.height == MAX_HEIGHT);
        free(image.pixels);
    } else {
        /* out of memory is acceptable for such large allocation */
        assert(image.width == 0);
        assert(image.height == 0);
    }
    TEST_END
}

/**
 * Verify that cloning a NULL image returns a non NULL image with zero size.
 */
void test_image_clone_null_image(void) {
    TEST_BEGIN
    image_t cloned = image_clone(NULL);
    assert(cloned.width == 0);
    assert(cloned.height == 0);
    assert(cloned.bpp == 0);
    assert(cloned.pixels == NULL);
    TEST_END
}

/**
 * Verify that cloning an image struct with no pixel buffer yields a zeroed
 * image.
 *
 * Asserts that the resulting cloned image has width == 0, height == 0, bpp == 0,
 * and pixels == NULL.
 */
void test_image_clone_image_without_pixels(void) {
    TEST_BEGIN
    image_t image, cloned;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    cloned = image_clone(&image);
    assert(cloned.width == 0);
    assert(cloned.height == 0);
    assert(cloned.bpp == 0);
    assert(cloned.pixels == NULL);
    TEST_END
}

/**
 * Verify that cloning a correct image will succeed.
 */
void test_image_clone_proper_image(void) {
    TEST_BEGIN
    image_t image, cloned;

    image = image_create(100, 100, RGB);
    assert(image.pixels != NULL);

    cloned = image_clone(&image);
    assert(cloned.width == 100);
    assert(cloned.height == 100);
    assert(cloned.bpp == RGB);
    assert(cloned.pixels != NULL);

    free(image.pixels);
    free(cloned.pixels);
    TEST_END
}

/**
 * Verify that cloning an image with width and height greater than the allowed
 * maxima produces a zeroed image.
 *
 * Creates an RGB image, inflates its width and height beyond
 * MAX_WIDTH/MAX_HEIGHT, and asserts that image_clone returns an image with
 * width 0, height 0, bpp 0, and NULL pixels.
 */
void test_image_clone_large_image(void) {
    TEST_BEGIN
    image_t image, cloned;

    image = image_create(100, 100, RGB);
    image.width = MAX_WIDTH + 1;
    image.height = MAX_HEIGHT + 1;
    assert(image.pixels != NULL);

    cloned = image_clone(&image);
    assert(cloned.width == 0);
    assert(cloned.height == 0);
    assert(cloned.bpp == 0);
    assert(cloned.pixels == NULL);

    free(image.pixels);
    TEST_END
}

/**
 * Test image_clone copies pixel data correctly.
 */
void test_image_clone_copies_pixel_data(void) {
    TEST_BEGIN
    image_t image = image_create(10, 10, RGB);
    assert(image.pixels != NULL);

    /* Set some pixel values */
    image_putpixel(&image, 5, 5, 111, 222, 133, 255);

    image_t cloned = image_clone(&image);
    assert(cloned.pixels != NULL);

    /* Verify cloned pixel data matches */
    unsigned char r, g, b, a;
    image_getpixel(&cloned, 5, 5, &r, &g, &b, &a);
    assert(r == 111 && g == 222 && b == 133);

    /* Verify buffers are independent */
    assert(image.pixels != cloned.pixels);

    free(image.pixels);
    free(cloned.pixels);
    TEST_END
}

/**
 * Verify that trying to clear NULL image will return NULL_IMAGE_POINTER
 * and no memory will be accessed.
 */
void test_image_clear_null_image(void) {
    TEST_BEGIN
    int result = image_clear(NULL);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

/**
 * Verify that trying to clear image without pixels allocated will return
 * NULL_PIXELS_POINTER and no memory will be accessed.
 */
void test_image_clear_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    result = image_clear(&image);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

/**
 * Verify clearing proper image with pixels allocated.
 */
void test_image_clear_proper_image(void) {
    TEST_BEGIN
    image_t image;
    int     result;
    int     i;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_clear(&image);
    assert(result == OK);

    for (i = 0; i < 100 * 100; i++) {
        assert(image.pixels[i] == 0);
    }

    free(image.pixels);
    TEST_END
}

/**
 * Verify image_putpixel returns NULL_IMAGE_POINTER when called with a NULL
 * image pointer.
 */
void test_image_putpixel_null_image(void) {
    TEST_BEGIN
    int result = image_putpixel(NULL, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

/**
 * Verify image_putpixel reports a NULL_PIXELS_POINTER error when the image's
 * pixels pointer is NULL.
 */
void test_image_putpixel_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    result = image_putpixel(&image, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

/**
 * Verify that image_putpixel rejects negative coordinates.
 *
 * Creates a 100x100 grayscale image and asserts that calling image_putpixel
 * with a negative x or y coordinate returns INVALID_COORDINATES.
 */
void test_image_putpixel_negative_coordinates(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_putpixel(&image, -1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    result = image_putpixel(&image, 0, -1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Verify that image_putpixel rejects coordinates outside the image bounds.
 *
 * Creates a 100x100 grayscale image and asserts that calls to image_putpixel
 * with x > 99 or y > 99 return INVALID_COORDINATES.
 */
void test_image_putpixel_coordinates_outside_range(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_putpixel(&image, 100 + 1, 1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    result = image_putpixel(&image, 1, 100 + 1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Test that image_putpixel writes exactly three RGB components into a 1x1 RGB
 * image.
 *
 * Creates a 1x1 RGB image, sets the pixel with values (1, 2, 3, 4), and
 * asserts that the image's pixel buffer contains the three RGB components {1,
 * 2, 3}; frees pixels.
 */
void test_image_putpixel_rgb_image(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[3] = {1, 2, 3};
    int           result;

    image = image_create(1, 1, RGB);
    assert(image.pixels != NULL);

    result = image_putpixel(&image, 0, 0, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 3) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test that image_putpixel writes exactly four RGBA components into a 1x1 RGBA
 * image.
 *
 * Creates a 1x1 RGBA image, sets the pixel with values (1, 2, 3, 4), and
 * asserts that the image's pixel buffer contains the four RGBA components {1,
 * 2, 3, 4}; frees pixels.
 */
void test_image_putpixel_rgba_image(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[4] = {1, 2, 3, 4};
    int           result;

    image = image_create(1, 1, RGBA);
    assert(image.pixels != NULL);

    result = image_putpixel(&image, 0, 0, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 4) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test that image_putpixel writes exactly one grayscale component into a 1x1
 * grayscale image.
 *
 * Creates a 1x1 grayscale image, sets the pixel with values (0, 0, 0, 40), and
 * asserts that the image's pixel buffer contains the one grayscale component.
 * Repeats these steps with different pixel color.
 */
void test_image_putpixel_grayscale_image(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(1, 1, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_putpixel(&image, 0, 0, 0, 0, 0, 40);
    assert(result == OK);
    assert(image.pixels[0] == 0);

    result = image_putpixel(&image, 0, 0, 10, 20, 30, 40);
    assert(result == OK);
    assert(image.pixels[0] == 18);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that image_putpixel_max reports a NULL_IMAGE_POINTER error when
 * given a NULL image pointer.
 */
void test_image_putpixel_max_null_image(void) {
    TEST_BEGIN
    int result = image_putpixel_max(NULL, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

/**
 * Verifies that image_putpixel_max reports a NULL_PIXELS_POINTER error when
 * given an image without pixels allocated.
 */
void test_image_putpixel_max_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    result = image_putpixel_max(&image, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

/**
 * Verify that image_putpixel_max rejects negative coordinates.
 *
 * Creates a 100x100 grayscale image and asserts that calling
 * image_putpixel_max with a negative x or y coordinate returns
 * INVALID_COORDINATES.
 */
void test_image_putpixel_max_negative_coordinates(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_putpixel_max(&image, -1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    result = image_putpixel_max(&image, 0, -1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Verify that image_putpixel_max rejects coordinates outside the image bounds.
 *
 * Creates a 100x100 grayscale image and asserts that calls to image_putpixel_max
 * with x > 99 or y > 99 return INVALID_COORDINATES.
 */
void test_image_putpixel_max_coordinates_outside_range(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_putpixel_max(&image, 100 + 1, 1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    result = image_putpixel_max(&image, 1, 100 + 1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

void test_image_putpixel_max_rgb_image(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[3] = {1, 2, 3};
    int           result;

    image = image_create(1, 1, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_putpixel_max(&image, 0, 0, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 3) == 0);

    result = image_putpixel_max(&image, 0, 0, 0, 0, 0, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 3) == 0);

    free(image.pixels);
    TEST_END
}

void test_image_putpixel_max_rgba_image(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[4] = {1, 2, 3, 4};
    int           result;

    image = image_create(1, 1, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_putpixel_max(&image, 0, 0, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 4) == 0);

    /* writing lower values must not overwrite previous values */
    result = image_putpixel_max(&image, 0, 0, 0, 0, 0, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 4) == 0);

    /* alpha is always overwritten by image_putpixel_max regardless of value */
    unsigned char expected_lower_alpha[4] = {1, 2, 3, 0};
    result = image_putpixel_max(&image, 0, 0, 0, 0, 0, 0);
    assert(result == OK);
    assert(memcmp((void *)expected_lower_alpha, (void *)image.pixels, 4) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Verify image_putpixel_max writes correct grayscale values for GRAYSCALE images.
 *
 * Creates a 1x1 grayscale image, clears it, calls image_putpixel_max with
 * different component values and verifies the stored grayscale byte matches
 * the expected results (first call leaves 0, second call produces value 18).
 */
void test_image_putpixel_max_grayscale_image(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(1, 1, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_putpixel_max(&image, 0, 0, 0, 0, 0, 40);
    assert(result == OK);
    assert(image.pixels[0] == 0);

    result = image_putpixel_max(&image, 0, 0, 10, 20, 30, 40);
    assert(result == OK);
    assert(image.pixels[0] == 18);

    free(image.pixels);
    TEST_END
}

void test_image_getpixel_null_image(void) {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result = image_getpixel(NULL, 0, 0, &r, &g, &b, &a);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

void test_image_getpixel_image_without_pixels() {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result;
    image_t       image;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    result = image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

void test_image_getpixel_negative_coordinates() {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result;
    image_t       image;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_getpixel(&image, -1, 0, &r, &g, &b, &a);
    assert(result == INVALID_COORDINATES);

    result = image_getpixel(&image, 0, -1, &r, &g, &b, &a);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Verify image_getpixel reports invalid coordinates for positions outside image bounds.
 *
 * Creates a 100×100 grayscale image and asserts that requesting a pixel at x == 101 or y == 101
 * returns INVALID_COORDINATES.
 */
void test_image_getpixel_coordinates_outside_range() {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result;
    image_t       image;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_getpixel(&image, 100 + 1, 0, &r, &g, &b, &a);
    assert(result == INVALID_COORDINATES);

    result = image_getpixel(&image, 0, 100 + 1, &r, &g, &b, &a);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies image_getpixel returns NULL_COLOR_COMPONENT_POINTER when any color component pointer is NULL.
 *
 * The test invokes image_getpixel on a valid image while passing NULL for each of the color component output
 * pointers (r, g, b, a) in turn and asserts the function returns the NULL_COLOR_COMPONENT_POINTER error code.
 */
void test_image_getpixel_null_color_component() {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result;
    image_t       image;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    result = image_getpixel(&image, 0, 0, NULL, &g, &b, &a);
    assert(result == NULL_COLOR_COMPONENT_POINTER);

    result = image_getpixel(&image, 0, 0, &r, NULL, &b, &a);
    assert(result == NULL_COLOR_COMPONENT_POINTER);

    result = image_getpixel(&image, 0, 0, &r, &g, NULL, &a);
    assert(result == NULL_COLOR_COMPONENT_POINTER);

    result = image_getpixel(&image, 0, 0, &r, &g, &b, NULL);
    assert(result == NULL_COLOR_COMPONENT_POINTER);

    free(image.pixels);
    TEST_END
}

void test_image_getpixel_rgb_image() {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result;
    image_t       image;

    image = image_create(100, 100, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(result == OK);
    assert(r == 0);
    assert(g == 0);
    assert(b == 0);
    assert(a == 255);
    image_putpixel(&image, 0, 0, 1, 2, 3, 4);
    result = image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(result == OK);
    assert(r == 1);
    assert(g == 2);
    assert(b == 3);
    assert(a == 255);
    free(image.pixels);

    TEST_END
}

/**
 * Test retrieval of RGBA pixel components.
 *
 * Creates a 100×100 RGBA image, verifies that a cleared pixel returns 0,0,0,0,
 * writes a pixel with components (1,2,3,4), verifies those components are read back,
 * and releases the image pixel buffer.
 */
void test_image_getpixel_rgba_image() {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result;
    image_t       image;

    image = image_create(100, 100, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(result == OK);
    assert(r == 0);
    assert(g == 0);
    assert(b == 0);
    assert(a == 0);
    image_putpixel(&image, 0, 0, 1, 2, 3, 4);
    result = image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(result == OK);
    assert(r == 1);
    assert(g == 2);
    assert(b == 3);
    assert(a == 4);
    free(image.pixels);
    TEST_END
}

void test_image_getpixel_grayscale_image() {
    TEST_BEGIN
    unsigned char r, g, b, a;
    int           result;
    image_t       image;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(result == OK);
    assert(r == 0);
    assert(g == 0);
    assert(b == 0);
    assert(a == 255);
    image_putpixel(&image, 0, 0, 1, 2, 3, 4);
    result = image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(result == OK);
    assert(r == 1);
    assert(g == 1);
    assert(b == 1);
    assert(a == 255);
    free(image.pixels);
    TEST_END
}

/**
 * Verify that drawing a horizontal line on a NULL image reports a NULL image pointer error.
 *
 * Asserts that calling image_hline with a NULL image pointer returns NULL_IMAGE_POINTER.
 */
void test_image_hline_null_image(void) {
    TEST_BEGIN
    int result = image_hline(NULL, 0, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

/**
 * Verifies that drawing a horizontal line on an image with no pixel buffer reports a NULL pixels error.
 *
 * Creates an image struct with valid dimensions and bpp but NULL `pixels`, calls `image_hline`, and
 * asserts that the function returns `NULL_PIXELS_POINTER`.
 */
void test_image_hline_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    result = image_hline(&image, 0, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

/**
 * Tests drawing horizontal lines that are partially visible within an image.
 *
 * Creates and clears a 100x100 grayscale image, then verifies that
 * `image_hline` returns `OK` when a line extends beyond the image's
 * horizontal bounds but still intersects the visible area. Covers endpoints
 * outside the left and right edges.
 */
void test_image_hline_partially_visible(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* x1 is negative, but line is partially visible */
    result = image_hline(&image, -1, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x2 is negative, but line is partially visible */
    result = image_hline(&image, 0, -1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x1 is too large, but line is partially visible */
    result = image_hline(&image, 100 + 1, 1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x2 is too large, but line is partially visible */
    result = image_hline(&image, 0, 100 + 1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* both x coordinates are outside image area, but line is partially visible */
    result = image_hline(&image, -1, 100 + 1, 0, 0, 0, 0, 0);
    assert(result == OK);

    free(image.pixels);
    TEST_END
}

/**
 * Verify image_hline reports INVALID_COORDINATES when any coordinate is negative.
 *
 * Creates a 100x100 grayscale image, clears it, and asserts that image_hline
 * rejects negative x1, x2, and/or y values across several combinations.
 */
void test_image_hline_negative_coordinates(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* x1 and x2 are negative */
    result = image_hline(&image, -1, -1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* y is negative */
    result = image_hline(&image, 0, 0, -1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* all coordinates are negative */
    result = image_hline(&image, -1, -1, -1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that image_hline rejects coordinates outside the image bounds.
 *
 * Creates a 100×100 grayscale image and asserts that image_hline returns
 * INVALID_COORDINATES when:
 *  - x1 is greater than the image width - 1,
 *  - x2 is greater than the image width - 1,
 *  - both x1 and x2 are greater than the image width - 1,
 *  - y is greater than the image height - 1.
 *
 * The test allocates and frees the image pixel buffer and uses assertions to
 * validate expected return codes.
 */
void test_image_hline_coordinates_outside_range(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    /* x1 and x2 are too large */
    result = image_hline(&image, 100 + 1, 100 + 1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* y is too large */
    result = image_hline(&image, 1, 2, 100 + 1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a horizontal line on a 1x1 RGB image.
 *
 * Verifies that calling image_hline on a 1x1 RGB image writes the provided RGB components
 * into the single pixel and returns OK; frees the image pixels after the check.
 */
void test_image_hline_rgb_image_1x1(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[3] = {100, 150, 200};
    int           result;

    image = image_create(1, 1, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_hline(&image, 0, 0, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 3) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a horizontal RGB line across the first row of a 2x2 image.
 *
 * Creates a 2x2 RGB image, clears it, draws a horizontal line from x=0 to x=1 at y=0
 * with color components R=100, G=150, B=200 (alpha provided but ignored for RGB),
 * and verifies the pixel buffer layout: the first two pixels contain the RGB values
 * and the remaining pixels remain zeroed.
 */
void test_image_hline_rgb_image_2x2(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[12] = {100, 150, 200, 100, 150, 200, 0, 0, 0, 0, 0, 0};
    int           result;

    image = image_create(2, 2, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_hline(&image, 0, 1, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 12) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test that drawing a horizontal line on a 1x1 RGBA image writes the provided RGBA values to the single pixel.
 *
 * Creates a 1x1 RGBA image, clears it, draws a horizontal line covering the single pixel with RGBA(100,150,200,250),
 * and asserts the operation returns OK and the image pixel buffer matches the expected bytes.
 */
void test_image_hline_rgba_image_1x1(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[4] = {100, 150, 200, 250};
    int           result;

    image = image_create(1, 1, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_hline(&image, 0, 0, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 4) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a horizontal RGBA line across the first row of a 2x2 image.
 *
 * Creates a 2x2 RGBA image, clears it, draws a horizontal line from x=0 to x=1 at y=0
 * with color components R=100, G=150, B=200, A=250, and verifies the pixel buffer layout:
 * the first two pixels contain the RGBA values and the remaining pixels remain zeroed.
 */
void test_image_hline_rgba_image_2x2(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[16] = {100, 150, 200, 250, 100, 150, 200, 250, 0, 0, 0, 0, 0, 0, 0, 0};
    int           result;

    image = image_create(2, 2, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_hline(&image, 0, 1, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 16) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that drawing a horizontal line on a 1x1 grayscale image writes the expected single pixel value.
 *
 * Creates a 1x1 grayscale image, clears it, draws a horizontal line at y=0 from x=0 to x=0 with provided color components,
 * and asserts that the image's single pixel matches the expected grayscale value.
 */
void test_image_hline_grayscale_image_1x1(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[1] = {1};
    int           result;

    image = image_create(1, 1, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_hline(&image, 0, 0, 0, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 1) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that drawing a horizontal line on a 2x2 grayscale image writes the expected pixel values.
 *
 * Creates a 2x2 grayscale image, clears it, draws a horizontal span across the first row, and asserts
 * that the pixels in the affected span are set to the expected grayscale values while other pixels remain unchanged.
 */
void test_image_hline_grayscale_image_2x2(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[4] = {1, 1, 0, 0};
    int           result;

    image = image_create(2, 2, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_hline(&image, 0, 1, 0, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 4) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test image_hline with swapped x coordinates (x1 > x2).
 */
void test_image_hline_swapped_coordinates(void) {
    TEST_BEGIN
    image_t image = image_create(10, 10, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Draw horizontal line with x1 > x2 */
    int result = image_hline(&image, 8, 2, 5, 255, 128, 64, 255);
    assert(result == OK);

    /* Verify pixels are set along the line */
    unsigned char r, g, b, a;
    image_getpixel(&image, 5, 5, &r, &g, &b, &a);
    assert(r == 255 && g == 128 && b == 64);

    free(image.pixels);
    TEST_END
}

/**
 * Verify that drawing a vertical line on a NULL image reports a NULL image pointer error.
 *
 * Asserts that calling image_vline with a NULL image pointer returns NULL_IMAGE_POINTER.
 */
void test_image_vline_null_image(void) {
    TEST_BEGIN
    int result = image_vline(NULL, 0, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

/**
 * Verifies that drawing a vertical line on an image with no pixel buffer reports a NULL pixels error.
 *
 * Creates an image struct with valid dimensions and bpp but NULL `pixels`, calls `image_vline`, and
 * asserts that the function returns `NULL_PIXELS_POINTER`.
 */
void test_image_vline_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    result = image_vline(&image, 0, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

/**
 * Verify image_vline reports INVALID_COORDINATES when any coordinate is negative.
 *
 * Creates a 100x100 grayscale image, clears it, and asserts that image_vline
 * rejects negative x, y1, and/or y2 values across several combinations.
 */
void test_image_vline_negative_coordinates(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* x is negative */
    result = image_vline(&image, -1, 0, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* x and y1 are negative */
    result = image_vline(&image, -1, -1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* all coordinates are negative */
    result = image_vline(&image, -1, -1, -1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Tests drawing vertical lines that are partially visible within an image.
 *
 * Creates and clears a 100x100 grayscale image, then verifies that
 * `image_vline` returns `OK` when a line extends beyond the image's
 * horizontal bounds but still intersects the visible area. Covers endpoints
 * outside the left and right edges.
 */
void test_image_vline_partially_visible(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* y1 is negative, but line is partially visible */
    result = image_vline(&image, 0, -1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y2 is negative, but line is partially visible */
    result = image_vline(&image, 0, 0, -1, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 is too large, but line is partially visible */
    result = image_vline(&image, 0, 100 + 1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y2 is too large, but line is partially visible */
    result = image_vline(&image, 1, 2, 100 + 1, 0, 0, 0, 0);
    assert(result == OK);

    /* both y coordinates are outside image area, but line is partially visible */
    result = image_vline(&image, 0, -1, 100 + 1, 0, 0, 0, 0);
    assert(result == OK);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that image_vline rejects coordinates outside the image bounds.
 *
 * Creates a 100×100 grayscale image and asserts that image_vline returns
 * INVALID_COORDINATES when:
 *  - x is greater than the image width - 1,
 *  - y1 is greater than the image height - 1,
 *  - y2 is greater than the image height - 1.
 *
 * The test allocates and frees the image pixel buffer and uses assertions to
 * validate expected return codes.
 */
void test_image_vline_coordinates_outside_range(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    /* x is too large */
    result = image_vline(&image, 100 + 1, 1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* x and y1 are too large */
    result = image_vline(&image, 100 + 1, 100 + 1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a vertical line on a 1x1 RGB image.
 *
 * Verifies that calling image_vline on a 1x1 RGB image writes the provided RGB components
 * into the single pixel and returns OK; frees the image pixels after the check.
 */
void test_image_vline_rgb_image_1x1(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[3] = {100, 150, 200};
    int           result;

    image = image_create(1, 1, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_vline(&image, 0, 0, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 3) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a vertical RGB line across the first row of a 2x2 image.
 *
 * Creates a 2x2 RGB image, clears it, draws a vertical line from y=0 to y=1 at x=0
 * with color components R=100, G=150, B=200 (alpha provided but ignored for RGB),
 * and verifies the pixel buffer layout: the first two pixels contain the RGB values
 * and the remaining pixels remain zeroed.
 */
void test_image_vline_rgb_image_2x2(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[12] = {100, 150, 200, 0, 0, 0, 100, 150, 200, 0, 0, 0};
    int           result;

    image = image_create(2, 2, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_vline(&image, 0, 0, 1, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 12) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test that drawing a vertical line on a 1x1 RGBA image writes the provided RGBA values to the single pixel.
 *
 * Creates a 1x1 RGBA image, clears it, draws a vertical line covering the single pixel with RGBA(100,150,200,250),
 * and asserts the operation returns OK and the image pixel buffer matches the expected bytes.
 */
void test_image_vline_rgba_image_1x1(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[4] = {100, 150, 200, 250};
    int           result;

    image = image_create(1, 1, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_vline(&image, 0, 0, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 4) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a vertical RGBA line across the first row of a 2x2 image.
 *
 * Creates a 2x2 RGBA image, clears it, draws a vertical line from x=0 to x=1 at y=0
 * with color components R=100, G=150, B=200, A=250, and verifies the pixel buffer layout:
 * the first two pixels contain the RGBA values and the remaining pixels remain zeroed.
 */
void test_image_vline_rgba_image_2x2(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[16] = {100, 150, 200, 250, 0, 0, 0, 0, 100, 150, 200, 250, 0, 0, 0, 0};
    int           result;

    image = image_create(2, 2, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_vline(&image, 0, 0, 1, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 16) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that drawing a vertical line on a 1x1 grayscale image writes the expected single pixel value.
 *
 * Creates a 1x1 grayscale image, clears it, draws a vertical line at y=0 from x=0 to x=0 with provided color components,
 * and asserts that the image's single pixel matches the expected grayscale value.
 */
void test_image_vline_grayscale_image_1x1(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[1] = {1};
    int           result;

    image = image_create(1, 1, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_vline(&image, 0, 0, 0, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 1) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that drawing a vertical line on a 2x2 grayscale image writes the expected pixel values.
 *
 * Creates a 2x2 grayscale image, clears it, draws a vertical span across the first row, and asserts
 * that the pixels in the affected span are set to the expected grayscale values while other pixels remain unchanged.
 */
void test_image_vline_grayscale_image_2x2(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[4] = {1, 0, 1, 0};
    int           result;

    image = image_create(2, 2, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_vline(&image, 0, 0, 1, 1, 2, 3, 4);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 4) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test image_vline with swapped y coordinates (y1 > y2).
 */
void test_image_vline_swapped_coordinates(void) {
    TEST_BEGIN
    image_t image = image_create(10, 10, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Draw vertical line with y1 > y2 */
    int result = image_vline(&image, 5, 8, 2, 255, 128, 64, 255);
    assert(result == OK);

    /* Verify pixels are set along the line */
    unsigned char r, g, b, a;
    image_getpixel(&image, 5, 5, &r, &g, &b, &a);
    assert(r == 255 && g == 128 && b == 64);

    free(image.pixels);
    TEST_END
}

/**
 * Verify that drawing a line on a NULL image reports a NULL image pointer error.
 *
 * Asserts that calling image_line with a NULL image pointer returns NULL_IMAGE_POINTER.
 */
void test_image_line_null_image(void) {
    TEST_BEGIN
    int result = image_line(NULL, 0, 0, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

/**
 * Verifies that drawing a line on an image with no pixel buffer reports a NULL pixels error.
 *
 * Creates an image struct with valid dimensions and bpp but NULL `pixels`, calls `image_line`, and
 * asserts that the function returns `NULL_PIXELS_POINTER`.
 */
void test_image_line_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image.width = 100;
    image.height = 100;
    image.bpp = 1;
    image.pixels = NULL;

    result = image_line(&image, 0, 0, 0, 0, 0, 0, 0, 0);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

/**
 * Verify image_line reports INVALID_COORDINATES when any coordinate is negative.
 *
 * Creates a 100x100 grayscale image, clears it, and asserts that image_line
 * rejects negative x1, y1, x2, and/or y2 values across several combinations.
 */
void test_image_line_negative_coordinates(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* x1 is negative, but x2 is zero */
    result = image_line(&image, -1, 0, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x1 is negative, but x2 is positive */
    result = image_line(&image, -1, 0, 1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x2 is negative, but x1 is zero */
    result = image_line(&image, 0, 0, -1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x2 is negative, but x1 is positive */
    result = image_line(&image, 1, 0, -1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x1 and x2 are negative */
    result = image_line(&image, -1, 0, -1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* y1 is negative, but y2 is zero */
    result = image_line(&image, 0, -1, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 is negative, but y2 is positive */
    result = image_line(&image, 0, -1, 0, 1, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 and y2 are negative */
    result = image_line(&image, 0, -1, 0, -1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* all coordinates are negative */
    result = image_line(&image, -1, -1, -1, -1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that image_line rejects coordinates outside the image bounds.
 *
 * Creates a 100×100 grayscale image and asserts that image_line returns
 * INVALID_COORDINATES when:
 *  - x1 is greater than the image width - 1,
 *  - x2 is greater than the image width - 1,
 *  - y1 is greater than the image height - 1,
 *  - y2 is greater than the image height - 1.
 *
 * The test allocates and frees the image pixel buffer and uses assertions to
 * validate expected return codes.
 */
void test_image_line_coordinates_outside_range(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    /* x1 is too large, but x2 is zero */
    result = image_line(&image, 100 + 1, 0, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x1 is too large, but x2 is within range */
    result = image_line(&image, 100 + 1, 0, 1, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* x1 and x2 are too large */
    result = image_line(&image, 100 + 1, 0, 100 + 1, 0, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    /* y1 is too large, but y2 is zero */
    result = image_line(&image, 1, 100 + 1, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 is too large, but y2 is positive */
    result = image_line(&image, 1, 100 + 1, 0, 1, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 and y2 are too large */
    result = image_line(&image, 1, 100 + 1, 0, 100 + 1, 0, 0, 0, 0);
    assert(result == INVALID_COORDINATES);

    free(image.pixels);
    TEST_END
}

/**
 * Verifies that image_line does not reject drawing lines that cross the image
 * area.
 *
 * Creates a 100×100 grayscale image and asserts that image_line returns OK in
 * all 'crossing the area' situations.
 *
 * The test allocates and frees the image pixel buffer and uses assertions to
 * validate expected return codes.
 */
void test_image_line_crossing_coordinates(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);

    /* cross from top to bottom */
    result = image_line(&image, 50, -1000, 50, 1000, 0, 0, 0, 0);
    assert(result == OK);

    /* cross from bottom to top */
    result = image_line(&image, 50, 1000, 50, -1000, 0, 0, 0, 0);
    assert(result == OK);

    /* cross from left to right */
    result = image_line(&image, -1000, 50, 1000, 50, 0, 0, 0, 0);
    assert(result == OK);

    /* cross from right to left */
    result = image_line(&image, 1000, 50, -1000, 50, 0, 0, 0, 0);
    assert(result == OK);

    free(image.pixels);
    TEST_END
}

/**
 * Tests drawing lines that are partially visible within an image.
 *
 * Creates and clears a 100x100 grayscale image, then verifies that
 * `image_line` returns `OK` when a line extends beyond the image's
 * horizontal bounds but still intersects the visible area. Covers endpoints
 * outside the left and right edges.
 */
void test_image_line_partially_visible(void) {
    TEST_BEGIN
    image_t image;
    int     result;

    image = image_create(100, 100, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* y1 is negative, but line is partially visible */
    result = image_line(&image, 0, -1, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y2 is negative, but line is partially visible */
    result = image_line(&image, 0, 0, 0, -1, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 is too large, but line is partially visible */
    result = image_line(&image, 0, 100 + 1, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y2 is too large, but line is partially visible */
    result = image_line(&image, 1, 2, 1, 100 + 1, 0, 0, 0, 0);
    assert(result == OK);

    /* both y coordinates are outside image area, but line is partially visible */
    result = image_line(&image, 0, -1, 0, 100 + 1, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 is negative, but line is partially visible */
    result = image_line(&image, 0, -1, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y2 is negative, but line is partially visible */
    result = image_line(&image, 0, 0, 0, -1, 0, 0, 0, 0);
    assert(result == OK);

    /* y1 is too large, but line is partially visible */
    result = image_line(&image, 0, 100 + 1, 0, 0, 0, 0, 0, 0);
    assert(result == OK);

    /* y2 is too large, but line is partially visible */
    result = image_line(&image, 1, 2, 0, 100 + 1, 0, 0, 0, 0);
    assert(result == OK);

    /* both y coordinates are outside image area, but line is partially visible */
    result = image_line(&image, 0, -1, 0, 100 + 1, 0, 0, 0, 0);
    assert(result == OK);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a line on a 1x1 RGB image.
 *
 * Verifies that calling image_line on a 1x1 RGB image writes the provided RGB components
 * into the single pixel and returns OK; frees the image pixels after the check.
 */
void test_image_line_rgb_image_1x1(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected[3] = {100, 150, 200};
    int           result;

    image = image_create(1, 1, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    result = image_line(&image, 0, 0, 0, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected, (void *)image.pixels, 3) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test drawing a RGB line across the 2x2 image.
 *
 * Creates a 2x2 RGB image, clears it, draws horizontal, vertical, and
 * diagonal lines with color components R=100, G=150, B=200 (alpha provided
 * but ignored for RGB), and verifies the pixel buffer layout.
 */
void test_image_line_rgb_image_2x2(void) {
    TEST_BEGIN
    image_t       image;
    unsigned char expected_v1[12] = {100, 150, 200, 0, 0, 0, 100, 150, 200, 0, 0, 0};
    unsigned char expected_v2[12] = {0, 0, 0, 100, 150, 200, 0, 0, 0, 100, 150, 200};
    unsigned char expected_h1[12] = {100, 150, 200, 100, 150, 200, 0, 0, 0, 0, 0, 0};
    unsigned char expected_h2[12] = {0, 0, 0, 0, 0, 0, 100, 150, 200, 100, 150, 200};
    unsigned char expected_d1[12] = {100, 150, 200, 0, 0, 0, 0, 0, 0, 100, 150, 200};
    unsigned char expected_d2[12] = {0, 0, 0, 100, 150, 200, 100, 150, 200, 0, 0, 0};
    int           result;

    image = image_create(2, 2, RGB);
    assert(image.pixels != NULL);

    /* horizontal line for y1=y2=0 */
    image_clear(&image);
    result = image_line(&image, 0, 0, 1, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected_h1, (void *)image.pixels, 12) == 0);

    /* horizontal line for y1=y2=1 */
    image_clear(&image);
    result = image_line(&image, 0, 1, 1, 1, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected_h2, (void *)image.pixels, 12) == 0);

    /* vertical line for x1=x2=0 */
    image_clear(&image);
    result = image_line(&image, 0, 0, 0, 1, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected_v1, (void *)image.pixels, 12) == 0);

    /* vertical line for x1=x2=1 */
    image_clear(&image);
    result = image_line(&image, 1, 0, 1, 1, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected_v2, (void *)image.pixels, 12) == 0);

    /* diagonal line from (0,0) to (1,1) */
    image_clear(&image);
    result = image_line(&image, 0, 0, 1, 1, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected_d1, (void *)image.pixels, 12) == 0);

    /* diagonal line from (0,1) to (1,0) */
    image_clear(&image);
    result = image_line(&image, 0, 1, 1, 0, 100, 150, 200, 250);
    assert(result == OK);
    assert(memcmp((void *)expected_d2, (void *)image.pixels, 12) == 0);

    free(image.pixels);
    TEST_END
}

/**
 * Test image_line with single pixel (start == end).
 */
void test_image_line_single_pixel(void) {
    TEST_BEGIN
    image_t image = image_create(10, 10, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Draw a "line" of a single pixel */
    int result = image_line(&image, 5, 5, 5, 5, 255, 128, 64, 255);
    assert(result == OK);

    /* Verify the pixel is set */
    unsigned char r, g, b, a;
    image_getpixel(&image, 5, 5, &r, &g, &b, &a);
    assert(r == 255 && g == 128 && b == 64);

    free(image.pixels);
    TEST_END
}

/**
 * Test that image_line_aa returns NULL_IMAGE_POINTER when given a NULL image.
 */
void test_image_line_aa_null_image(void) {
    TEST_BEGIN
    int result = image_line_aa(NULL, 0, 0, 10, 10, 255, 255, 255, 255);
    assert(result == NULL_IMAGE_POINTER);
    TEST_END
}

/**
 * Test that image_line_aa returns NULL_PIXELS_POINTER when image has no pixels.
 */
void test_image_line_aa_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 100;
    image.height = 100;
    image.bpp = RGBA;
    image.pixels = NULL;

    int result = image_line_aa(&image, 0, 0, 10, 10, 255, 255, 255, 255);
    assert(result == NULL_PIXELS_POINTER);
    TEST_END
}

/**
 * Test that image_line_aa returns INVALID_IMAGE_TYPE for non-RGBA images.
 */
void test_image_line_aa_invalid_image_type(void) {
    TEST_BEGIN
    image_t image = image_create(100, 100, RGB);
    assert(image.pixels != NULL);

    int result = image_line_aa(&image, 0, 0, 10, 10, 255, 255, 255, 255);
    assert(result == INVALID_IMAGE_TYPE);

    free(image.pixels);
    TEST_END
}

/**
 * Test that image_line_aa handles vertical lines correctly (delegates to image_vline).
 */
void test_image_line_aa_vertical_line(void) {
    TEST_BEGIN
    image_t image = image_create(10, 10, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    int result = image_line_aa(&image, 5, 2, 5, 8, 255, 128, 64, 255);
    assert(result == OK);

    /* Verify some pixels are set along the vertical line */
    unsigned char r, g, b, a;
    image_getpixel(&image, 5, 5, &r, &g, &b, &a);
    assert(r == 255 && g == 128 && b == 64);

    free(image.pixels);
    TEST_END
}

/**
 * Test that image_line_aa handles horizontal lines correctly (delegates to image_hline).
 */
void test_image_line_aa_horizontal_line(void) {
    TEST_BEGIN
    image_t image = image_create(10, 10, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    int result = image_line_aa(&image, 2, 5, 8, 5, 255, 128, 64, 255);
    assert(result == OK);

    /* Verify some pixels are set along the horizontal line */
    unsigned char r, g, b, a;
    image_getpixel(&image, 5, 5, &r, &g, &b, &a);
    assert(r == 255 && g == 128 && b == 64);

    free(image.pixels);
    TEST_END
}

/**
 * Test that image_line_aa draws diagonal lines with anti-aliasing.
 */
void test_image_line_aa_diagonal_line(void) {
    TEST_BEGIN
    image_t image = image_create(20, 20, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    int result = image_line_aa(&image, 2, 2, 18, 10, 255, 0, 0, 255);
    assert(result == OK);

    /* Verify anti-aliased split coverage on neighboring pixels */
    unsigned char r1, g1, b1, a1;
    unsigned char r2, g2, b2, a2;
    assert(image_getpixel(&image, 3, 2, &r1, &g1, &b1, &a1) == OK);
    assert(image_getpixel(&image, 3, 3, &r2, &g2, &b2, &a2) == OK);
    assert(r1 > 0 && r1 < 255);
    assert(r2 > 0 && r2 < 255);

    free(image.pixels);
    TEST_END
}

/**
 * Test image_line_aa with coordinates outside bounds (edge case).
 */
void test_image_line_aa_out_of_bounds(void) {
    TEST_BEGIN
    image_t image = image_create(10, 10, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    int result = image_line_aa(&image, 0, 0, 20, 20, 255, 0, 0, 255);
    assert(result == OK);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter_smooth_3x3_block with NULL image.
 */
void test_filter_smooth_3x3_block_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_smooth_3x3_block(NULL);
    TEST_END
}

/**
 * Test filter_smooth_3x3_block with image without pixels.
 */
void test_filter_smooth_3x3_block_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;

    /* Should not crash */
    filter_smooth_3x3_block(&image);
    TEST_END
}

/**
 * Test filter_smooth_3x3_block on a small RGB image.
 */
void test_filter_smooth_3x3_block_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);

    /* Set center pixel to white, surrounded by black */
    image_clear(&image);
    image_putpixel(&image, 2, 2, 255, 255, 255, 255);

    filter_smooth_3x3_block(&image);

    /* Center pixel should be smoothed (average of 1 white + 8 black = ~28) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 28 && g == 28 && b == 28);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter on RGBA image to ensure alpha channel handling.
 */
void test_filter_smooth_3x3_block_rgba_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGBA);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set center pixel with specific alpha */
    image_putpixel(&image, 2, 2, 255, 255, 255, 128);

    filter_smooth_3x3_block(&image);

    /* Verify filter was applied and alpha is set to 255 (opaque) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(a == 255); /* Filters set alpha to 255 */

    free(image.pixels);
    TEST_END
}

/**
 * Test filter on grayscale image.
 */
void test_filter_smooth_3x3_block_grayscale_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set center pixel to white */
    image_putpixel(&image, 2, 2, 255, 255, 255, 255);

    filter_smooth_3x3_block(&image);

    /* Center pixel should be smoothed */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 28); /* (255*1 + 0*8) / 9 = 28 */

    free(image.pixels);
    TEST_END
}

/**
 * Test that filters preserve border pixels unchanged.
 */
void test_filter_smooth_3x3_preserves_border_pixels(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set a border pixel to a specific value */
    image_putpixel(&image, 0, 0, 123, 45, 67, 255);

    filter_smooth_3x3_block(&image);

    /* Border pixel should remain unchanged (kernel doesn't cover it) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(r == 123 && g == 45 && b == 67);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter_smooth_3x3_gauss with NULL image.
 */
void test_filter_smooth_3x3_gauss_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_smooth_3x3_gauss(NULL);
    TEST_END
}

/**
 * Test filter_smooth_3x3_gauss with image without pixels.
 */
void test_filter_smooth_3x3_gauss_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;

    /* Should not crash */
    filter_smooth_3x3_gauss(&image);
    TEST_END
}

/**
 * Test filter_smooth_3x3_gauss on a small RGB image.
 */
void test_filter_smooth_3x3_gauss_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);

    /* Set center pixel to white, surrounded by black */
    image_clear(&image);
    image_putpixel(&image, 2, 2, 255, 255, 255, 255);

    filter_smooth_3x3_gauss(&image);

    /* Center pixel should be smoothed with Gaussian weights */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 63 && g == 63 && b == 63); /* 255*4/16 = 63 */

    free(image.pixels);
    TEST_END
}

/**
 * Test filter_smooth_3x3_gauss on a small RGBA image.
 */
void test_filter_smooth_3x3_gauss_rgba_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGBA);
    assert(image.pixels != NULL);

    /* Set center pixel to white, surrounded by black */
    image_clear(&image);
    image_putpixel(&image, 2, 2, 255, 255, 255, 128);

    filter_smooth_3x3_gauss(&image);

    /* Center pixel should be smoothed with Gaussian weights */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 63 && g == 63 && b == 63); /* 255*4/16 = 63 */
    assert(a == 255);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter on grayscale image.
 */
void test_filter_smooth_3x3_gauss_grayscale_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set center pixel to white */
    image_putpixel(&image, 2, 2, 255, 255, 255, 255);

    filter_smooth_3x3_gauss(&image);

    /* Center pixel should be smoothed */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 63);
    assert(g == 63);
    assert(b == 63);

    free(image.pixels);
    TEST_END
}

/**
 * Test that filters preserve border pixels unchanged.
 */
void test_filter_smooth_3x3_gauss_preserves_border_pixels(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set a border pixel to a specific value */
    image_putpixel(&image, 0, 0, 123, 45, 67, 255);

    filter_smooth_3x3_gauss(&image);

    /* Border pixel should remain unchanged (kernel doesn't cover it) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(r == 123 && g == 45 && b == 67);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter_sharpen_3x3 with NULL image.
 */
void test_filter_sharpen_3x3_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_sharpen_3x3(NULL);
    TEST_END
}

/**
 * Test filter_sharpen_3x3 with image without pixels.
 */
void test_filter_sharpen_3x3_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;

    /* Should not crash */
    filter_sharpen_3x3(&image);
    TEST_END
}

/**
 * Test filter_sharpen_3x3 on a small RGB image.
 */
void test_filter_sharpen_3x3_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);

    /* Create a simple gradient */
    image_clear(&image);
    image_putpixel(&image, 2, 2, 100, 100, 100, 255);
    image_putpixel(&image, 1, 2, 50, 50, 50, 255);
    image_putpixel(&image, 3, 2, 50, 50, 50, 255);
    image_putpixel(&image, 2, 1, 50, 50, 50, 255);
    image_putpixel(&image, 2, 3, 50, 50, 50, 255);

    filter_sharpen_3x3(&image);

    /* Center pixel should be sharpened: 5*100 + 4*(-50) = 300 */
    /* Clamped to 255 */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 255 && g == 255 && b == 255);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter_sharpen_3x3 on a small RGBA image.
 */
void test_filter_sharpen_3x3_rgba_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGBA);
    assert(image.pixels != NULL);

    /* Create a simple gradient */
    image_clear(&image);
    image_putpixel(&image, 2, 2, 100, 100, 100, 255);
    image_putpixel(&image, 1, 2, 50, 50, 50, 255);
    image_putpixel(&image, 3, 2, 50, 50, 50, 255);
    image_putpixel(&image, 2, 1, 50, 50, 50, 255);
    image_putpixel(&image, 2, 3, 50, 50, 50, 255);

    filter_sharpen_3x3(&image);

    /* Center pixel should be sharpened: 5*100 + 4*(-50) = 300 */
    /* Clamped to 255 */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 255 && g == 255 && b == 255);
    assert(a == 255);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter on grayscale image.
 */
void test_filter_sharpen_3x3_grayscale_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, GRAYSCALE);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set center pixel to white */
    image_putpixel(&image, 2, 2, 255, 255, 255, 255);

    filter_sharpen_3x3(&image);

    /* Center pixel should be sharpened */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    assert(r == 255);
    assert(g == 255);
    assert(b == 255);

    free(image.pixels);
    TEST_END
}

/**
 * Test that filters preserve border pixels unchanged.
 */
void test_filter_sharpen_3x3_preserves_border_pixels(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set a border pixel to a specific value */
    image_putpixel(&image, 0, 0, 123, 45, 67, 255);

    filter_sharpen_3x3(&image);

    /* Border pixel should remain unchanged (kernel doesn't cover it) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(r == 123 && g == 45 && b == 67);

    free(image.pixels);
    TEST_END
}

/**
 * Verify that filter_edge_detection_3x3_1 does not crash when called with a NULL image.
 */
void test_filter_edge_detection_3x3_1_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_edge_detection_3x3_1(NULL);
    TEST_END
}

/**
 * Test filter_edge_detection_3x3_1 with image without pixels.
 */
void test_filter_edge_detection_3x3_1_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;
    filter_edge_detection_3x3_1(&image);
    TEST_END
}

/**
 * Test filter_edge_detection_3x3_1 on a simple edge.
 */
void test_filter_edge_detection_3x3_1_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);

    /* Create a vertical edge */
    image_clear(&image);
    for (int y = 0; y < 5; y++) {
        image_putpixel(&image, 1, y, 255, 255, 255, 255);
        image_putpixel(&image, 3, y, 255, 255, 255, 255);
    }

    filter_edge_detection_3x3_1(&image);

    /* Edge should be detected at center pixel */
    unsigned char r, g, b, a;
    image_getpixel(&image, 2, 2, &r, &g, &b, &a);
    /* Result depends on implementation details */

    free(image.pixels);
    TEST_END
}

/**
 * Test that filters preserve border pixels unchanged.
 */
void test_filter_edge_detection_3x3_1_preserves_border_pixels(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set a border pixel to a specific value */
    image_putpixel(&image, 0, 0, 123, 45, 67, 255);

    filter_edge_detection_3x3_1(&image);

    /* Border pixel should remain unchanged (kernel doesn't cover it) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(r == 123 && g == 45 && b == 67);

    free(image.pixels);
    TEST_END
}

/**
 * Test filter_edge_detection_3x3_2 with NULL image.
 */
void test_filter_edge_detection_3x3_2_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_edge_detection_3x3_2(NULL);
    TEST_END
}

/**
 * Verify that filter_edge_detection_3x3_2 safely handles an image with no pixel buffer.
 *
 * Constructs an image_t with width and height set to 10, bpp set to RGB, and pixels set to NULL,
 * then invokes filter_edge_detection_3x3_2 to ensure it handles the missing pixel buffer without error.
 */
void test_filter_edge_detection_3x3_2_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;
    filter_edge_detection_3x3_2(&image);
    TEST_END
}

/**
 * Exercises filter_edge_detection_3x3_2 on a small RGB image to verify it completes without crashing.
 *
 * Creates a 5x5 RGB image, clears it, runs the filter, and ensures the call finishes successfully.
 */
void test_filter_edge_detection_3x3_2_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    filter_edge_detection_3x3_2(&image);

    /* Should complete without crashing */
    free(image.pixels);
    TEST_END
}

/**
 * Test that filters preserve border pixels unchanged.
 */
void test_filter_edge_detection_3x3_2_preserves_border_pixels(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set a border pixel to a specific value */
    image_putpixel(&image, 0, 0, 123, 45, 67, 255);

    filter_edge_detection_3x3_2(&image);

    /* Border pixel should remain unchanged (kernel doesn't cover it) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(r == 123 && g == 45 && b == 67);

    free(image.pixels);
    TEST_END
}

/**
 * Ensure filter_edge_detection_3x3_3 safely handles a NULL image without crashing.
 */
void test_filter_edge_detection_3x3_3_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_edge_detection_3x3_3(NULL);
    TEST_END
}

/**
 * Checks that filter_edge_detection_3x3_3 safely handles an image whose pixel buffer is NULL.
 *
 * Constructs an image with valid width, height, and RGB bpp but a NULL pixels pointer, then calls
 * filter_edge_detection_3x3_3 to ensure the function does not crash or exhibit undefined behavior.
 */
void test_filter_edge_detection_3x3_3_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;
    filter_edge_detection_3x3_3(&image);
    TEST_END
}

/**
 * Test filter_edge_detection_3x3_3 doesn't crash.
 */
void test_filter_edge_detection_3x3_3_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    filter_edge_detection_3x3_3(&image);

    /* Should complete without crashing */
    free(image.pixels);
    TEST_END
}

/**
 * Test that filters preserve border pixels unchanged.
 */
void test_filter_edge_detection_3x3_3_preserves_border_pixels(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    /* Set a border pixel to a specific value */
    image_putpixel(&image, 0, 0, 123, 45, 67, 255);

    filter_edge_detection_3x3_3(&image);

    /* Border pixel should remain unchanged (kernel doesn't cover it) */
    unsigned char r, g, b, a;
    image_getpixel(&image, 0, 0, &r, &g, &b, &a);
    assert(r == 123 && g == 45 && b == 67);

    free(image.pixels);
    TEST_END
}

/**
 * Ensure filter_horizontal_edge_detection_3x3 safely handles a NULL image without crashing.
 */
void test_filter_horizontal_edge_detection_3x3_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_horizontal_edge_detection_3x3(NULL);
    TEST_END
}

/**
 * Checks that filter_horizontal_edge_detection_3x3 safely handles an image whose pixel buffer is NULL.
 *
 * Constructs an image with valid width, height, and RGB bpp but a NULL pixels pointer, then calls
 * filter_horizontal_edge_detection_3x3 to ensure the function does not crash or exhibit undefined behavior.
 */
void test_filter_horizontal_edge_detection_3x3_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;
    filter_horizontal_edge_detection_3x3(&image);
    TEST_END
}

/**
 * Test filter_horizontal_edge_detection_3x3 doesn't crash.
 */
void test_filter_horizontal_edge_detection_3x3_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    filter_horizontal_edge_detection_3x3(&image);

    /* Should complete without crashing */
    free(image.pixels);
    TEST_END
}

/**
 * Ensure filter_vertical_edge_detection_3x3 safely handles a NULL image without crashing.
 */
void test_filter_vertical_edge_detection_3x3_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_vertical_edge_detection_3x3(NULL);
    TEST_END
}

/**
 * Checks that filter_vertical_edge_detection_3x3 safely handles an image whose pixel buffer is NULL.
 *
 * Constructs an image with valid width, height, and RGB bpp but a NULL pixels pointer, then calls
 * filter_vertical_edge_detection_3x3 to ensure the function does not crash or exhibit undefined behavior.
 */
void test_filter_vertical_edge_detection_3x3_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;
    filter_vertical_edge_detection_3x3(&image);
    TEST_END
}

/**
 * Test filter_vertical_edge_detection_3x3 doesn't crash.
 */
void test_filter_vertical_edge_detection_3x3_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    filter_vertical_edge_detection_3x3(&image);

    /* Should complete without crashing */
    free(image.pixels);
    TEST_END
}

/**
 * Ensure filter_horizontal_sobel_operator_3x3 safely handles a NULL image without crashing.
 */
void test_filter_horizontal_sobel_operator_3x3_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_horizontal_sobel_operator_3x3(NULL);
    TEST_END
}

/**
 * Checks that filter_horizontal_sobel_operator_3x3 safely handles an image whose pixel buffer is NULL.
 *
 * Constructs an image with valid width, height, and RGB bpp but a NULL pixels pointer, then calls
 * filter_horizontal_sobel_operator_3x3 to ensure the function does not crash or exhibit undefined behavior.
 */
void test_filter_horizontal_sobel_operator_3x3_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;
    filter_horizontal_sobel_operator_3x3(&image);
    TEST_END
}

/**
 * Test filter_horizontal_sobel_operator_3x3 doesn't crash.
 */
void test_filter_horizontal_sobel_operator_3x3_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    filter_horizontal_sobel_operator_3x3(&image);

    /* Should complete without crashing */
    free(image.pixels);
    TEST_END
}

/**
 * Ensure filter_vertical_sobel_operator_3x3 safely handles a NULL image without crashing.
 */
void test_filter_vertical_sobel_operator_3x3_null_image(void) {
    TEST_BEGIN
    /* Should not crash */
    filter_vertical_sobel_operator_3x3(NULL);
    TEST_END
}

/**
 * Checks that filter_vertical_sobel_operator_3x3 safely handles an image whose pixel buffer is NULL.
 *
 * Constructs an image with valid width, height, and RGB bpp but a NULL pixels pointer, then calls
 * filter_vertical_sobel_operator_3x3 to ensure the function does not crash or exhibit undefined behavior.
 */
void test_filter_vertical_sobel_operator_3x3_image_without_pixels(void) {
    TEST_BEGIN
    image_t image;
    image.width = 10;
    image.height = 10;
    image.bpp = RGB;
    image.pixels = NULL;
    filter_vertical_sobel_operator_3x3(&image);
    TEST_END
}

/**
 * Test filter_vertical_sobel_operator_3x3 doesn't crash.
 */
void test_filter_vertical_sobel_operator_3x3_rgb_image(void) {
    TEST_BEGIN
    image_t image = image_create(5, 5, RGB);
    assert(image.pixels != NULL);
    image_clear(&image);

    filter_vertical_sobel_operator_3x3(&image);

    /* Should complete without crashing */
    free(image.pixels);
    TEST_END
}

/**
 * Test composite_horizontal_interlace with NULL images.
 */
void test_composite_horizontal_interlace_null_images(void) {
    TEST_BEGIN
    image_t image = image_create(4, 4, RGB);
    assert(image.pixels != NULL);

    /* Should not crash with NULL inputs */
    composite_horizontal_interlace(NULL, &image, &image);
    composite_horizontal_interlace(&image, NULL, &image);
    composite_horizontal_interlace(&image, &image, NULL);

    free(image.pixels);
    TEST_END
}

/**
 * Test composite_horizontal_interlace with images without pixels.
 */
void test_composite_horizontal_interlace_images_without_pixels(void) {
    TEST_BEGIN
    image_t image1, image2, dest;
    image1.width = 4;
    image1.height = 4;
    image1.bpp = RGB;
    image1.pixels = NULL;
    image2 = image1;
    dest = image1;

    /* Should not crash */
    composite_horizontal_interlace(&image1, &image2, &dest);
    TEST_END
}

/**
 * Test composite_horizontal_interlace with mismatched dimensions.
 */
void test_composite_horizontal_interlace_mismatched_dimensions(void) {
    TEST_BEGIN
    image_t image1 = image_create(4, 4, RGB);
    image_t image2 = image_create(4, 5, RGB);
    image_t dest = image_create(4, 4, RGB);
    assert(image1.pixels != NULL && image2.pixels != NULL && dest.pixels != NULL);

    /* Should not crash with mismatched dimensions */
    composite_horizontal_interlace(&image1, &image2, &dest);

    free(image1.pixels);
    free(image2.pixels);
    free(dest.pixels);
    TEST_END
}

/**
 * Test composite_horizontal_interlace with valid inputs.
 */
void test_composite_horizontal_interlace_valid(void) {
    TEST_BEGIN
    image_t image1 = image_create(4, 4, RGB);
    image_t image2 = image_create(4, 4, RGB);
    image_t dest = image_create(4, 4, RGB);
    assert(image1.pixels != NULL && image2.pixels != NULL && dest.pixels != NULL);

    /* Fill image1 with red, image2 with blue */
    for (unsigned int y = 0; y < 4; y++) {
        for (unsigned int x = 0; x < 4; x++) {
            image_putpixel(&image1, x, y, 255, 0, 0, 255);
            image_putpixel(&image2, x, y, 0, 0, 255, 255);
        }
    }

    composite_horizontal_interlace(&image1, &image2, &dest);

    /* Check interlacing: odd columns should be red, even columns should be blue */
    unsigned char r, g, b, a;
    image_getpixel(&dest, 0, 0, &r, &g, &b, &a);
    assert(r == 0 && g == 0 && b == 255); /* Even column (0) -> image2 */
    image_getpixel(&dest, 1, 0, &r, &g, &b, &a);
    assert(r == 255 && g == 0 && b == 0); /* Odd column (1) -> image1 */

    free(image1.pixels);
    free(image2.pixels);
    free(dest.pixels);
    TEST_END
}

/**
 * Test composite_vertical_interlace with valid inputs.
 */
void test_composite_vertical_interlace_valid(void) {
    TEST_BEGIN
    image_t image1 = image_create(4, 4, RGB);
    image_t image2 = image_create(4, 4, RGB);
    image_t dest = image_create(4, 4, RGB);
    assert(image1.pixels != NULL && image2.pixels != NULL && dest.pixels != NULL);

    /* Fill image1 with red, image2 with blue */
    for (unsigned int y = 0; y < 4; y++) {
        for (unsigned int x = 0; x < 4; x++) {
            image_putpixel(&image1, x, y, 255, 0, 0, 255);
            image_putpixel(&image2, x, y, 0, 0, 255, 255);
        }
    }

    composite_vertical_interlace(&image1, &image2, &dest);

    /* Check interlacing: odd rows should be red, even rows should be blue */
    unsigned char r, g, b, a;
    image_getpixel(&dest, 0, 0, &r, &g, &b, &a);
    assert(r == 0 && g == 0 && b == 255); /* Even row (0) -> image2 */
    image_getpixel(&dest, 0, 1, &r, &g, &b, &a);
    assert(r == 255 && g == 0 && b == 0); /* Odd row (1) -> image1 */

    free(image1.pixels);
    free(image2.pixels);
    free(dest.pixels);
    TEST_END
}

/**
 * Test composite_checkberboard_interlace with valid inputs.
 */
void test_composite_checkerboard_interlace_valid(void) {
    TEST_BEGIN
    image_t image1 = image_create(4, 4, RGB);
    image_t image2 = image_create(4, 4, RGB);
    image_t dest = image_create(4, 4, RGB);
    assert(image1.pixels != NULL && image2.pixels != NULL && dest.pixels != NULL);

    /* Fill image1 with red, image2 with blue */
    for (unsigned int y = 0; y < 4; y++) {
        for (unsigned int x = 0; x < 4; x++) {
            image_putpixel(&image1, x, y, 255, 0, 0, 255);
            image_putpixel(&image2, x, y, 0, 0, 255, 255);
        }
    }

    composite_checkberboard_interlace(&image1, &image2, &dest);

    /* Check checkerboard pattern: (0,0) should be blue, (1,0) should be red, (0,1) should be red */
    unsigned char r, g, b, a;
    image_getpixel(&dest, 0, 0, &r, &g, &b, &a);
    assert(r == 0 && g == 0 && b == 255); /* (0+0)%2=0 XOR 0%2=0 = 0 -> image2 */
    image_getpixel(&dest, 1, 0, &r, &g, &b, &a);
    assert(r == 255 && g == 0 && b == 0); /* (1+0)%2=1 XOR 0%2=0 = 1 -> image1 */
    image_getpixel(&dest, 0, 1, &r, &g, &b, &a);
    assert(r == 255 && g == 0 && b == 0); /* (0+1)%2=0 XOR 1%2=1 = 1 -> image1 */

    free(image1.pixels);
    free(image2.pixels);
    free(dest.pixels);
    TEST_END
}

/**
 * Test composite_blend with NULL images.
 */
void test_composite_blend_null_images(void) {
    TEST_BEGIN
    image_t image = image_create(4, 4, RGB);
    assert(image.pixels != NULL);

    /* Should not crash with NULL inputs */
    composite_blend(NULL, &image, &image);
    composite_blend(&image, NULL, &image);
    composite_blend(&image, &image, NULL);

    free(image.pixels);
    TEST_END
}

/**
 * Test composite_blend with valid inputs.
 */
void test_composite_blend_valid(void) {
    TEST_BEGIN
    image_t image1 = image_create(2, 2, RGB);
    image_t image2 = image_create(2, 2, RGB);
    image_t dest = image_create(2, 2, RGB);
    assert(image1.pixels != NULL && image2.pixels != NULL && dest.pixels != NULL);

    /* Fill image1 with red (255,0,0), image2 with blue (0,0,255) */
    for (unsigned int y = 0; y < 2; y++) {
        for (unsigned int x = 0; x < 2; x++) {
            image_putpixel(&image1, x, y, 255, 0, 0, 255);
            image_putpixel(&image2, x, y, 0, 0, 255, 255);
        }
    }

    composite_blend(&image1, &image2, &dest);

    /* Blended result should be (127, 0, 127) */
    unsigned char r, g, b, a;
    image_getpixel(&dest, 0, 0, &r, &g, &b, &a);
    assert(r == 127 && g == 0 && b == 127);

    free(image1.pixels);
    free(image2.pixels);
    free(dest.pixels);
    TEST_END
}

/**
 * Test composite operations preserve alpha channel in RGBA images.
 */
void test_composite_horizontal_interlace_rgba(void) {
    TEST_BEGIN
    image_t image1 = image_create(4, 4, RGBA);
    image_t image2 = image_create(4, 4, RGBA);
    image_t dest = image_create(4, 4, RGBA);
    assert(image1.pixels != NULL && image2.pixels != NULL && dest.pixels != NULL);

    /* Fill with different alpha values */
    for (unsigned int y = 0; y < 4; y++) {
        for (unsigned int x = 0; x < 4; x++) {
            image_putpixel(&image1, x, y, 255, 0, 0, 200);
            image_putpixel(&image2, x, y, 0, 0, 255, 100);
        }
    }

    composite_horizontal_interlace(&image1, &image2, &dest);

    /* Verify alpha is preserved */
    unsigned char r, g, b, a;
    image_getpixel(&dest, 0, 0, &r, &g, &b, &a);
    assert(a == 100); /* Even column -> image2 */
    image_getpixel(&dest, 1, 0, &r, &g, &b, &a);
    assert(a == 200); /* Odd column -> image1 */

    free(image1.pixels);
    free(image2.pixels);
    free(dest.pixels);
    TEST_END
}

/**
 * Run the complete image processing test suite in a deterministic order.
 *
 * Executes all unit tests covering image size, creation, cloning, clearing,
 * pixel writing (putpixel and putpixel_max), pixel reading (getpixel),
 * horizontal, vertical and general line drawing. Tests are invoked in grouped
 * sections to ensure predictable setup and teardown across cases.
 *
 * @return 0 on success.
 */
int main(void) {
    /* tests for function image_size() */
    test_image_size_null_image();
    test_image_size_valid_image();

    /* tests for function image_create() */
    test_image_create_zero_width();
    test_image_create_too_wide();
    test_image_create_zero_height();
    test_image_create_too_high();
    test_image_create_wrong_image_type();
    test_image_create_grayscale();
    test_image_create_rgb();
    test_image_create_rgba();
    test_image_create_max_dimensions();

    /* tests for function image_clone() */
    test_image_clone_null_image();
    test_image_clone_image_without_pixels();
    test_image_clone_proper_image();
    test_image_clone_large_image();
    test_image_clone_copies_pixel_data();

    /* tests for function image_clear() */
    test_image_clear_null_image();
    test_image_clear_image_without_pixels();
    test_image_clear_proper_image();

    /* tests for function image_putpixel */
    test_image_putpixel_null_image();
    test_image_putpixel_image_without_pixels();
    test_image_putpixel_negative_coordinates();
    test_image_putpixel_coordinates_outside_range();
    test_image_putpixel_rgb_image();
    test_image_putpixel_rgba_image();
    test_image_putpixel_grayscale_image();

    /* tests for function image_putpixel_max */
    test_image_putpixel_max_null_image();
    test_image_putpixel_max_image_without_pixels();
    test_image_putpixel_max_negative_coordinates();
    test_image_putpixel_max_coordinates_outside_range();
    test_image_putpixel_max_rgb_image();
    test_image_putpixel_max_rgba_image();
    test_image_putpixel_max_grayscale_image();

    /* tests for function image_getpixel */
    test_image_getpixel_null_image();
    test_image_getpixel_image_without_pixels();
    test_image_getpixel_negative_coordinates();
    test_image_getpixel_coordinates_outside_range();
    test_image_getpixel_null_color_component();
    test_image_getpixel_rgb_image();
    test_image_getpixel_rgba_image();
    test_image_getpixel_grayscale_image();

    /* tests for function image_hline */
    test_image_hline_null_image();
    test_image_hline_image_without_pixels();
    test_image_hline_negative_coordinates();
    test_image_hline_partially_visible();
    test_image_hline_coordinates_outside_range();
    test_image_hline_rgb_image_1x1();
    test_image_hline_rgb_image_2x2();
    test_image_hline_rgba_image_1x1();
    test_image_hline_rgba_image_2x2();
    test_image_hline_grayscale_image_1x1();
    test_image_hline_grayscale_image_2x2();
    test_image_hline_swapped_coordinates();

    /* tests for function image_vline */
    test_image_vline_null_image();
    test_image_vline_image_without_pixels();
    test_image_vline_negative_coordinates();
    test_image_vline_partially_visible();
    test_image_vline_coordinates_outside_range();
    test_image_vline_rgb_image_1x1();
    test_image_vline_rgb_image_2x2();
    test_image_vline_rgba_image_1x1();
    test_image_vline_rgba_image_2x2();
    test_image_vline_grayscale_image_1x1();
    test_image_vline_grayscale_image_2x2();
    test_image_vline_swapped_coordinates();

    /* tests for function image_line */
    test_image_line_null_image();
    test_image_line_image_without_pixels();
    test_image_line_negative_coordinates();
    test_image_line_coordinates_outside_range();
    test_image_line_crossing_coordinates();
    test_image_line_partially_visible();
    test_image_line_rgb_image_1x1();
    test_image_line_rgb_image_2x2();
    test_image_line_single_pixel();

    /* tests for function image_line_aa */
    test_image_line_aa_null_image();
    test_image_line_aa_image_without_pixels();
    test_image_line_aa_invalid_image_type();
    test_image_line_aa_vertical_line();
    test_image_line_aa_horizontal_line();
    test_image_line_aa_diagonal_line();
    test_image_line_aa_out_of_bounds();

    /* tests for filter functions */
    test_filter_smooth_3x3_block_null_image();
    test_filter_smooth_3x3_block_image_without_pixels();
    test_filter_smooth_3x3_block_rgb_image();
    test_filter_smooth_3x3_block_rgba_image();
    test_filter_smooth_3x3_block_grayscale_image();
    test_filter_smooth_3x3_preserves_border_pixels();

    test_filter_smooth_3x3_gauss_null_image();
    test_filter_smooth_3x3_gauss_image_without_pixels();
    test_filter_smooth_3x3_gauss_rgb_image();
    test_filter_smooth_3x3_gauss_rgba_image();
    test_filter_smooth_3x3_gauss_grayscale_image();
    test_filter_smooth_3x3_gauss_preserves_border_pixels();

    test_filter_sharpen_3x3_null_image();
    test_filter_sharpen_3x3_image_without_pixels();
    test_filter_sharpen_3x3_rgb_image();
    test_filter_sharpen_3x3_rgba_image();
    test_filter_sharpen_3x3_grayscale_image();
    test_filter_sharpen_3x3_preserves_border_pixels();

    test_filter_edge_detection_3x3_1_null_image();
    test_filter_edge_detection_3x3_1_image_without_pixels();
    test_filter_edge_detection_3x3_1_rgb_image();
    test_filter_edge_detection_3x3_1_preserves_border_pixels();

    test_filter_edge_detection_3x3_2_null_image();
    test_filter_edge_detection_3x3_2_image_without_pixels();
    test_filter_edge_detection_3x3_2_rgb_image();
    test_filter_edge_detection_3x3_2_preserves_border_pixels();

    test_filter_edge_detection_3x3_3_null_image();
    test_filter_edge_detection_3x3_3_image_without_pixels();
    test_filter_edge_detection_3x3_3_rgb_image();
    test_filter_edge_detection_3x3_3_preserves_border_pixels();

    test_filter_horizontal_edge_detection_3x3_null_image();
    test_filter_horizontal_edge_detection_3x3_image_without_pixels();
    test_filter_horizontal_edge_detection_3x3_rgb_image();

    test_filter_vertical_edge_detection_3x3_null_image();
    test_filter_vertical_edge_detection_3x3_image_without_pixels();
    test_filter_vertical_edge_detection_3x3_rgb_image();

    test_filter_horizontal_sobel_operator_3x3_null_image();
    test_filter_horizontal_sobel_operator_3x3_image_without_pixels();
    test_filter_horizontal_sobel_operator_3x3_rgb_image();

    test_filter_vertical_sobel_operator_3x3_null_image();
    test_filter_vertical_sobel_operator_3x3_image_without_pixels();
    test_filter_vertical_sobel_operator_3x3_rgb_image();

    /* tests for composite functions */
    test_composite_horizontal_interlace_null_images();
    test_composite_horizontal_interlace_images_without_pixels();
    test_composite_horizontal_interlace_mismatched_dimensions();
    test_composite_horizontal_interlace_valid();
    test_composite_horizontal_interlace_rgba();
    test_composite_vertical_interlace_valid();
    test_composite_checkerboard_interlace_valid();
    test_composite_blend_null_images();
    test_composite_blend_valid();

    return 0;
}
