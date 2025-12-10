#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LEN 50

int main() {
    char text[1000];
    char words[MAX_WORDS][MAX_LEN];
    int counts[MAX_WORDS] = {0};
    int uniqueWords = 0;
    
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    
    // Extract words
    char *token = strtok(text, " ,.\n\t!?;:");
    
    while (token != NULL) {
        // Convert to lowercase for comparison
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        
        // Check if word already exists
        int found = 0;
        for (int i = 0; i < uniqueWords; i++) {
            if (strcmp(words[i], token) == 0) {
                counts[i]++;
                found = 1;
                break;
            }
        }
        
        // New word
        if (!found) {
            strcpy(words[uniqueWords], token);
            counts[uniqueWords] = 1;
            uniqueWords++;
        }
        
        token = strtok(NULL, " ,.\n\t!?;:");
    }
    
    // Display results
    printf("\nWord Count:\n");
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", words[i], counts[i]);
    }
    
    return 0;
}