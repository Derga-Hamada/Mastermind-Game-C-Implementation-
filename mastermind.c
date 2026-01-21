#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>


#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"


#define CODE_LENGTH 4
#define MAX_ATTEMPTS 10
#define NUM_COLORS 6

void clearScreen() {
   
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void printHeader() {
    printf(BOLD "\n=========================================\n");
    printf("       MASTERMIND GAME (C PROJECT)       \n");
    printf("=========================================\n" RESET);
    printf("Colors: [1]Red [2]Green [3]Yellow [4]Blue [5]Magenta [6]Cyan\n");
    printf("Instructions: Enter 4 numbers (e.g., 1 2 3 4)\n");
    printf("Feedback: " RED "X" RESET " = Correct Pos & Color, " YELLOW "O" RESET " = Correct Color only\n");
    printf("-----------------------------------------\n\n");
}

void generateSecretCode(int code[]) {
    srand(time(NULL));
    for (int i = 0; i < CODE_LENGTH; i++) {
        code[i] = (rand() % NUM_COLORS) + 1;
    }
}


void printColoredPeg(int color) {
    switch(color) {
        case 1: printf(RED "  %d  " RESET, color); break;
        case 2: printf(GREEN "  %d  " RESET, color); break;
        case 3: printf(YELLOW "  %d  " RESET, color); break;
        case 4: printf(BLUE "  %d  " RESET, color); break;
        case 5: printf(MAGENTA "  %d  " RESET, color); break;
        case 6: printf(CYAN "  %d  " RESET, color); break;
        default: printf("  %d  ", color);
    }
}

int main() {
    int secretCode[CODE_LENGTH];
    int guess[CODE_LENGTH];
    int history[MAX_ATTEMPTS][CODE_LENGTH];
    int feedback[MAX_ATTEMPTS][2]; // [0]=Black/Exact, [1]=White/Partial
    int attempts = 0;
    bool won = false;

    generateSecretCode(secretCode);
    
    // uncomment for debugging (to see secret code)
    // printf("Debug: %d %d %d %d\n", secretCode[0], secretCode[1], secretCode[2], secretCode[3]);

    while (attempts < MAX_ATTEMPTS && !won) {
        clearScreen();
        printHeader();

        
        for (int i = 0; i < attempts; i++) {
            printf(" Turn %2d | ", i + 1);
            for (int j = 0; j < CODE_LENGTH; j++) {
                printColoredPeg(history[i][j]);
            }
            printf("| Exact: " RED "%d" RESET ", Partial: " YELLOW "%d" RESET "\n", feedback[i][0], feedback[i][1]);
        }
        printf("-----------------------------------------\n");

        
        printf("Enter your guess (%d numbers): ", CODE_LENGTH);
        for (int i = 0; i < CODE_LENGTH; i++) {
            if (scanf("%d", &guess[i]) != 1) {
                while(getchar() != '\n'); // تنظيف المدخلات الخاطئة
                i--; 
                continue;
            }
            if (guess[i] < 1 || guess[i] > NUM_COLORS) {
                printf("Invalid color! Use 1-%d.\n", NUM_COLORS);
                i--;
            }
        }

       
        for(int i=0; i<CODE_LENGTH; i++) history[attempts][i] = guess[i];

       
        int exactMatch = 0;
        int partialMatch = 0;
        bool codeUsed[CODE_LENGTH] = {false};
        bool guessUsed[CODE_LENGTH] = {false};

        
        for (int i = 0; i < CODE_LENGTH; i++) {
            if (guess[i] == secretCode[i]) {
                exactMatch++;
                codeUsed[i] = true;
                guessUsed[i] = true;
            }
        }

        
        for (int i = 0; i < CODE_LENGTH; i++) {
            if (!guessUsed[i]) { 
                for (int j = 0; j < CODE_LENGTH; j++) {
                    if (!codeUsed[j] && guess[i] == secretCode[j]) {
                        partialMatch++;
                        codeUsed[j] = true; 
                        break;
                    }
                }
            }
        }

        feedback[attempts][0] = exactMatch;
        feedback[attempts][1] = partialMatch;
        attempts++;

        if (exactMatch == CODE_LENGTH) {
            won = true;
        }
    }

 
    clearScreen();
    printHeader();
    for (int i = 0; i < attempts; i++) {
         printf(" Turn %2d | ", i + 1);
            for (int j = 0; j < CODE_LENGTH; j++) {
                printColoredPeg(history[i][j]);
            }
            printf("| Exact: " RED "%d" RESET ", Partial: " YELLOW "%d" RESET "\n", feedback[i][0], feedback[i][1]);
    }

    printf("\n=========================================\n");
    if (won) {
        printf(GREEN BOLD " CONGRATULATIONS! YOU BROKE THE CODE! \n" RESET);
    } else {
        printf(RED BOLD " GAME OVER! The secret code was: " RESET);
        for(int i=0; i<CODE_LENGTH; i++) printColoredPeg(secretCode[i]);
        printf("\n");
    }
    printf("=========================================\n");

    return 0;
}