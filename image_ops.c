#include <stdlib.h>
#include "image_ops.h"

void Image_Free(Image **img) {
    if (img && *img) {
        free((*img)->data);
        free(*img);
        *img = NULL;
    }
}

Image* Negative(Image *image) {
    if (!image || !image->data) return NULL;
    
    Image *out = malloc(sizeof(Image));
    if (!out) return NULL;
    
    out->width = image->width;
    out->height = image->height;
    out->channels = image->channels;
    out->data = malloc(image->width * image->height * image->channels);
    if (!out->data) {
        free(out);
        return NULL;
    }
    
    int total = image->width * image->height * image->channels;
    for (int i = 0; i < total; i++) {
        out->data[i] = 255 - image->data[i];
    }
    return out;
}

Image* Image_ToGrayscale(Image *image) {
    if (!image || !image->data || image->channels < 3) return NULL;
    
    Image *out = malloc(sizeof(Image));
    if (!out) return NULL;
    
    out->width = image->width;
    out->height = image->height;
    out->channels = 1;
    out->data = malloc(image->width * image->height);
    if (!out->data) {
        free(out);
        return NULL;
    }
    
    for (int i = 0; i < image->width * image->height; i++) {
        int idx = i * image->channels;
        unsigned char gray = (unsigned char)(0.299f * image->data[idx] +
                                             0.587f * image->data[idx+1] +
                                             0.114f * image->data[idx+2]);
        out->data[i] = gray;
    }
    return out;
}

Image* Image_Threshold(Image *image, unsigned char limit) {
    if (!image || !image->data) return NULL;
    
    Image *out = malloc(sizeof(Image));
    if (!out) return NULL;
    
    out->width = image->width;
    out->height = image->height;
    out->channels = image->channels;
    out->data = malloc(image->width * image->height * image->channels);
    if (!out->data) {
        free(out);
        return NULL;
    }
    
    int total = image->width * image->height * image->channels;
    for (int i = 0; i < total; i++) {
        out->data[i] = (image->data[i] > limit) ? 255 : 0;
    }
    return out;
}

Image* Image_Resize(Image *image, float ratio) {
    if (!image || !image->data || ratio <= 0.0f) return NULL;
    
    int new_width = (int)(image->width * ratio);
    int new_height = (int)(image->height * ratio);
    if (new_width <= 0 || new_height <= 0) return NULL;
    
    Image *out = malloc(sizeof(Image));
    if (!out) return NULL;
    
    out->width = new_width;
    out->height = new_height;
    out->channels = image->channels;
    out->data = malloc(new_width * new_height * image->channels);
    if (!out->data) {
        free(out);
        return NULL;
    }
    
    for (int y = 0; y < new_height; y++) {
        for (int x = 0; x < new_width; x++) {
            int x_in = (int)(x / ratio);
            int y_in = (int)(y / ratio);
            if (x_in >= image->width) x_in = image->width - 1;
            if (y_in >= image->height) y_in = image->height - 1;
            
            for (int c = 0; c < image->channels; c++) {
                out->data[(y * new_width + x) * image->channels + c] =
                    image->data[(y_in * image->width + x_in) * image->channels + c];
            }
        }
    }
    return out;
}