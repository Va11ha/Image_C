#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Для работы со строками (пути к файлам)

// Подключаем твою структуру и функции (предположим, они в image_lib.h)
#include "image_lib.h"

// Используем библиотеки stb для загрузки/сохранения
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int main() {
    const char *input_path = "input/photo.jpg";   // Где лежит оригинал
    const char *output_path = "output/negative.png"; // Куда сохраним

    int w, h, c;
    // 1. Загружаем данные из папки input
    unsigned char *raw_data = stbi_load(input_path, &w, &h, &c, 0);
    
    if (!raw_data) {
        printf("Ошибка: Не удалось найти файл в %s\n", input_path);
        return 1;
    }

    // 2. Упаковываем в твою структуру Image
    Image src;
    src.width = w;
    src.height = h;
    src.channels = c;
    src.data = raw_data;

    printf("Файл загружен: %dx%d\n", w, h);

    // 3. Вызываем твой Negative (который делает malloc внутри)
    Image *neg = Negative(&src);

    if (neg) {
        // 4. Сохраняем результат в папку output
        if (stbi_write_png(output_path, neg->width, neg->height, neg->channels, neg->data, neg->width * neg->channels)) {
            printf("Успех! Негатив сохранен в %s\n", output_path);
        } else {
            printf("Ошибка при сохранении файла.\n");
        }

        // 5. Чистим память твоей функцией
        Image_Free(&neg);
    }

    stbi_image_free(raw_data); // Чистим то, что загрузил stb_image
    return 0;
}