/*
 * admin.c - the admin panel: questions, students, progress and sessions.
 */

#include <stdio.h>
#include <string.h>
#include "codenest.h"

/* Change this password before sharing the project. */
#define ADMIN_PASSWORD  "nest-admin"

/* Ask for the admin password (3 tries). Returns 1 if it is correct. */
static int admin_login(void) {
    char password[128];
    int tries;

    for (tries = 0; tries < 3; tries++) {
        printf("Admin password: ");

        if (!read_line(password, sizeof password)) {
            return 0;
        }

        if (strcmp(password, ADMIN_PASSWORD) == 0) {
            return 1;
        }

        puts("Wrong password.");
    }

    puts("Too many wrong attempts.");
    return 0;
}

/* The file uses '|' to separate fields, so swap it for '/'. */
static void clean_text(char *text) {
    char *bar;

    while ((bar = strchr(text, '|')) != NULL) {
        *bar = '/';
    }
}

/* Ask for a line of text. Returns 0 if the input ended. */
static int ask_text(const char *prompt, char *dest, size_t size) {
    do {
        printf("%s", prompt);

        if (!read_line(dest, size)) {
            return 0;
        }
    } while (dest[0] == '\0');

    clean_text(dest);
    return 1;
}

/* Ask for the question, four options, the answer and the week. */
static int ask_question_details(Question *q) {
    char prompt[32];
    int i;

    if (!ask_text("Enter question: ", q->text, sizeof q->text)) {
        return 0;
    }

    for (i = 0; i < 4; i++) {
        snprintf(prompt, sizeof prompt, "Option %d: ", i + 1);

        if (!ask_text(prompt, q->options[i], sizeof q->options[i])) {
            return 0;
        }
    }

    q->answer = ask_number("Correct option (1-4): ", 1, 4);
    q->week = ask_number("Which week is it from (1-6): ", 1, 6);

    printf("Short explanation (press ENTER to skip): ");
    read_line(q->explanation, sizeof q->explanation);
    clean_text(q->explanation);

    if (q->explanation[0] == '\0') {
        snprintf(q->explanation, sizeof q->explanation, "No explanation yet.");
    }

    return q->answer >= 1 && q->week >= 1;
}

/* Option 1: add a question to the bank. */
static void add_question(void) {
    Question q;

    show_title("ADD A QUESTION");

    if (ask_question_details(&q) && questions_add(&q)) {
        mascot_success("Question saved!");
    }
}

/* Option 2: list every question in the bank. */
static void show_questions(void) {
    static Question list[MAX_QUESTIONS];
    int count = questions_load(list, MAX_QUESTIONS);
    int i;

    show_title("QUESTION BANK");

    if (count == 0) {
        puts("No questions yet.");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("%2d. [Week %d] %s\n", i + 1, list[i].week, list[i].text);
        printf("      Answer: %s\n", list[i].options[list[i].answer - 1]);
    }

    printf("\nTotal questions: %d\n", count);
}

/* Option 3: how many students are registered, with their IDs. */
static void show_students(void) {
    static Student list[MAX_STUDENTS];
    int count = students_load(list, MAX_STUDENTS);
    int i;

    show_title("REGISTERED STUDENTS");
    printf("Number of students registered: %d\n\n", count);

    if (count == 0) {
        return;
    }

    printf("%-8s %s\n", "ID", "Username");
    printf("-------- --------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-8d %s\n", list[i].id, list[i].username);
    }
}

/* Option 4: a table with every student's progress. */
static void show_progress_table(void) {
    static Student list[MAX_STUDENTS];
    int count = students_load(list, MAX_STUDENTS);
    char lessons[16];
    char assignments[16];
    int i;

    show_title("STUDENT PROGRESS");

    if (count == 0) {
        puts("No students yet.");
        return;
    }

    printf("%-6s %-16s %6s %8s %9s %12s\n", "ID", "Username", "Points",
           "Quizzes", "Lessons", "Assignments");
    printf("------ ---------------- ------ -------- --------- ------------\n");

    for (i = 0; i < count; i++) {
        snprintf(lessons, sizeof lessons, "%d/%d",
                 count_bits(list[i].lessons_mask), lessons_total());
        snprintf(assignments, sizeof assignments, "%d/%d",
                 count_bits(list[i].assignments_mask), assignments_total());

        printf("%-6d %-16s %6d %8d %9s %12s\n", list[i].id, list[i].username,
               list[i].points, list[i].quizzes, lessons, assignments);
    }
}

/* Option 5: the newest sessions of one student, or of everyone. */
static void show_sessions(void) {
    int id;

    show_title("STUDENT SESSIONS");
    id = ask_number("Student ID (0 for everyone): ", 0, 999999);

    if (id == INPUT_EOF) {
        return;
    }

    puts("\nNewest sessions:");
    session_print(id, 20);
}

/* The admin menu. */
void admin_menu(void) {
    int choice;

    show_title("ADMIN PANEL");

    if (!admin_login()) {
        return;
    }

    for (;;) {
        show_title("ADMIN PANEL");
        puts("1. Add a question");
        puts("2. View question bank");
        puts("3. View number of students registered");
        puts("4. View student progress");
        puts("5. View student sessions");
        puts("0. Back to main menu");

        choice = ask_number("\nEnter your choice: ", 0, 5);

        if (choice <= 0) {
            return;
        }

        switch (choice) {
            case 1: add_question();        break;
            case 2: show_questions();      break;
            case 3: show_students();       break;
            case 4: show_progress_table(); break;
            case 5: show_sessions();       break;
        }

        wait_for_enter();
    }
}
