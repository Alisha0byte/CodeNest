/*
 * assignments.c - guided coding assignments.
 * Students write the code in an online C compiler, then report that
 * they are done. (The program does not check the code itself.)
 */

#include <stdio.h>
#include "codenest.h"

/* The online C compiler students are sent to. Change it here if needed. */
#define COMPILER_URL  "https://www.onlinegdb.com/online_c_compiler"

#define POINTS_PER_ASSIGNMENT  20
#define HINTS_PER_ASSIGNMENT   3

typedef struct {
    const char *title;
    const char *task;
    const char *hints[HINTS_PER_ASSIGNMENT];
} Assignment;

static const Assignment assignments[] = {
    {
        "Print a greeting",
        "Write a C program that prints Hello, Code Nest!",
        {
            "Include stdio.h at the top of your program.",
            "Use printf to print the message.",
            "Put the printf line inside main()."
        }
    },
    {
        "Add two integers",
        "Read two integers and print their sum.",
        {
            "Declare two int variables.",
            "Read the values with scanf (remember the & sign).",
            "Print a + b with printf."
        }
    }
};

#define ASSIGNMENT_COUNT ((int)(sizeof assignments / sizeof assignments[0]))

/* How many assignments there are. */
int assignments_total(void) {
    return ASSIGNMENT_COUNT;
}

/* Has this student already finished assignment number n (0, 1, ...)? */
static int is_done(const Student *s, int n) {
    return (s->assignments_mask & (1u << n)) != 0;
}

/* Record that the student finished an assignment. */
static void record_done(Student *s, int n) {
    char detail[100];
    char message[64];

    if (is_done(s, n)) {
        mascot_message("You already finished this one. Try another assignment!");
        return;
    }

    s->assignments_mask |= 1u << n;
    s->points += POINTS_PER_ASSIGNMENT;
    student_save(s);

    snprintf(detail, sizeof detail, "%s, +%d points",
             assignments[n].title, POINTS_PER_ASSIGNMENT);
    session_log("ASSIGNMENT", detail);

    snprintf(message, sizeof message, "Completion recorded! +%d points!",
             POINTS_PER_ASSIGNMENT);
    mascot_success(message);
}

/* Show the task, the hints shown so far, and the compiler link. */
static void show_task(const Assignment *a, int hints_shown) {
    int i;

    show_title("ASSIGNMENT");
    printf(COLOR_GREEN "%s" COLOR_RESET "\n\n", a->title);
    printf("Task: %s\n", a->task);

    for (i = 0; i < hints_shown; i++) {
        printf("Hint %d: %s\n", i + 1, a->hints[i]);
    }

    printf("\n🌐 Write and run your code here:\n   %s\n", COMPILER_URL);
    puts("   (Paste your code, click Run, and check the output.)");
}

/* Work on one assignment: read hints, then report when finished. */
static void work_on(Student *s, int n) {
    int hints_shown = 0;
    int choice;

    for (;;) {
        show_task(&assignments[n], hints_shown);

        puts("\n1. Show the next hint");
        puts("2. I finished it!");
        puts("0. Back to the assignment list");

        choice = ask_number("\nEnter your choice: ", 0, 2);

        if (choice <= 0) {
            return;
        }

        if (choice == 2) {
            record_done(s, n);
            wait_for_enter();
            return;
        }

        if (hints_shown < HINTS_PER_ASSIGNMENT) {
            hints_shown++;
        }
    }
}

/* The assignments menu. */
void assignments_menu(Student *s) {
    int choice;
    int i;

    for (;;) {
        show_title("ASSIGNMENTS");

        for (i = 0; i < ASSIGNMENT_COUNT; i++) {
            printf("%d. %s %s\n", i + 1, assignments[i].title,
                   is_done(s, i) ? "✅" : "");
        }

        puts("\n0. Back to main menu");
        printf("\n🌐 Online C compiler: %s\n", COMPILER_URL);

        choice = ask_number("\nChoose an assignment: ", 0, ASSIGNMENT_COUNT);

        if (choice <= 0) {
            return;
        }

        work_on(s, choice - 1);
    }
}
