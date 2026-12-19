/*
 * Word Guessing Game - Enhanced Version
 * Extra features: ASCII hangman, words loaded from a file, difficulty levels,
 * and a high score saved in a file.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS     50
#define MAX_LEN       20
#define MAX_ATTEMPTS  6
#define WORD_FILE     "words.txt"
#define SCORE_FILE    "highscore.txt"

char wordList[MAX_WORDS][MAX_LEN];
int  wordCount = 0;

/* Used when words.txt is not found */
const char *defaultWords[] = {"computer", "program", "variable",
                              "pointer", "function", "compiler"};

void loadWords(void)
{
    FILE *fp = fopen(WORD_FILE, "r");
    int i;
    if (fp != NULL) {
        while (wordCount < MAX_WORDS &&
               fscanf(fp, "%19s", wordList[wordCount]) == 1)
            wordCount++;
        fclose(fp);
    }
    if (wordCount == 0) {                 /* fall back to built-in words */
        for (i = 0; i < 6; i++)
            strcpy(wordList[i], defaultWords[i]);
        wordCount = 6;
    }
}

int readHighScore(void)
{
    int hs = 0;
    FILE *fp = fopen(SCORE_FILE, "r");
    if (fp != NULL) {
        if (fscanf(fp, "%d", &hs) != 1)
            hs = 0;
        fclose(fp);
    }
    return hs;
}

void saveHighScore(int score)
{
    FILE *fp = fopen(SCORE_FILE, "w");
    if (fp != NULL) {
        fprintf(fp, "%d\n", score);
        fclose(fp);
    }
}

void drawHangman(int wrong)
{
    printf("\n  +---+\n");
    printf("  |   %c\n", wrong >= 1 ? 'O' : ' ');
    printf("  |  %c%c%c\n", wrong >= 3 ? '/' : ' ',
                            wrong >= 2 ? '|' : ' ',
                            wrong >= 4 ? '\\' : ' ');
    printf("  |  %c %c\n", wrong >= 5 ? '/' : ' ',
                           wrong >= 6 ? '\\' : ' ');
    printf("  |\n=====\n");
}

int chooseAttempts(void)
{
    int level, c;
    printf("Choose difficulty: 1-Easy  2-Medium  3-Hard : ");
    if (scanf("%d", &level) != 1) {
        while ((c = getchar()) != '\n' && c != EOF)
            ;                       /* discard the invalid input */
        return MAX_ATTEMPTS;
    }
    if (level == 1) return 8;
    if (level == 3) return 4;
    return MAX_ATTEMPTS;
}

int playRound(int maxAttempts)
{
    const char *word = wordList[rand() % wordCount];
    int len = strlen(word), i, wrong = 0, found, solved;
    int guessed[MAX_LEN] = {0};
    char used[27] = {0};
    int usedCount = 0;
    char ch;

    while (wrong < maxAttempts) {
        solved = 1;
        printf("\nWord: ");
        for (i = 0; i < len; i++) {
            if (guessed[i]) printf("%c ", word[i]);
            else { printf("_ "); solved = 0; }
        }
        printf("\n");
        if (solved) {
            printf("You won! Attempts left: %d\n", maxAttempts - wrong);
            return (maxAttempts - wrong) * 10;
        }
        drawHangman(wrong * 6 / maxAttempts);
        printf("Used: %s\nEnter a letter: ", used);
        if (scanf(" %c", &ch) != 1) return 0;
        ch = tolower(ch);
        if (!isalpha(ch) || strchr(used, ch) != NULL) {
            printf("Invalid or repeated letter.\n");
            continue;
        }
        used[usedCount++] = ch;
        for (i = 0, found = 0; i < len; i++)
            if (word[i] == ch) { guessed[i] = 1; found = 1; }
        if (!found) wrong++;
    }
    drawHangman(6);
    printf("You lost! The word was \"%s\".\n", word);
    return 0;
}

int main(void)
{
    int score = 0, high, attempts;
    char again;

    srand((unsigned)time(NULL));
    loadWords();
    high = readHighScore();
    printf("*** WORD GUESSING GAME (Enhanced) ***\n");
    printf("High score: %d\n", high);
    attempts = chooseAttempts();

    do {
        score += playRound(attempts);
        printf("Score: %d\nPlay again? (y/n): ", score);
        scanf(" %c", &again);
    } while (tolower(again) == 'y');

    if (score > high) {
        printf("New high score: %d!\n", score);
        saveHighScore(score);
    }
    return 0;
}
