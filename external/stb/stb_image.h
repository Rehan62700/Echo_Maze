#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// STB Image stub implementation
typedef unsigned char stbi_uc;

// Function declarations
stbi_uc *stbi_load(char const *filename, int *x, int *y, int *comp, int req_comp);
void stbi_image_free(void *retval_from_stbi_load);
int stbi_set_flip_vertically_on_load(int flag_true_if_should_flip);

// Error handling
const char *stbi_failure_reason(void);

#ifdef __cplusplus
}
#endif

// Inline stub implementations
#ifdef STB_IMAGE_IMPLEMENTATION

#include <stdio.h>
#include <stdlib.h>

static const char* g_failure_reason = "STB Image stub - no actual loading";

stbi_uc *stbi_load(char const *filename, int *x, int *y, int *comp, int req_comp) {
    (void)filename; (void)req_comp;
    
    // Return a small dummy 1x1 pixel image
    if (x) *x = 1;
    if (y) *y = 1;
    if (comp) *comp = 4; // RGBA
    
    stbi_uc *data = (stbi_uc*)malloc(4); // 1x1 RGBA
    if (data) {
        data[0] = 255; // R
        data[1] = 255; // G  
        data[2] = 255; // B
        data[3] = 255; // A
    }
    
    printf("STB Image stub: Loaded dummy 1x1 image for %s\n", filename ? filename : "unknown");
    return data;
}

void stbi_image_free(void *retval_from_stbi_load) {
    free(retval_from_stbi_load);
}

int stbi_set_flip_vertically_on_load(int flag_true_if_should_flip) {
    (void)flag_true_if_should_flip;
    return 1; // Success
}

const char *stbi_failure_reason(void) {
    return g_failure_reason;
}

#endif // STB_IMAGE_IMPLEMENTATION