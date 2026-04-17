#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#include "hangman.h"

void clearBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

// Credit: https://ascii.co.uk/art/hangman
void showHangmanText(void)
{
    printf(" _                                             \n");
    printf("| |                                            \n");
    printf("| |__   __ _ _ __   __ _ _ __ ___   __ _ _ __  \n");
    printf("| '_ \\ / _` | '_ \\ / _` | '_ ` _ \\ / _` | '_ \\ \n");
    printf("| | | | (_| | | | | (_| | | | | | | (_| | | | |\n");
    printf("|_| |_|\\__,_|_| |_|\\__, |_| |_| |_|\\__,_|_| |_|\n");
    printf("                    __/ |                      \n");
    printf("                   |___/                       \n");
}

// Credit: https://gist.github.com/chrishorton/8510732aa9a80a03c829b09f12e20d9c
void checkAttempts(int attempts)
{
    if (attempts == HANGED)
    {
        printf(" +--+\n");
        printf(" |  |\n");
        printf(" O  |\n");
        printf("/|\\|\n");
        printf("/ \\|\n");
        printf("    |\n");
        printf("=====\n");
    }
    else if (attempts == HALF_HANGED)
    {
        printf(" +--+\n");
        printf(" |  |\n");
        printf(" O  |\n");
        printf("/|\\|\n");
        printf("    |\n");
        printf("    |\n");
        printf("=====\n");
    }
    else if (attempts == CHILLING)
    {
        printf(" +--+\n");
        printf(" |  |\n");
        printf("    |\n");
        printf("    |\n");
        printf("    |\n");
        printf("    |\n");
        printf("=====\n");
    }
}

int main()
{
    void showHangmanText(void);
    printf("Hangman game by Pedrex25\n");

    int win = 0;
    int attempts = 3;
    int ommited_letters = 3;

    char *words[] = {
        "bungalow", "jigsaw", "whisper", "bamboo", "oxygen",
        "squawk", "zombie", "awkward", "yacht", "jazz", "crypt", "hyphen", "sphinx"};

    int array_size = sizeof(words) / sizeof(words[0]);

    srand(time(NULL));

    // By default, rand() gives the same sequence of numbers each time you run the program
    int rand_num = rand() % array_size;

    char *original_word = words[rand_num];

    /*
    Malloc reserves a block of memory and returns
    the first memory address of the block, in this case, the first byte (letter) of the string
    until it finds the \0 (+1). The sizeof(char) is for adapting to different systems or operating systems.
    Because different systems might reverse different sizes for a char.
    */
    char *word = malloc((strlen(original_word) + 1) * sizeof(char)); // Copies the string from the original word

    for (int i = 0; i < strlen(original_word) + 1; i++)
    {
        word[i] = original_word[i];
    }

    int word_lenght = strlen(word);

    // Ommits 3 letters from the word
    int counter = 0;
    while (counter < ommited_letters)
    {
        rand_num = rand() % word_lenght;

        if (word[rand_num] != '_')
        {
            word[rand_num] = '_';
            counter++;
        }
    }

    printf("The word is: %s\n", word);

    do
    {
        // Checks the ASCII table to check if the input corresponds to letters only
        char is_letter = 0;
        char user_guess;
        char idx_upper_case_min = 65;
        char idx_upper_case_max = 90;
        char idx_lower_case_min = 97;
        char idx_lower_case_max = 123;
        while (!is_letter)
        {
            printf("Guess a letter (Only the first letter is considered): ");
            scanf("%c", &user_guess);
            clearBuffer();

            if (user_guess < idx_upper_case_min)
                printf("%c is not a letter. Only letters are available\n", user_guess);
            else if (user_guess > idx_upper_case_max && user_guess < idx_lower_case_min)
                printf("%c is not a letter. Only letters are available\n", user_guess);
            else if (user_guess > idx_lower_case_max)
                printf("%c is not a letter. Only letters are available\n", user_guess);
            else
                is_letter = 1;
        }

        // Checks the ASCII table and gets the lower case version of the given letter
        char letter_lowered = 0;
        char current_idx = 65;
        while (!letter_lowered)
        {
            int sum_value = user_guess + 32;

            if (sum_value > idx_lower_case_max)
                break;

            if (sum_value != current_idx)
                current_idx++;
            else
            {
                user_guess = current_idx;
                letter_lowered = 1;
            }
        }

        // Checks if the given letter matches any letter in the original word
        int found_letter = 0;
        for (int i = 0; i < word_lenght; i++)
        {
            if (user_guess == original_word[i] && word[i] == '_')
            {
                word[i] = user_guess;
                printf("You got the '%c' right in %s!\n", user_guess, word);
                found_letter = 1;
            }
        }

        if (!found_letter)
        {
            attempts--;
            printf("No %c in the word %s. %d attempts left\n", user_guess, word, attempts);
        }

        if (strcmp(word, original_word) == 0)
        {
            printf("You got the word congratulations!\n");
            win = 1;
        }

        if (attempts == HANGED)
        {
            checkAttempts(attempts);
            printf("Game Over. No more attempts left\n");
            printf("The word was: %s\n", original_word);
            break;
        }
        else if (attempts == HALF_HANGED)
            checkAttempts(attempts);
        else if (attempts == CHILLING)
            checkAttempts(attempts);

    } while (!win);

    return 0;
}