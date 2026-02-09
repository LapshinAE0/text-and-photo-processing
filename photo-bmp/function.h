#include "get_opt.h"

#pragma pack(push, 1)
typedef struct BITMAPFILEHEADER{
    uint16_t bfType;      // Должно быть 'BM' (0x4D42)
    uint32_t bfSize;      // Размер всего файла в байтах
    uint16_t bfReserved1; // Зарезервировано (должно быть 0)
    uint16_t bfReserved2; // Зарезервировано (должно быть 0)
    uint32_t bfOffBits;   // Смещение до начала пикселей
} BITMAPFILEHEADER;

typedef struct BITMAPINFOHEADER{
    uint32_t biSize;          // Размер этой структуры (должен быть 40)
    int32_t  biWidth;         // Ширина в пикселях
    int32_t  biHeight;        // Высота в пикселях
    uint16_t biPlanes;        // Должно быть 1
    uint16_t biBitCount;      // Бит на пиксель (например, 24)
    uint32_t biCompression;   // Тип сжатия (0 — без сжатия)
    uint32_t biSizeImage;     // Размер пикселей в байтах
    int32_t  biXPelsPerMeter; // Горизонтальное разрешение
    int32_t  biYPelsPerMeter; // Вертикальное разрешение
    uint32_t biClrUsed;       // Кол-во использованных цветов
    uint32_t biClrImportant;  // Важные цвета
} BITMAPINFOHEADER;
#pragma pack(pop)

struct info_input_file{
    unsigned char* pixels;
    int width;
    int height;
    int row_size;
    BITMAPFILEHEADER file_header;
    BITMAPINFOHEADER info_header;
};


struct Point{
    int x;
    int y;
};

int read_input_file(char* input_filename, struct info_input_file* input_info);

int write_output_file(char* output_file, struct info_input_file* input_info);



void draw_pixel(unsigned char* pixels, int width, int height, int row_size, int px, int py, int R, int G, int B);

void draw_circle_paint_on(unsigned char* pixels, int width, int height, int row_size, int cx, int cy, int radius, int R, int G, int B);

void draw_circle_paint_off(unsigned char* pixels, int width, int height, int row_size, int cx, int cy, int radius, int thickness, int R, int G, int B);

void draw_line(unsigned char* pixels, int width, int height, int row_size, int thickness, int x0, int y0, int x1, int y1, int R, int G, int B);

void draw_pentagram(unsigned char* pixels, int width, int height, int row_size, int thickness, int x0, int y0, int radius, int R, int G, int B);

void area_reflection(unsigned char* pixels, int width, int height, int row_size, char axis, int x0, int y0, int x1, int y1);

void draw_extension(unsigned char** pixels, int* width, int height, int* row_size, int width_scale, int R, int G, int B);

void shift_photo(unsigned char* pixels, int width, int height, int row_size, int step, char* axis);

void comparison_two_pictures(unsigned char** pixels_1, unsigned char* pixels_2, int width, int height, int row_size, int R, int G, int B);

void draw_flip_squares_on_pictures(unsigned char** pixels, int width, int height, int row_size, char* orientation, int square_size);



int function_1(struct line_params* line);

int function_2(struct mirror_params* mirror);

int function_3(struct pentagram_params* pentagram);

int function_4(struct extension_params* ext);

int function_5(struct shift_params* shift);

int function_6(struct comparison_params* comparison);

int function_7(struct flip_squares_params* flip_squares);
