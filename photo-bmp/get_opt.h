#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <getopt.h>



struct line_params {
    int thickness;
    int start_x, start_y;
    int end_x, end_y;
    int color_r, color_g, color_b;
    char* input_file;
    char* output_file;
};

struct mirror_params {
    int left_up_x, left_up_y;
    int right_down_x, right_down_y;
    char axis_par;
    char* input_file;
    char* output_file;
};

struct pentagram_params {
    int thickness;
    int center_x, center_y;
    int radius;
    int color_r, color_g, color_b;
    char* input_file;
    char* output_file;
};

struct extension_params {
    int width_scale;
    int color_r, color_g, color_b;
    char* input_file;
    char* output_file;
};

struct shift_params {
    int step;
    char* axis;
    char* input_file;
    char* output_file;
};

struct comparison_params {
    int color_r, color_g, color_b;
    char* input_file_1;
    char* input_file_2;
    char* output_file;
};

struct flip_squares_params {
    int square_size;
    char* input_file;
    char* orientation;
    char* output_file;
};


int parse_axis(const char* str, char* parametr);
int parse_coord(const char *str, int *x, int *y);
int parse_color(const char *str, int *r, int *g, int *b);
void parce_name_file(const char *str, char** file);


int func_1_get_opt(struct line_params* line, int argc, char *argv[]);
int func_2_get_opt(struct mirror_params* mir, int argc, char *argv[]);
int func_3_get_opt(struct pentagram_params* pent, int argc, char *argv[]);
int func_4_get_opt(struct extension_params* ext, int argc, char *argv[]);
int func_5_get_opt(struct shift_params* shift, int argc, char *argv[]);
int func_6_get_opt(struct comparison_params* comparison, int argc, char *argv[]);
int func_7_get_opt(struct flip_squares_params* flip_squares, int argc, char *argv[]);


int get_opt(int argc, char *argv[]);
