#include <stdio.h>
#include <stdlib.h>
#include <string.h>
   


typedef struct Image {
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

void Image_ToGrayscale(Image *img)
{
    if (!img || !img->data || img->channels < 3) return;

    for (int i = 0; i < img->width * img->height; i++) {
        int idx = i * img->channels;
        // Используем весовые коэффициенты для лучшего восприятия глазом:
        // Серый = 0.299*R + 0.587*G + 0.114*B
        unsigned char gray = (unsigned char)(0.299f * img->data[idx] + 
                                            0.587f * img->data[idx+1] + 
                                            0.114f * img->data[idx+2]);
        
        img->data[idx] = img->data[idx+1] = img->data[idx+2] = gray;
    }

}

void Image_Threshould(Image *img,unsigned char limit){
    
    if (!img || !img->data || img->channels < 3) return;

    int total_bytes = img->width * img->height * img->channels;
    for (int i = 0; i < total_bytes; i++) {
        img->data[i] = (img->data[i] > limit) ? 255 : 0;

    }
}
