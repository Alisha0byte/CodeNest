/*
 * ui.c - clearing the screen, titles, and safe keyboard input.
 * All reading from the keyboard goes through read_line(), so very
 * long input can never spill into the next question.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codenest.h"

#ifdef _WIN32
#include <windows.h>
#endif

/* Prepare the terminal (Windows needs help to show colours and emoji). */
void ui_init(void) {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    SetConsoleOutputCP(65001);
    if (GetConsoleMode(out, &mode)) {
        SetConsoleMode(out, mode | 0x0004);   /* enable colour codes */
    }
#endif
}

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

/* Pause until the student presses ENTER. */
void wait_for_enter(void) {
    char buffer[8];

    printf("\nPress ENTER to continue...");
    read_line(buffer, sizeof buffer);
}

/* Clear the screen and draw the title banner. */
void show_title(const char *title) {
    clear_screen();
    printf("\n" COLOR_CYAN "====================================" COLOR_RESET "\n");
    printf(COLOR_YELLOW "   🐦 CODE NEST - %s" COLOR_RESET "\n", title);
    printf(COLOR_CYAN "====================================" COLOR_RESET "\n\n");
}

/* Draw a progress bar such as [██████░░░░] 6/13 */
void show_bar(int done, int total) {
    int filled = 0;
    int i;

    if (total > 0) {
        filled = done * 10 / total;
    }

    printf("[");
    for (i = 0; i < 10; i++) {
        printf(i < filled ? "█" : "░");
    }
    printf("] %d/%d\n", done, total);
}

/*
 * Read one line into buffer (without the newline).
 * Returns 1 on success and 0 when the input has ended.
 * A line longer than the buffer is cut short and the rest is thrown away.
 */
int read_line(char *buffer, size_t size) {
    size_t length;
    int ch;

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* skip the rest of the long line */
        }
    }

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }

    return 1;
}

/*
 * Ask for a number from min to max (both 0 or higher).
 * Returns the number, INPUT_INVALID for any other text,
 * or INPUT_EOF when the input has ended.
 */
int read_number(const char *prompt, int min, int max) {
    char line[64];
    char *end;
    long number;

    printf("%s", prompt);

    if (!read_line(line, sizeof line)) {
        return INPUT_EOF;
    }

    number = strtol(line, &end, 10);

    if (end == line) {
        return INPUT_INVALID;
    }

    while (*end == ' ' || *end == '\t') {
        end++;
    }

    if (*end != '\0' || number < min || number > max) {
        return INPUT_INVALID;
    }

    return (int)number;
}

/* Like read_number, but keeps asking until the answer is valid. */
int ask_number(const char *prompt, int min, int max) {
    int number;

    for (;;) {
        number = read_number(prompt, min, max);

        if (number != INPUT_INVALID) {
            return number;
        }

        printf("Please enter a number from %d to %d.\n", min, max);
    }
}
