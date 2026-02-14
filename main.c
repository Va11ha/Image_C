#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <stdio.h>
#include <stdlib.h>
#include "lib/image_ops.h"

int main() {
    // Создаём папки если их нет
    system("mkdir -p input output");
    
    const char *input_path = "input/test.jpg";
    const char *formats[] = {
        "output/negative.png",
        "output/grayscale.png",
        "output/threshold.png",
        "output/resized_50.png"
    };
    
    // Загружаем изображение
    int w, h, c;
    unsigned char *raw_data = stbi_load(input_path, &w, &h, &c, 0);
    if (!raw_data) {
        printf("❌ Ошибка: Не найден файл '%s'\n", input_path);
        printf("   Совет: Скачайте тестовое изображение:\n");
        printf("   wget -O input/test.jpg https://picsum.photos/400/300\n");
        return 1;
    }
    
    // Упаковываем в структуру
    Image src = {w, h, c, raw_data};
    printf("✅ Загружено: %dx%d, %d канала(ов)\n", w, h, c);
    
    // Тест 1: Негатив
    Image *img = Negative(&src);
    if (img && stbi_write_png(formats[0], img->width, img->height, img->channels, img->data, img->width * img->channels)) {
        printf("✅ Негатив сохранён: %s\n", formats[0]);
    }
    Image_Free(&img);
    
    // Тест 2: Серый
    img = Image_ToGrayscale(&src);
    if (img && stbi_write_png(formats[1], img->width, img->height, img->channels, img->data, img->width * img->channels)) {
        printf("✅ Серый сохранён: %s\n", formats[1]);
    }
    Image_Free(&img);
    
    // Тест 3: Порог
    img = Image_Threshold(&src, 128);
    if (img && stbi_write_png(formats[2], img->width, img->height, img->channels, img->data, img->width * img->channels)) {
        printf("✅ Порог сохранён: %s\n", formats[2]);
    }
    Image_Free(&img);
    
    // Тест 4: Изменение размера
    img = Image_Resize(&src, 0.5f);
    if (img && stbi_write_png(formats[3], img->width, img->height, img->channels, img->data, img->width * img->channels)) {
        printf("✅ Изменён размер (50%%): %s (%dx%d)\n", formats[3], img->width, img->height);
    }
    Image_Free(&img);
    
    stbi_image_free(raw_data);
    printf("\n🎉 Все тесты завершены! Результаты в папке 'output'\n");
    return 0;
}