/*
 * mascot.c - Nesty the bird talks to the student.
 */

#include <stdio.h>
#include "codenest.h"

void mascot_welcome(void) {
    printf("\n");
    printf(COLOR_CYAN "====================================" COLOR_RESET "\n");
    printf(COLOR_MAGENTA "          🌈 CODE NEST 🌈" COLOR_RESET "\n");
    printf(COLOR_CYAN "====================================" COLOR_RESET "\n");

    printf("\n       🐦  Meet Nesty!  🐣\n\n");

    printf(COLOR_YELLOW);
    printf("   Hello, future C programmer!\n");
    printf("   Ready to learn something amazing?\n");
    printf(COLOR_RESET);

    printf("\n       📚 Learn  💻 Code  ⭐ Grow\n");
}

void mascot_message(const char *message) {
    printf(COLOR_YELLOW "\n🐦 Nesty says: %s\n" COLOR_RESET, message);
}

void mascot_success(const char *message) {
    printf(COLOR_GREEN "\n🎉 %s ⭐\n" COLOR_RESET, message);
}

void mascot_hint(const char *message) {
    printf(COLOR_CYAN "\n💡 Nesty's hint: %s\n" COLOR_RESET, message);
}

void mascot_invalid_choice(void) {
    printf("\n" COLOR_RED "Oops! Invalid choice!" COLOR_RESET "\n");
    printf("Please enter one of the given choices.\n");

    printf("\n🐦 Nesty says:\n");
    printf(COLOR_YELLOW);
    printf("Don't give up, little coder! 🌟\n");
    printf("Every mistake is a chance to learn.\n");
    printf("Keep going and become a C programming star! 🚀💻\n");
    printf(COLOR_RESET);
}
