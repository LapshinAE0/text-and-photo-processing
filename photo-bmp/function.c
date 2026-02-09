#include "function.h"


int read_input_file(char* input_filename, struct info_input_file* input_info) {
    

    FILE* f = fopen(input_filename, "rb");
    if(!f) {
        fprintf(stderr, "Такого файла нету!\n");
        return 41;
    }


    fread(&input_info->file_header, sizeof(input_info->file_header), 1, f);
    fread(&input_info->info_header, sizeof(input_info->info_header), 1, f);

    if (input_info->file_header.bfType != 0x4D42) {
        fprintf(stderr, "Это не bmp!\n");
        fclose(f);
        return 41;
    }

    input_info->width = input_info->info_header.biWidth;
    input_info->height = abs(input_info->info_header.biHeight);
    input_info->row_size = (input_info->width * 3 + 3) & ~3;

    input_info->pixels = malloc(input_info->row_size * input_info->height);


    fseek(f, input_info->file_header.bfOffBits, SEEK_SET);
    for (int y = 0; y < input_info->height; y++) {
        fread(input_info->pixels + (input_info->height - 1 - y) * input_info->row_size, 1, input_info->row_size, f);
    }

    fclose(f);

    return 0;
}

int write_output_file(char* output_file, struct info_input_file* input_info) {
    FILE* out = fopen(output_file, "wb");
    if (!out) {
        perror("Не могу открыть выходной файл");
        return 41;
    }
    

    fwrite(&input_info->file_header, sizeof(input_info->file_header), 1, out);
    fwrite(&input_info->info_header, sizeof(input_info->info_header), 1, out);
    fseek(out, input_info->file_header.bfOffBits, SEEK_SET);
    for (int y = input_info->height - 1; y >= 0; y--) {
        fwrite(input_info->pixels + y * input_info->row_size, 1, input_info->row_size, out);
    }

    fclose(out);

    return 0;
}

/*
Сделано:
    рисование пискеля                                                 - draw_pixel                     - функция для курсовой
    рисование закрашенной окружности                                  - draw_circle_paint_on           - функция для курсовой
    рисование незакрашенной окружности                                - draw_circle_paint_off          - функция для курсовой
    рисование кольца                                                  - draw_circle_paint_off          - функция для курсовой
    рисование линии                                                   - draw_line                      - функция для курсовой
    рисовании пентаграммы                                             - draw_pentagram                 - функция для курсовой
    отражение участка                                                 - area_reflection                - функция для курсовой
    увеличении картинки в n цветными пикселями и переворот столбцов   - draw_extension                 - дополнительная функция
    смещение картинки                                                 - shift_photo                    - дополнительная функция
    сравнение двух картинок                                           - comparison_two_pictures        - дополнительная функция
    деление на квадраты как на шахматном поле и отражение             - draw_flip_squares_on_pictures  - дополнительная функция

*/

void draw_pixel(unsigned char* pixels, int width, int height, int row_size, int px, int py, int R, int G, int B) {
    if (px >= 0 && px < width && py >= 0 && py < height) {
        unsigned char* pixel = pixels + py * row_size + px * 3;
        pixel[0] = B;
        pixel[1] = G;
        pixel[2] = R;
    }
}

void draw_circle_paint_on(unsigned char* pixels, int width, int height, int row_size, int cx, int cy, int radius, int R, int G, int B) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                int px = cx + x;
                int py = cy + y;
                draw_pixel(pixels, width, height, row_size, px, py, R, G, B);
            }
        }
    }
}

void draw_circle_paint_off(unsigned char* pixels, int width, int height, int row_size, int cx, int cy, int radius, int thickness, int R, int G, int B) {
    int r_in = radius - (thickness + 1) / 2;
    int r_out = radius + thickness / 2;

    int r_out2 = r_out * r_out;
    int r_in2 = r_in * r_in;

    for (int y = cy - r_out; y <= cy + r_out; y++) {
        for (int x = cx - r_out; x <= cx + r_out; x++) {
            int dx = x - cx;
            int dy = y - cy;
            int dist2 = dx * dx + dy * dy;

            if (dist2 >= r_in2 && dist2 <= r_out2) {
                draw_pixel(pixels, width, height, row_size, x, y, R, G, B);
            }
        }
    }
}

void draw_line(unsigned char* pixels, int width, int height, int row_size, int thickness, int x0, int y0, int x1, int y1, int R, int G, int B) {



    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = (dx >= dy) ? (2 * dy - dx) : (2 * dx - dy);
    
    while(x0 != x1 || y0 != y1) {
        if(x0 + thickness / 2 >= 0 && x0 - thickness / 2 < width && y0 + thickness / 2 >= 0 && y0 - thickness / 2 < height) {
            draw_circle_paint_on(pixels, width, height, row_size, x0, y0, thickness / 2, R, G, B);
        }
        if(err >= 0) {
            if(dx >= dy) {
                y0 += sy;
                err -= 2 * dx;
            } else {
                x0 += sx;
                err -= 2 * dy;
            }
        }
        
        if(dx >= dy) {
            x0 += sx;
            err += 2 * dy;
        } else {
            y0 += sy;
            err += 2 * dx;
        }
        
    }
    if(x0 >= 0 && x0 < width && y0 >= 0 && y0 < height) {
        draw_circle_paint_on(pixels, width, height, row_size, x0, y0, thickness / 2, R, G, B);
    }
}

void draw_pentagram(unsigned char* pixels, int width, int height, int row_size, int thickness, int x0, int y0, int radius, int R, int G, int B) {


    draw_circle_paint_off(pixels, width, height, row_size, x0, y0, radius, thickness, R, G, B);

    struct Point points[5];
    

    for (int i = 0; i < 5; i++) {
        double angle = -M_PI / 2 + 2 * M_PI * i / 5;
        points[i].x = x0 + (radius) * cos(angle);
        points[i].y = y0 + (radius) * sin(angle);
    }
    

    for (int i = 0; i < 5; i++) {
        draw_line(pixels, width, height, row_size, thickness, points[i].x, points[i].y, points[(i+2) % 5].x, points[(i+2) % 5].y, R, G, B);
    }
    
}

void area_reflection(unsigned char* pixels, int width, int height, int row_size, char axis, int x0, int y0, int x1, int y1) {
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= width) x1 = width - 1;
    if (y1 >= height) y1 = height - 1;

    int bytes_per_pixel = 3;

    if (axis == 'x' || axis == 'X') {
        for (int y = y0; y <= y1; y++) {
            for (int x = x0; x <= (x0 + x1) / 2; x++) {
                int mirrored_x = x1 - (x - x0);
                
                for (int b = 0; b < bytes_per_pixel; b++) {
                    int offset_original = (y * row_size) + (x * bytes_per_pixel) + b;
                    int offset_mirrored = (y * row_size) + (mirrored_x * bytes_per_pixel) + b;
                    
                    unsigned char temp = pixels[offset_original];
                    pixels[offset_original] = pixels[offset_mirrored];
                    pixels[offset_mirrored] = temp;
                }
            }
        }
    }
    else {
        for (int x = x0; x <= x1; x++) {
            for (int y = y0; y <= (y0 + y1) / 2; y++) {
                int mirrored_y = y1 - (y - y0);
                
                for (int b = 0; b < bytes_per_pixel; b++) {
                    int offset_original = (y * row_size) + (x * bytes_per_pixel) + b;
                    int offset_mirrored = (mirrored_y * row_size) + (x * bytes_per_pixel) + b;
                    
                    unsigned char temp = pixels[offset_original];
                    pixels[offset_original] = pixels[offset_mirrored];
                    pixels[offset_mirrored] = temp;
                }
            }
        }
    }
}

void draw_extension(unsigned char** pixels, int* width, int height, int* row_size, int width_scale, int R, int G, int B) {
    int new_width = (*width) * width_scale;
    int new_row_size = (new_width * 3 + 3) & ~3;
    unsigned char* new_pixels = (unsigned char*)malloc(new_row_size * height);

    
    for(int y = 0; y < height; y++) {
        int x_original = 0;
        int flag_reverse = 1;

        for(int x_new = 0; x_new < new_width; x_new++) {
            if(flag_reverse % 2 == 0) {
                for(int c = 0; c < 3; c++) {
                    new_pixels[y * new_row_size + x_new * 3 + c] = (*pixels)[(height - y - 1) * (*row_size) + x_original * 3 + c];
                }

            } else {
                for(int c = 0; c < 3; c++) {
                    new_pixels[y * new_row_size + x_new * 3 + c] = (*pixels)[y * (*row_size) + x_original * 3 + c];
                }
            }
            

            for(int count = 1; count < width_scale; count++) {
                draw_pixel(new_pixels, new_width, height, new_row_size, ++x_new, y, R, G, B);
            }
            x_original++;
            flag_reverse++;
            
        }
    }
        


    /*
    int x_original = 0;
    //int flag_reverse = 0;

    for(int x_new = 0; x_new < new_width; x_new++) {
        for(int y = 0; y < height; y++) {

            for(int c = 0; c < 3; c++) {
                new_pixels[y * new_row_size + x_new * 3 + c] = (*pixels)[y * (*row_size) + x_original * 3 + c];
            }

            for(int count = 0; count < width_scale; count++) {
                draw_pixel(new_pixels, new_width, height, new_row_size, ++x_new, y, R, G, B);
            }

            x_new--;
            x_original++;
            //flag_reverse++;
        }
    }
    */

    /*
    for(int y = 0; y < (*height); y++) {
        for(int x_new = 0; x_new < new_width; x_new++) {
            int x_original = x_new % (*width);
            for(int c = 0; c < 3; c++) {
                new_pixels[y * new_row_size + x_new * 3 + c] = (*pixels)[y * (*row_size) + x_original * 3 + c];
            }
        }
    }

    int number_slice = 1;
    int count_reflection = 1;

    for(int x = 0; x < new_width; x++) {
        if((x % (*width)) == (*width) / width_scale){
            number_slice++;
        }

        if( (x % (*width))  >= (*width) / width_scale ) {

            for(int y = 0; y < (*height); y++) {
                draw_pixel(new_pixels, new_width, (*height), new_row_size, x, y, R, G, B);
            }
        }

        if( ((x % (*width))  < (*width) / width_scale) && number_slice % 2 == 0 ) {

            if(number_slice / 2 == count_reflection) {
                area_reflection(new_pixels, new_width, (*height), new_row_size, 'Y', x, 0, x + (*width) / width_scale, (*height));
                count_reflection++;
            }
        }
    }
    */

    free(*pixels);
    *pixels = new_pixels;
    *width = new_width;
    *row_size = new_row_size;
}

void shift_photo(unsigned char* pixels, int width, int height, int row_size, int step, char* axis) {
    unsigned char* new_pixels = malloc(row_size * height);
    memcpy(new_pixels, pixels, row_size * height);

    for(int x = 0; x < width; x++) {
        for(int y = 0; y < height; y++) {
            draw_pixel(pixels, width, height, row_size, x, y, 0, 0, 0);
        }
    }

    if(strcmp(axis, "x") == 0){
        step =  step % width;
        for(int x = 0; x < width; x++) {
            for(int y = 0; y < height; y++) {
                unsigned char* pixel = new_pixels + y * row_size + x * 3;
                if(x + step < width) {
                    draw_pixel(pixels, width, height, row_size, x + step, y, pixel[0], pixel[1], pixel[2]);
                } else {
                    draw_pixel(pixels, width, height, row_size, x + step - width, y, pixel[0], pixel[1], pixel[2]);
                }
            }
        }
    } else if(strcmp(axis, "y") == 0){
        step =  step % height;
        for(int x = 0; x < width; x++) {
            for(int y = 0; y < height; y++) {
                unsigned char* pixel = new_pixels + y * row_size + x * 3;
                if(y + step < height) {
                    draw_pixel(pixels, width, height, row_size, x, y + step, pixel[0], pixel[1], pixel[2]);
                } else {
                    draw_pixel(pixels, width, height, row_size, x, y + step - height, pixel[0], pixel[1], pixel[2]);
                }            
            }
        }
    } else {
        int step_x = step % width;
        int step_y = step % height;
        for(int x = 0; x < width; x++) {
            for(int y = 0; y < height; y++) {
                int new_x = x + step_x;
                int new_y = y + step_y;
                unsigned char* pixel = new_pixels + y * row_size + x * 3;
                if(new_x >= width) new_x -= width;
                if(new_y>= height) new_y -= height;
                draw_pixel(pixels, width, height, row_size, new_x, new_y, pixel[0], pixel[1], pixel[2]);
            }
        }
    }


    free(new_pixels);

}

void comparison_two_pictures(unsigned char** pixels_1, unsigned char* pixels_2, int width, int height, int row_size, int R, int G, int B) {
    unsigned char* new_pixels = (unsigned char*)malloc(row_size * height);
    int count = 0;
    for(int x = 0; x < width; x++) {
        for(int y = 0; y < height; y++) {
            int flag = 0;
            for(int c = 0; c < 3; c++) {
                if( (*pixels_1)[y * row_size + x * 3 + c] != pixels_2[y * row_size + x * 3 + c] ) {
                    flag = 1;
                }
            }
            
            if(flag == 0) {

                for(int c = 0; c < 3; c++) {
                    new_pixels[y * row_size + x * 3 + c] = (*pixels_1)[y * row_size + x * 3 + c];
                }

            } else{
                count++;
                draw_pixel(new_pixels, width, height, row_size, x, y, R, G, B);
            }
            
        }
    }
    printf("  Bad pixels:%d\n", count);
    free(*pixels_1);
    *pixels_1 = new_pixels;
}

void draw_flip_squares_on_pictures(unsigned char** pixels, int width, int height, int row_size, char* orientation, int square_size) {
    unsigned char* new_pixels = (unsigned char*)malloc(row_size * height);
    memcpy(new_pixels, *pixels, row_size * height);
    
    char flag = strcmp(orientation, "horizontal") == 0 ? 'x' : 'y';

    for(int y = 0; y < height; y += square_size) {
        for(int x = 0; x < width; x += square_size) {
            int x_square = x / square_size;
            int y_square = y / square_size;

            if ((y_square % 2 == 0 && x_square % 2 != 0) || (y_square % 2 != 0 && x_square % 2 == 0)) {
                
                area_reflection(new_pixels, width, height, row_size, flag, x, y, x + square_size - 1, y + square_size - 1);

            }
        }
    }


    free(*pixels);
    *pixels = new_pixels;
    
}



int function_1(struct line_params* line) {
    struct info_input_file* input_info = malloc(sizeof(struct info_input_file));

    if(read_input_file(line->input_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(line->input_file);
        free(line->output_file);
        return 41;
    }
    
    unsigned char* pixels = input_info->pixels;
    int width = input_info->width;
    int height = input_info->height;
    int row_size = input_info->row_size;
    int x0 = line->start_x;
    int y0 = line->start_y;
    int x1 = line->end_x;
    int y1 = line->end_y;
    int R = line->color_r;
    int G = line->color_g;
    int B = line->color_b;
    int thickness = line->thickness;

    


    draw_line(pixels, width, height, row_size, thickness, x0, y0, x1, y1, R, G, B);


    if(write_output_file(line->output_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(line->input_file);
        free(line->output_file);
        return 41;
    }


    free(input_info->pixels);
    free(input_info);
    free(line->input_file);
    free(line->output_file);

    return 0;
}

int function_2(struct mirror_params* mirror) {
    struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
    if(read_input_file(mirror->input_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(mirror->input_file);
        free(mirror->output_file);
        return 41;
    }
    
    unsigned char* pixels = input_info->pixels;
    int width = input_info->width;
    int height = input_info->height;
    int row_size = input_info->row_size;
    char axis = mirror->axis_par;
    int x0 = mirror->left_up_x;
    int y0 = mirror->left_up_y;
    int x1 = mirror->right_down_x;
    int y1 = mirror->right_down_y;

    area_reflection(pixels, width, height, row_size, axis, x0, y0, x1, y1);

    
    if(write_output_file(mirror->output_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(mirror->input_file);
        free(mirror->output_file);
        return 41;
    }

    
    free(input_info->pixels);
    free(input_info);
    free(mirror->input_file);
    free(mirror->output_file);

    return 0;
}

int function_3(struct pentagram_params* pentagram) {

   struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
   if(read_input_file(pentagram->input_file, input_info) == 41) {
    free(input_info->pixels);
    free(input_info);
    free(pentagram->input_file);
    free(pentagram->output_file);
    return 41;
}
    unsigned char* pixels = input_info->pixels;
    int width = input_info->width;
    int height = input_info->height;    
    int row_size = input_info->row_size;
    int x0 = pentagram->center_x;
    int y0 = pentagram->center_y;
    int R = pentagram->color_r;
    int G = pentagram->color_g;
    int B = pentagram->color_b;
    int thickness = pentagram->thickness;
    int radius = pentagram->radius;

    draw_pentagram(pixels, width, height, row_size, thickness, x0, y0, radius, R, G, B);

    
    if(write_output_file(pentagram->output_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(pentagram->input_file);
        free(pentagram->output_file);
        return 41;
    }

    
    free(input_info->pixels);
    free(input_info);
    free(pentagram->input_file);
    free(pentagram->output_file);

    return 0;
}

int function_4(struct extension_params* ext) {


    struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
    if (read_input_file(ext->input_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(ext->input_file);
        free(ext->output_file);
        return 41;
    }

    int width_scale = ext->width_scale;
    int R = ext->color_r;
    int G = ext->color_g;
    int B = ext->color_b;

    draw_extension(&input_info->pixels, &input_info->width, input_info->height, &input_info->row_size, width_scale, R, G, B);

    input_info->info_header.biWidth = input_info->width;
    input_info->info_header.biSizeImage = input_info->row_size * input_info->height;
    input_info->file_header.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + input_info->info_header.biSizeImage;

    if (write_output_file(ext->output_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(ext->input_file);
        free(ext->output_file);
        return 41;
    }

    free(input_info->pixels);
    free(input_info);
    free(ext->input_file);
    free(ext->output_file);
    return 0;
}

int function_5(struct shift_params* shift) {

    struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
    if(read_input_file(shift->input_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(shift->input_file);
        free(shift->output_file);
        free(shift->axis);
        return 41;
    }

    unsigned char* pixels = input_info->pixels;
    int width = input_info->width;
    int height = input_info->height;    
    int row_size = input_info->row_size;
    int step = shift->step;
    char* axis = shift->axis;


    shift_photo(pixels, width, height, row_size, step, axis);


    if(write_output_file(shift->output_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(shift->input_file);
        free(shift->output_file);
        free(shift->axis);
        return 41;
    }


    free(input_info->pixels);
    free(input_info);
    free(shift->input_file);
    free(shift->output_file);
    free(shift->axis);

    return 0;
    }

int function_6(struct comparison_params* comparison) {
    struct info_input_file* input_info_2 = malloc(sizeof(struct info_input_file));
    struct info_input_file* input_info_1 = malloc(sizeof(struct info_input_file));
    if(read_input_file(comparison->input_file_1, input_info_1) == 41 || read_input_file(comparison->input_file_2, input_info_2) == 41) {
        free(input_info_1->pixels);
        free(input_info_2->pixels);
        free(input_info_1);
        free(input_info_2);
        free(comparison->input_file_1);
        free(comparison->input_file_2);
        free(comparison->output_file);
        return 41;
    }

    if(input_info_1->height != input_info_2->height || input_info_1->width != input_info_2->width) {
        printf("Pictures of different sizes!");
        return 41;
    }

    comparison_two_pictures(&input_info_1->pixels, input_info_2->pixels, input_info_1->width, input_info_1->height, input_info_1->row_size, comparison->color_r, comparison->color_g, comparison->color_b);


    if(write_output_file(comparison->output_file, input_info_1) == 41) {
        free(input_info_1->pixels);
        free(input_info_1);
        free(comparison->input_file_1);
        free(comparison->input_file_2);
        free(comparison->output_file);
        return 41;
    }


    free(input_info_1->pixels);
    free(input_info_2->pixels);
    free(input_info_1);
    free(input_info_2);
    free(comparison->input_file_1);
    free(comparison->input_file_2);
    free(comparison->output_file);

    return 0;
    }

int function_7(struct flip_squares_params* flip_squares) {
    struct info_input_file* input_info = malloc(sizeof(struct info_input_file));

    if(read_input_file(flip_squares->input_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(flip_squares->input_file);
        free(flip_squares->output_file);
        free(flip_squares->orientation);
        return 41;
    }
    
    //unsigned char* pixels = input_info->pixels;
    int width = input_info->width;
    int height = input_info->height;
    int row_size = input_info->row_size;
    int square_size = flip_squares->square_size;
    char* orientation =flip_squares->orientation;

    
    draw_flip_squares_on_pictures(&input_info->pixels, width, height, row_size, orientation, square_size);



    if(write_output_file(flip_squares->output_file, input_info) == 41) {
        free(input_info->pixels);
        free(input_info);
        free(flip_squares->input_file);
        free(flip_squares->output_file);
        free(flip_squares->orientation);
        return 41;
    }


    free(input_info->pixels);
    free(input_info);
    free(flip_squares->input_file);
    free(flip_squares->output_file);
    free(flip_squares->orientation);

    return 0;
}
