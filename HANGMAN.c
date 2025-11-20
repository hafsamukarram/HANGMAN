#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
// Use 'cls' for Windows to clear the screen
#define CLEAR_SCREEN() system("cls")
#else
// Use 'clear' for Unix/Linux/MacOS
#define CLEAR_SCREEN() system("clear")
#endif

#define MAX_TRIES 7
#define MAX_WORD_LENGTH 20
#define MAX_CATEGORY_WORDS 10 
#define MAX_GUESSED_LETTERS 27 

typedef struct {
    const char *category_name;
    const char *words[MAX_CATEGORY_WORDS]; 
    int num_words;
} WordCategory;

WordCategory word_bank[]={
    {"FOOD", 
        {"pizza", "burger", "sushi", "pasta", "taco", "apple", "carrot", "cheese", "cookie", "salmon"}, 
        MAX_CATEGORY_WORDS},
    {"ANIMALS", 
        {"elephant", "tiger", "dolphin", "penguin", "giraffe", "monkey", "rabbit", "squirrel", "chimpanzee", "crocodile"}, 
        MAX_CATEGORY_WORDS},
    {"TECH", 
        {"internet", "database", "python", "javascript", "compiler", "hardware", "software", "network", "firewall", "security"}, 
        MAX_CATEGORY_WORDS},
    {"CARS", 
        {"ferrari", "porsche", "mustang", "subaru", "toyota", "honda", "nissan", "chevrolet", "mazda", "audi"}, 
        MAX_CATEGORY_WORDS}
};
const int NUM_CATEGORIES=sizeof(word_bank)/sizeof(word_bank[0]);

void draw_hangman(int tries_left);
void display_word(const char *guessed_word);
char get_valid_guess(const char *guessed_letters);
int play_round();

// Hangman Drawing 
// Draws the figure based on how many tries are left (7 is full attempts, 0 is lost)
void draw_hangman(int tries_left) {
    char head=(tries_left<7) ? 'O' : ' ';
    char body=(tries_left<6) ? '|' : ' ';
    char l_arm=(tries_left<5) ? '/' : ' ';
    char r_arm=(tries_left<4) ? '\\' : ' ';
    char l_leg=(tries_left<3) ? '/' : ' ';
    char r_leg=(tries_left<2) ? '\\' : ' ';

    printf("\n");
    printf("  +---+\n");
    printf("  |   |\n");
    printf("  |   %c\n", head);             
    printf("  |  %c%c%c\n", l_arm, body, r_arm); 
    printf("  |  %c %c\n", l_leg, r_leg);   
    printf("  |\n");
    printf("=======\n");
    printf("TRIES REMAINING: %d\n", tries_left);
}

void display_word(const char *guessed_word) {
    printf("\nWORD:");
    int i;
    for (i=0;i<strlen(guessed_word);i++) {
        printf("%c",guessed_word[i]);
    }
    printf("\n");
}

char get_valid_guess(const char *guessed_letters) {
    char guess;
    char buffer[100];

    while (1) {
        printf("\nEnter your guess (a single letter): ");
        if (fgets(buffer,sizeof(buffer),stdin)==NULL) {
            continue;
        }
    

        if (buffer[1]!='\n'||buffer[2]!='\0') {
            printf("Input error. Please enter ONLY one letter.\n");
            continue;
        }

        // Convert the first character to lowercase
        guess=tolower(buffer[0]);

        // Check if it's a valid letter (a-z)
        if (!islower(guess)) {
            printf("Invalid input. Please enter a letter (a-z).\n");
            continue;
        }

        // Check if the letter has already been guessed
        if (strchr(guessed_letters,guess)!=NULL) {
            printf("You already guessed '%c'.Try a different letter.\n",guess);
            continue;
        }

        return guess;
    }
}

int play_round() {
    int category_index=rand()%NUM_CATEGORIES;
    int word_index=rand()%word_bank[category_index].num_words;
    const char *category=word_bank[category_index].category_name;
    const char *word_to_guess=word_bank[category_index].words[word_index];
    size_t word_len=strlen(word_to_guess);

    // Initialize the hidden word display ( "_ _ _ _")
    char guessed_word[MAX_WORD_LENGTH+1];
    memset(guessed_word, '_',word_len);
    guessed_word[word_len]='\0';

    // Track letters already guessed 
    char guessed_letters[MAX_GUESSED_LETTERS]= ""; 
    int tries=MAX_TRIES;
    int has_won=0;

    CLEAR_SCREEN(); 
    printf("-----------------------------------------\n");
    printf("          C O N S O L E  H A N G M A N\n");
    printf("-----------------------------------------\n");
    printf("CATEGORY HINT: %s\n", category);

    while (tries>0&&!has_won) {
        draw_hangman(tries);
        display_word(guessed_word);
        printf("Guessed Letters:[%s]\n",guessed_letters);

        char guess=get_valid_guess(guessed_letters);

        size_t len_guessed=strlen(guessed_letters);
        guessed_letters[len_guessed]=guess;
        guessed_letters[len_guessed+1]='\0';
        int is_correct=0;
        int i;
        for (i=0;i<word_len;i++) {
            if (word_to_guess[i]==guess) {
                guessed_word[i]=guess;
                is_correct=1;
            }
        }

        CLEAR_SCREEN();
        printf("-----------------------------------------\n");
        printf("CATEGORY HINT: %s\n",category);

        if (is_correct) {
            printf("\n? Correct Guess! '%c' is in the word.\n",guess);
        } else {
            tries--;
            printf("\n? Incorrect! '%c' is NOT in the word.Lost 1 attempt.\n",guess);
        }
        
        if (strcmp(word_to_guess,guessed_word)==0) {
            has_won=1; 
        }
    }

    CLEAR_SCREEN();
    printf("-----------------------------------------\n");
    printf("          ROUND COMPLETE\n");
    printf("-----------------------------------------\n");
    draw_hangman(tries);
    display_word(word_to_guess);

    if (has_won) {
        printf("\n CONGRATULATIONS! You successfully guessed the word:%s\n",word_to_guess);
    } else {
        printf("\n GAME OVER! The word was:%s\n",word_to_guess);
    }
    return has_won;
}

int main() {
    srand(time(NULL)); 
    char play_again='y';
    while (play_again=='y'||play_again=='Y') {
        play_round();

        printf("\n\nDo you want to play another round?(y/n):");
        char buffer[10];
        if (fgets(buffer,sizeof(buffer),stdin)==NULL) {
            play_again='n';
        } else {
            sscanf(buffer," %c",&play_again);
            play_again=tolower(play_again);
        }
    }

    printf("\nThank you for playing! Exiting game.\n");
    return 0;
}
