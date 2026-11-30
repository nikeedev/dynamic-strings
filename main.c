#include "string.h"
#include <stdio.h> 
#include <string.h> 

enum TokenType {
    Number,
    Plus,
    Minus,
    Multi,
    Div,
};

typedef struct Token {
    enum TokenType type;
    char* data;
} Token;

void parse(Token** toks, char* string) {
    Token tokens[3];
    size_t c = 0;
    
    String str;

    for (int i = 0; i < strlen(string); i++) {
        if (48 <= (int)string[i] && (int)string[i] <= 57) {
            while (48 <= (int)string[i] && (int)string[i] <= 57) {
                append_char(&str, string[i]);
            }

            tokens[c] = (Token){Number, str.data}; 
            reset_string(&str);

            c++;
        } else if ((int)string[i] == 43) {
            // plus +

            cat(&str, (char[2]){string[i], '\0'});
            tokens[c] = (Token){Plus, str.data}; 
            reset_string(&str);
            
            c++;
        } else if ((int)string[i] == 45) {
            // minus -

            cat(&str, (char[2]){string[i], '\0'});
            tokens[c] = (Token){Minus, str.data}; 
            reset_string(&str);
            
            c++;
        } else if ((int)string[i] == 42) {
            // multi *

            cat(&str, (char[2]){string[i], '\0'});
            tokens[c] = (Token){Multi, str.data}; 
            reset_string(&str);

            c++;
        } else if ((int)string[i] == 47) {
            // div /

            cat(&str, (char[2]){string[i], '\0'});
            tokens[c] = (Token){Div, str.data}; 
            reset_string(&str);

            c++;
        }
    }
    
    *toks = tokens;
}

int main(void) {
    String expr;
    input(&expr, "math: ");
    
    
    Token* tokens;
    
    parse(&tokens, expr.data);
    
    for (int i = 1; i < 3; i++) {
        printf("Type: %d, value: %s\n", tokens[i].type, tokens[i].data);
    }
    
    return 0;

}
