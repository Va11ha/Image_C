#ifndef IMAGE_OPS_H
#define IMAGE_OPS_H

typedef struct {
    int width;
    int height;
    int channels;
    unsigned char *data;
} Image;

void Image_Free(Image **img);
Image* Negative(Image *image);
Image* Image_ToGrayscale(Image *image);
Image* Image_Threshold(Image *image, unsigned char limit);
Image* Image_Resize(Image *image, float ratio);

#endif