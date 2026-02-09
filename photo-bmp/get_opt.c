#include "function.h"



struct option long_options_line[] = {
    {"start", required_argument, 0, 's'},
    {"end", required_argument, 0, 'e'},
    {"color", required_argument, 0, 'c'},
    {"thickness", required_argument, 0, 't'},
    {"output", required_argument, 0, 'o'},
    {"input", required_argument, 0, 'p'},
    {0, 0, 0, 0}
};

struct option long_options_mirror[] = {
    {"axis", required_argument, 0, 'a'},
    {"left_up", required_argument, 0, 'u'},
    {"right_down", required_argument, 0, 'r'},
    {"output", required_argument, 0, 'o'},
    {"input", required_argument, 0, 'p'},
    {0, 0, 0, 0}
};

struct option long_options_pentagram[] = {
    {"center", required_argument, 0, 'f'},
    {"radius", required_argument, 0, 'r'},
    {"color", required_argument, 0, 'c'},
    {"thickness", required_argument, 0, 't'},
    {"output", required_argument, 0, 'o'},
    {"input", required_argument, 0, 'p'},
    {0, 0, 0, 0}
};

struct option long_options_extension[] = {
    {"width_scale", required_argument, 0, 'w'},
    {"fill_color", required_argument, 0, 'c'},
    {"output", required_argument, 0, 'o'},
    {"input", required_argument, 0, 'p'},
    {0, 0, 0, 0}
};

struct option long_options_shift[] = {
    {"step", required_argument, 0, 's'},
    {"axis", required_argument, 0, 'a'},
    {"output", required_argument, 0, 'o'},
    {"input", required_argument, 0, 'p'},
    {0, 0, 0, 0}
};

struct option long_options_comparison[] = {
    {"color", required_argument, 0, 'c'},
    {"output", required_argument, 0, 'o'},
    {"input_1", required_argument, 0, 'p'},
    {"input_2", required_argument, 0, 'l'},
    {0, 0, 0, 0}
};

struct option long_options_flip_squares[] = {
    {"square_size", required_argument, 0, 's'},
    {"output", required_argument, 0, 'o'},
    {"orientation", required_argument, 0, 'l'},
    {"input", required_argument, 0, 'm'},
    {0, 0, 0, 0}
};





int parse_axis(const char* str, char* parametr) {
    if(strcmp(str, "x") == 0 || strcmp(str, "y") == 0){
        return sscanf(str, "%c", parametr) == 1;
    }
    return 0;
}

int parse_coord(const char *str, int *x, int *y) {
    return sscanf(str, "%d.%d", x, y) == 2;
}

int parse_color(const char *str, int *r, int *g, int *b) {
    return sscanf(str, "%d.%d.%d", r, g, b) == 3;
}

void parce_name_file(const char *str, char** file) {
    if (!*file) {
        *file = malloc(256);
        if (!*file) {
            fprintf(stderr, "Ошибка выделения памяти\n");
        }
    }
    
    sscanf(str, "%s", *file);

    if (!strstr(*file, ".bmp")) {
        fprintf(stderr, "формат выходного файла должен быть bmp\n");
    }   
}





int func_1_get_opt(struct line_params* line, int argc, char *argv[]) {

    int opt;
    int count_flag = 0;
    int out = 0;
    int flag_errors = 0;

    while ((opt = getopt_long(argc, argv, "s:e:c:t:o:p:", long_options_line, NULL))) {
        if (opt == -1) break;

        switch (opt) {
                
            case 's':
                if (!parse_coord(optarg, &line->start_x, &line->start_y)) {
                    fprintf(stderr, "Origin coordinate format error. Use X.Y\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'e':
                if (!parse_coord(optarg, &line->end_x, &line->end_y)) {
                    fprintf(stderr, "Origin coordinate format error. Use X.Y\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'c':
                if (!parse_color(optarg, &line->color_r, &line->color_g, &line->color_b)) {
                    fprintf(stderr, "Color format error. Use RRR.GGG.BBB\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 't':
                line->thickness = atoi(optarg);
                if (line->thickness <= 0) {
                    fprintf(stderr, "Thickness must be a positive number.\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
            
            case 'o':
                if (optarg != NULL) {
                    line->output_file = strdup(optarg);
                } else {
                    line->output_file = strdup("out.bmp");
                }
                out++;
                break;
            
            case 'p':
                line->input_file = strdup(optarg);
                count_flag++;
                break;
                
            default:
                fprintf(stderr, "Usage: %s --line(-l) --start(-s) X.Y --end(-e) X.Y --color(-c) R.G.B --thickness(-t) N --output(-o) file.bmp --input(-p) input.bmp\n", argv[0]);
                flag_errors = 1;
            
        }
    }

    if(out == 0) {
        line->output_file = strdup("out.bmp");
    }

    if(flag_errors == 1) {
        struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
        read_input_file(line->input_file, input_info);
        write_output_file(line->output_file, input_info);
        free(input_info->pixels);
        free(input_info);
        return 41;
    }

    if(count_flag == 5) {
        printf("Draw a segment:\n");
        printf("  Start: (%.d, %.d)\n", line->start_x, line->start_y);
        printf("  End: (%.d, %.d)\n", line->end_x, line->end_y);
        printf("  Color: RGB(%d, %d, %d)\n", line->color_r, line->color_g, line->color_b);
        printf("  Thickness: %d\n", line->thickness);
        printf("  Output file: %s\n", line->output_file);
        printf("  Input file: %s\n", line->input_file);
    
    } else {
        fprintf(stderr, "You have entered insufficient data! Usage: --line(-l) --start(-s) X.Y --end(-e) X.Y --color(-c) R.G.B --thickness(-t) N --output(-o) file.bmp --input(-p) input.bmp\n");
            return 41;
    }


    return function_1(line);
}

int func_2_get_opt(struct mirror_params* mir, int argc, char *argv[]) {

    int out = 0;
    int opt;
    int count_flag = 0;
    int flag_errors = 0;

    while ((opt = getopt_long(argc, argv, "a:u:r:o:p:", long_options_mirror, NULL))) {
        if (opt == -1) break;

        switch (opt) {
            
            case 'a':
                if (!parse_axis(optarg, &mir->axis_par)) {
                    fprintf(stderr, "Error in format of coordinate by which to reflect area. Use x or y\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'u':
                if (!parse_coord(optarg, &mir->left_up_x, &mir->left_up_y)) {
                    fprintf(stderr, "Origin coordinate format error. Use X.Y\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'r':
                if (!parse_coord(optarg, &mir->right_down_x, &mir->right_down_y)) {
                    fprintf(stderr, "End coordinate format error. Use X.Y\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;

            case 'o':
                if (optarg != NULL) {
                    mir->output_file = strdup(optarg);
                } else {
                    mir->output_file = strdup("out.bmp");
                }
                out++;
                break;

            case 'p':
                mir->input_file = strdup(optarg);
                count_flag++;
                break;
                
            default:
                fprintf(stderr, "Usage: %s --mirror(-m) --axis x(-a) --left_up(-u) X.Y --right_down(-r) X.Y --output(-o) file.bmp --input(-p) input.bmp\n", argv[0]);
                flag_errors = 1;
        }
    }
    if(mir->left_up_x > mir->right_down_x || mir->left_up_y > mir->right_down_y) {
        fprintf(stderr, "Need the top left corner and the bottom right!\n");
        flag_errors = 1;
    }


    if(out == 0) {
        mir->output_file = strdup("out.bmp");
    }
    if(flag_errors == 1) {
        struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
        printf("  Output file: %s\n", mir->output_file);
        printf("  Input file: %s\n", mir->input_file);
        read_input_file(mir->input_file, input_info);
        write_output_file(mir->output_file, input_info);
        free(input_info->pixels);
        free(input_info);
        return 41;
    }

    if(count_flag == 4) {
        


        printf("Reflecting the area:\n");
        printf("  Reflect relatively: %c\n", mir->axis_par);
        printf("  Upper left corner: (%.d, %.d)\n", mir->left_up_x, mir->left_up_y);
        printf("  Bottom right corner: (%.d, %.d)\n", mir->right_down_x, mir->right_down_y);
        printf("  Output file: %s\n", mir->output_file);
        printf("  Input file: %s\n", mir->input_file);

    } else {
        fprintf(stderr, "You have entered insufficient data! Usage: --mirror(-m) --axis x(-a) --left_up(-u) X.Y --right_down(-r) X.Y --output(-o) file.bmp --input(-p) input.bmp\n");
        return 41;
    }


    return function_2(mir);
}

int func_3_get_opt(struct pentagram_params* pent, int argc, char *argv[]) {

    int out = 0;
    int opt;
    int count_flag = 0;
    int flag_errors = 0;

    while ((opt = getopt_long(argc, argv, "f:r:t:c:p:o:", long_options_pentagram, NULL))) {
        if (opt == -1) break;

        switch (opt) {
                
            case 'f':
                if (!parse_coord(optarg, &pent->center_x, &pent->center_y)) {
                    fprintf(stderr, "Origin coordinate format error. Use X.Y\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'r':
                pent->radius = atoi(optarg);
                if (pent->radius <= 0) {
                    fprintf(stderr, "The radius must be a positive number.\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'c':
                if (!parse_color(optarg, &pent->color_r, &pent->color_g, &pent->color_b)) {
                    fprintf(stderr, "Color format error. Use RRR.GGG.BBB\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 't':
                pent->thickness = atoi(optarg);
                if (pent->thickness <= 0) {
                    fprintf(stderr, "Thickness must be a positive number.\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
            
            case 'o':
                if (optarg != NULL) {
                    pent->output_file = strdup(optarg);
                } else {
                    pent->output_file = strdup("out.bmp");
                }
                out++;
                break;
            
             case 'p':
                pent->input_file = strdup(optarg);
                count_flag++;
                break;

            default:
                fprintf(stderr, "Usage: %s --pentagram(-p) --center X.Y --radius(-r) X --color(-f) R.G.B --thickness(-t) N --output(-o) file.bmp --input(-p) input.bmp\n", argv[0]);
                flag_errors = 1;
        }
    }


    if(out == 0) {
        pent->output_file = strdup("out.bmp");
    }
    if(flag_errors == 1) {
        struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
        read_input_file(pent->input_file, input_info);
        write_output_file(pent->output_file, input_info);
        free(input_info->pixels);
        free(input_info);
        return 41;
    }

    if(count_flag == 5) {
        

        printf("Draw a pentagram:\n");
        printf("  Center: (%.d, %.d)\n", pent->center_x, pent->center_y);
        printf("  Radius: %d\n", pent->radius);
        printf("  Color: RGB(%d, %d, %d)\n", pent->color_r, pent->color_g, pent->color_b);
        printf("  Thickness: %d\n", pent->thickness);
        printf("  Input file: %s\n", pent->output_file);
        printf("  Output file: %s\n", pent->input_file);
    } else {
        fprintf(stderr, "You have entered insufficient data! Usage:--pentagram(-p) --center X.Y --radius(-r) X --color(-f) R.G.B --thickness(-t) N --output(-o) file.bmp --input(-p) input.bmp\n");
            return 41;
    }

    return function_3(pent);
}

int func_4_get_opt(struct extension_params* ext, int argc, char *argv[]) {

    int out = 0;
    int opt;
    int count_flag = 0;
    int flag_errors = 0;

    while ((opt = getopt_long(argc, argv, "w:c:o:p:", long_options_extension, NULL))) {
        if (opt == -1) break;

        switch (opt) {
                
            case 'w':
                ext->width_scale = atoi(optarg);
                if ( ext->width_scale <= 0) {
                    fprintf(stderr, "The extension must be a positive number.\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'c':
                if (!parse_color(optarg, &ext->color_r, &ext->color_g, &ext->color_b)) {
                    fprintf(stderr, "Color format error. Use RRR.GGG.BBB\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'o':
                if (optarg != NULL) {
                    ext->output_file = strdup(optarg);
                } else {
                    ext->output_file = strdup("out.bmp");
                }
                out++;
                break;
            
             case 'p':
                ext->input_file = strdup(optarg);
                count_flag++;
                break;

            default:
                fprintf(stderr, "Usage: %s --expand --width_scale(-w) N --color(-f) R.G.B --output(-o) file.bmp --input(-p) input.bmp\n", argv[0]);
                flag_errors = 1;
        }
    }


    if(out == 0) {
        ext->output_file = strdup("out.bmp");
    }
    if(flag_errors == 1) {
        struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
        read_input_file(ext->input_file, input_info);
        write_output_file(ext->output_file, input_info);
        free(input_info->pixels);
        free(input_info);
        return 41;
    }

    if(count_flag == 3) {
        printf("Draw a expand:\n");
        printf("  width_scale: %d\n", ext->width_scale);
        printf("  Color: RGB(%d, %d, %d)\n", ext->color_r, ext->color_g, ext->color_b);
        printf("  Input file: %s\n", ext->input_file);
        printf("  Output file: %s\n", ext->output_file);
    } else {
        fprintf(stderr, "You have entered insufficient data! Usage: --expand --width_scale(-w) N --color(-f) R.G.B --output(-o) file.bmp --input(-p) input.bmp\n");
        return 41;
    }

    return function_4(ext);
}

int func_5_get_opt(struct shift_params* shift, int argc, char *argv[]) {

    int out = 0;
    int opt;
    int count_flag = 0;
    int flag_errors = 0;

    while ((opt = getopt_long(argc, argv, "s:a:p:o:", long_options_extension, NULL))) {
        if (opt == -1) break;

        switch (opt) {
                
            case 's':
                shift->step = atoi(optarg);
                count_flag++;
                break;
                
            case 'a':
                shift->axis = strdup(optarg);
                if(strcmp(shift->axis, "y") == 0 || strcmp(shift->axis, "x") == 0 || strcmp(shift->axis, "xy") == 0 || strcmp(shift->axis, "yx") == 0) {
                    count_flag++;
                } else {
                    fprintf(stderr, "Error in format of coordinate by which to reflect area. Use x or y or xy or yx\n");
                    flag_errors = 1;
                }
                break;
                
            case 'o':
                if (optarg != NULL) {
                    shift->output_file = strdup(optarg);
                } else {
                    shift->output_file = strdup("out.bmp");
                }
                out++;
                break;
            
             case 'p':
                shift->input_file = strdup(optarg);
                count_flag++;
                break;

            default:
                fprintf(stderr, "Usage: %s --shift(-s) --axis(-a) x --step(-s) N --output(-o) file.bmp --input(-p) input.bmp\n", argv[0]);
                flag_errors = 1;
        }
    }


    if(out == 0) {
        shift->output_file = strdup("out.bmp");
    }
    if(flag_errors == 1) {
        struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
        read_input_file(shift->input_file, input_info);
        write_output_file(shift->output_file, input_info);
        free(input_info->pixels);
        free(input_info);
        return 41;
    }

    if(count_flag == 3) {
        printf("Draw a shift:\n");
        printf("  Axis: %s\n", shift->axis);
        printf("  Step: %d\n", shift->step);
        printf("  Input file: %s\n", shift->input_file);
        printf("  Output file: %s\n", shift->output_file);
    } else {
        fprintf(stderr, "You have entered insufficient data! Usage: --shift(-s) --axis(-a) x --step(-s) N --output(-o) file.bmp --input(-p) input.bmp\n");
        return 41;
    }

    return function_5(shift);
}

int func_6_get_opt(struct comparison_params* comparison, int argc, char *argv[]) {

    int out = 0;
    int opt;
    int count_flag = 0;
    int flag_errors = 0;

    while ((opt = getopt_long(argc, argv, "c:l:p:o:", long_options_extension, NULL))) {
        if (opt == -1) break;

        switch (opt) {
            case 'c':
                if (!parse_color(optarg, &comparison->color_r, &comparison->color_g, &comparison->color_b)) {
                    fprintf(stderr, "Color format error. Use RRR.GGG.BBB\n");
                    flag_errors = 1;
                }
                count_flag++;
                break;
            
            case 'o':
                if (optarg != NULL) {
                    comparison->output_file = strdup(optarg);
                } else {
                    comparison->output_file = strdup("out.bmp");
                }
                out++;
                break;
        
            case 'p':
                comparison->input_file_1 = strdup(optarg);
                count_flag++;
                break;
            
            case 'l':
                comparison->input_file_2 = strdup(optarg);
                count_flag++;
                break;

            default:
                fprintf(stderr, "Usage: %s --comparison --color(-c) R.G.B --output(-o) file.bmp --input_1(-p) input_1.bmp --input_2(-l) input_2.bmp\n", argv[0]);
                flag_errors = 1;
        }
    }


    if(out == 0) {
        comparison->output_file = strdup("out.bmp");
    }
    if(flag_errors == 1) {
        printf("Error comparison");
        free(comparison->output_file);
        free(comparison->input_file_1);
        free(comparison->input_file_2);
        return 41;
    }

    if(count_flag == 3) {
        printf("  Color: RGB(%d, %d, %d)\n", comparison->color_r, comparison->color_g, comparison->color_b);
        printf("  Input file 1: %s\n", comparison->input_file_1);
        printf("  Input file 2: %s\n", comparison->input_file_2);
        printf("  Output file: %s\n", comparison->output_file);
    } else {
        fprintf(stderr, "You have entered insufficient data! Usage: --color(-c) R.G.B --comparison(-s) --output(-o) file.bmp --input_1(-p) input_1.bmp --input_2(-l) input_2.bmp\n");
        return 41;
    }

    return function_6(comparison);
}

int func_7_get_opt(struct flip_squares_params* flip_squares, int argc, char *argv[]) {

    int out = 0;
    int opt;
    int count_flag = 0;
    int flag_errors = 0;

    while ((opt = getopt_long(argc, argv, "s:l:m:o:", long_options_flip_squares, NULL))) {
        if (opt == -1) break;

        switch (opt) {
                
            case 's':
                flip_squares->square_size = atoi(optarg);
                if(flip_squares->square_size < 0) {
                    flag_errors = 1;
                }
                count_flag++;
                break;
                
            case 'l':
                flip_squares->orientation = strdup(optarg);
                if(strcmp(flip_squares->orientation, "vertical") == 0 || strcmp(flip_squares->orientation, "horizontal") == 0) {
                    count_flag++;
                } else {
                    fprintf(stderr, "Error in format of orientation. Use vertical or horizontal\n");
                    flag_errors = 1;
                }
                break;
                
            case 'o':
                if (optarg != NULL) {
                    flip_squares->output_file = strdup(optarg);
                } else {
                    flip_squares->output_file = strdup("out.bmp");
                }
                out++;
                break;
            
             case 'm':
                flip_squares->input_file = strdup(optarg);
                count_flag++;
                break;

            default:
                fprintf(stderr, "Usage: %s --flip_squares --square_size(-s)  N --orientation(-l) horizontal --output(-o) file.bmp --input(-m) input.bmp\n", argv[0]);
                flag_errors = 1;
        }
    }


    if(out == 0) {
        flip_squares->output_file = strdup("out.bmp");
    }
    if(flag_errors == 1) {
        struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
        read_input_file(flip_squares->input_file, input_info);
        write_output_file(flip_squares->output_file, input_info);
        free(input_info->pixels);
        free(input_info);
        return 41;
    }

    if(count_flag == 3) {
        printf("Draw a flip_squares:\n");
        printf("  Orientation: %s\n", flip_squares->orientation);
        printf("  Square_size: %d\n", flip_squares->square_size);
        printf("  Input file: %s\n", flip_squares->input_file);
        printf("  Output file: %s\n", flip_squares->output_file);
    } else {
        fprintf(stderr, "You have entered insufficient data! Usage: --flip_squares --square_size(-s)  N --orientation(-l) horizontal --output(-o) file.bmp --input(-m) input.bmp\n");
        return 41;
    }

    return function_7(flip_squares);
}




int get_opt(int argc, char *argv[]) {
    
    for(int i = 0; i < argc; i++) {

        if ((strcmp(argv[i], "--line") == 0) || (strcmp(argv[i], "-l") == 0)) {
            for(int j = i; j != argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            struct line_params line = {0};
            return func_1_get_opt(&line, argc - 1, argv);
        } 

        else if ((strcmp(argv[i], "--mirror") == 0) || (strcmp(argv[i], "-m") == 0)) {
            for(int j = i; j != argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            struct mirror_params mir = {0};
            return func_2_get_opt(&mir, argc - 1, argv);
        }

        else if ((strcmp(argv[i], "--pentagram") == 0) || (strcmp(argv[i], "-p") == 0)) {
            for(int j = i; j != argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            struct pentagram_params pent = {0};
            return func_3_get_opt(&pent, argc - 1, argv);
        }

        else if ((strcmp(argv[i], "--info") == 0) || (strcmp(argv[i], "-i") == 0)) {
            struct info_input_file* input_info = malloc(sizeof(struct info_input_file));
            int flag = read_input_file(argv[2], input_info);

            printf("Info about file:\n");
            printf(" width = %d\n", input_info->width);
            printf(" height = %d\n", input_info->height);
            printf(" row_size = %d\n", input_info->row_size);

            free(input_info->pixels);
            free(input_info);

            return flag;
        }

        else if (strcmp(argv[i], "--expand") == 0) {
            for(int j = i; j != argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            struct extension_params ext = {0};
            return func_4_get_opt(&ext, argc - 1, argv);
        }

        else if (strcmp(argv[i], "--shift") == 0) {
            for(int j = i; j != argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            struct shift_params shift = {0};
            return func_5_get_opt(&shift, argc - 1, argv);
        }

        else if (strcmp(argv[i], "--comparison") == 0) {
            for(int j = i; j != argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            struct comparison_params comparison = {0};
            return func_6_get_opt(&comparison, argc - 1, argv);
        }

        else if (strcmp(argv[i], "--flip_squares") == 0) {
            for(int j = i; j != argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            struct flip_squares_params flip_squares = {0};
            return func_7_get_opt(&flip_squares, argc - 1, argv);
        }

        else if ((strcmp(argv[i], "--help") == 0) || (strcmp(argv[i], "-h") == 0)) {
            puts("Usage:");
            puts(" --line --start X.Y --end X.Y --color R.G.B --thickness N input_file.bmp --outputfile.bmp input.bmp:");
            puts(" --mirror --axis x --left_up X.Y --right_down X.Y --outputfile.bmp input.bmp:");
            puts(" --pentagram --center X.Y --radius X --color R.G.B --thickness N --outputfile.bmp input.bmp:");
            puts(" --info input.bmp:");
            return 0;
        }
    }


    fprintf(stderr, "Unknown command: %s. Possible commands: -l(--line), -m(--mirror), -p(--pentagram), -h(--help), -i(--info).\n", argv[1]);
    return 41;
}
