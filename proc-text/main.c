#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INITIAL_SIZE_STRINGS 8 
#define INITIAL_SIZE_SENTENCES 32


char* lowercase(char* sentences);

void initial_processing(char **text, int* num_strings){
    for(int i = 0; i < *num_strings; i++){
        for(int j = i + 1; j < *num_strings; j++){
            if(strcmp(lowercase(text[i]), lowercase(text[j])) == 0){
                free(text[j]);
                for (int z = j; z < *num_strings - 1; z++) {
                    text[z] = text[z + 1];
                }
                text[*num_strings - 1] = NULL;
                (*num_strings)--;
                j--;
                
            }
        }
    }
}


struct dictionary {
    char digit;
    int frequency;
};

void count_digits(char **text, int* num_strings){
    struct dictionary digits[10];

    for(int i = 0; i < 10; i++){
        digits[i].digit = '0' + i;
        digits[i].frequency = 0;
    }

    for(int i = 0; i < *num_strings; i++){
        int len = strlen(text[i]);
        for(int j = 0; j < len; j++){
            if(isdigit(text[i][j])){
                int index = text[i][j] - '0';
                digits[index].frequency++;
            }
        }
    }

    for(int i = 0; i < 10; i++){
        if(digits[i].frequency != 0) {
            printf("The number %c met %i times\n", digits[i].digit, digits[i].frequency);
        }
    }
}


void reverse_sentence_preserve_separators(char **text, int* num_strings){
    for(int i = 0; i < *num_strings; i++){
        char *sentence = text[i];
        int left = 0;
        int right = strlen(sentence) - 1;

        while (left < right) {
            if (!isalnum(sentence[left])) {
                left++;
                continue;
            }
            if (!isalnum(sentence[right])) {
                right--;
                continue;
            }

            char temp = sentence[left];
            sentence[left] = sentence[right];
            sentence[right] = temp;

            left++;
            right--;
        }
    }
    for(int i = 0; i < *num_strings; i++){
        printf("%s\n", text[i]);
    }
}


char* lowercase(char* sentences){
    int len = strlen(sentences);
    char* sentence_copy = (char*)calloc(len + 1, sizeof(char));
    strcpy(sentence_copy, sentences);
    if (!sentence_copy) {
        fprintf(stderr, "Memory allocation error\n");
        return NULL;
    }
    sentence_copy[len] = '\0';
    for(int i = 0; i < len; i++){
        sentence_copy[i] = tolower(sentences[i]);

    }
    return sentence_copy;
    
}

void delete_sentences_physics(char **text, int* num_strings){
    char word[] = "physics";
    for(int i = 0; i < *num_strings; i++){
        char* lower = lowercase(text[i]);
        if(strstr(lower, word) != NULL){
            free(lower);
            free(text[i]);
            for (int j = i; j < *num_strings - 1; j++) {
                text[j] = text[j + 1];
            }
        (*num_strings)--;
        i--;
        } else{
            free(lower);
        }
    }
    for(int i = 0; i < *num_strings; i++){
        printf("%s\n", text[i]);
    }
}


int count_three_letter_words(const char *sentence) {
    int count = 0;
    int len = strlen(sentence);
    char copy[len + 1];
    strcpy(copy, sentence);

    char *word = strtok(copy, " ,.");
    while (word != NULL) {
        if (strlen(word) == 3) {
            count++;
        }
        word = strtok(NULL, " ,.");
    }
    return count;
}

int compare_sentences(const void *a, const void *b) {
    const char **sentence1 = (const char **)a;
    const char **sentence2 = (const char **)b;
    return count_three_letter_words(*sentence2) - count_three_letter_words(*sentence1);
}

void sort_sentences(char **text, int* num_strings) {
    qsort(text, *num_strings, sizeof(char *), compare_sentences);
    for(int i = 0; i < *num_strings; i++){
        printf("%s\n", text[i]);
    }
}


void information_functions(){
    printf("0: The function deletes all repeated sentences (compares them character-by-character and case-insensitive) and outputs the text.\n");    
    printf("1: The function displays a list of all digits found throughout the text and the frequency of their mention.\n");    
    printf("2: The function converts sentences so that characters other than separators go in reverse order.\n");    
    printf("3: TThe function deletes all sentences in which the word <physics> occurs.\n");    
    printf("4: The function sorts all sentences to reduce the number of words whose length is 3.\n");    
    printf("5: The function displays information about the functions that the program implements.\n"); 
}







//9
void replace_words_in_text(char** text, int *num_strings, char *word_1, char *word_2){


    for(int i = 0; i < *num_strings; i++){
        int j = 0;
        char textcp[300];
        strcpy(textcp, text[i]);
        char *word = strtok(textcp, " -.");
        while(word != NULL){
            if(strcmp(lowercase(word), lowercase(word_1)) == 0){
                printf("%s", word_2);
                j += strlen(word);

            } else{
                printf("%s", word);
                j += strlen(word);
            }

            if(text[i][j] == ' ' || text[i][j] == ',' || text[i][j] == '-'){
                printf("%c", text[i][j]);
                j++;

            } else if(text[i][j] == '.'){
                printf(".\n");
            }
            word = strtok(NULL, " -.");
        }
        
    }

}










char** read_text(int* num_strings) {
    size_t size_strings = INITIAL_SIZE_STRINGS;
    size_t size_sentences = INITIAL_SIZE_SENTENCES;

    char** text = (char**)calloc(size_strings, sizeof(char*));
    if (!text) {
        fprintf(stderr, "Error: memory allocation error\n");
        return NULL;
    }

    for (int i = 0; i < size_strings; i++) {
        text[i] = (char*)calloc(size_sentences, sizeof(char));
        if (!text[i]) {
            fprintf(stderr, "Error: memory allocation error\n");
            for (int j = 0; j < i; j++) {
                free(text[j]);
            }
            free(text);
            return NULL;
        }
    }

    int len_strings = 0;
    int len_sentences = 0;
    char last_symbol = 0;
    char current_symbol;

    while ((current_symbol = getchar()) != EOF) {
        if (current_symbol == '\n' && last_symbol == '\n') {
            break;
        }

        if (current_symbol == '.') {
            text[len_strings][len_sentences] = current_symbol;
            text[len_strings][++len_sentences] = '\0';
            len_strings++;
            len_sentences = 0;
            size_sentences = INITIAL_SIZE_SENTENCES;

            if (len_strings >= size_strings) {
                size_strings += INITIAL_SIZE_STRINGS;
                char** temp_text = (char**)realloc(text, size_strings * sizeof(char*));
                if (!temp_text) {
                    fprintf(stderr, "Error: memory allocation error\n");
                    return NULL;
                }
                text = temp_text;

                for (int i = len_strings; i < size_strings; i++) {
                    text[i] = (char*)calloc(size_sentences, sizeof(char));
                    if (!text[i]) {
                        fprintf(stderr, "Error: memory allocation error\n");
                        return NULL;
                    }
                }
            }
        } else {
            if ((current_symbol != ' ' && current_symbol != '\n') || len_sentences != 0) {
                text[len_strings][len_sentences++] = current_symbol;

                if (len_sentences >= size_sentences - 1) {
                    size_sentences += INITIAL_SIZE_SENTENCES;
                    char* temp = (char*)realloc(text[len_strings], size_sentences * sizeof(char));
                    if (!temp) {
                        fprintf(stderr, "Error: memory allocation error\n");
                        return NULL;
                    }
                    text[len_strings] = temp;
                }
            }
        }
        last_symbol = current_symbol;
    }

    *num_strings = len_strings;
    return text;
}

void free_text(char** text, int* num_strings){
    for (int i = 0; i < *num_strings; i++){
            free(text[i]);
    }
    free(text);
}

int main(){
    printf("Course work for option 4.7, created by Lapshin Aleksandr.\n");
    int number_commands;
    scanf("%d", &number_commands);

    int num_strings = 0;
    char** text;
    
    if((number_commands > 5 || number_commands < 0 ) && number_commands != 9){
        printf("Error: requires a digit from 0 to 5.\n");
        return 0;
    }


    char* word_1 = calloc(100, sizeof(char));
    char* word_2 = calloc(100, sizeof(char));
    if(number_commands == 9){
        scanf("%s", word_1);
        scanf("%s", word_2);
    }



    if(number_commands != 5){
        text = read_text(&num_strings);
        initial_processing(text, &num_strings);
    }   

    switch (number_commands){
        case 0:
            for(int i = 0; i < num_strings; i++){
                printf("%s\n", text[i]);
            }
            free_text(text, &num_strings);
            break;
        case 1:
            count_digits(text, &num_strings);
            free_text(text, &num_strings);
            break;
        case 2:
            reverse_sentence_preserve_separators(text, &num_strings);
            free_text(text, &num_strings);
            break;
        case 3:
            delete_sentences_physics(text, &num_strings);
            free_text(text, &num_strings);
            break;
        case 4:
            sort_sentences(text, &num_strings);
            free_text(text, &num_strings);
            break;
        case 5:
            information_functions();
            break;
        case 9:
            
            replace_words_in_text(text, &num_strings, word_1, word_2);
            free_text(text, &num_strings);
            break;
    }
    return 0;
}
