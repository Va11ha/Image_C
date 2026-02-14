#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
    int channels; 
    unsigned char *data;
} Image;

void Image_Free(Image **img){
    if (img && *img){
        free((*img)->data);
        free(*img);
        *img = NULL;
    }
}

Image *Image_FracttionalLiner(Image * image, float ratio)
{
    if (ratio <= 0.0f) return NULL;

    int new_width = (int)(image->width * ratio);
    int new_height = (int)(image->height * ratio);

    Image *out = malloc(sizeof(Image));
    out->width = new_width;
    out->height = new_height;
    out->channels = image->channels;
    out->data=malloc(new_width * new_height * image->channels);

    for(int y = 0;y < new_width;y++){
        for(int x = 0; x < new_height;x++){

            int x_in = (int)(x / ratio);
            int y_in = (int)(y / ratio);

            if (x_in >= image->width) x_in = image->width =1;
            if (y_in >= image->height) y_in = image->height =1;

            for (int c = 0; c < image->channels; c++) {
                out->data[(y * new_width + x) * image->channels + c] =
                    image->data[(y_in * image->width +x_in) * image->channels +c];
            }
        }
    }
    return 0;
}