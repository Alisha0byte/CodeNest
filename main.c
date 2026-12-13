/*
 * main.c - Code Nest: the main menu.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "codenest.h"

/* Draw the main menu. */
static void show_main_menu(const Student *current) {
    show_title("MAIN MENU 🌈");

    if (current != NULL) {
        printf("👤 Logged in as: %s (ID %d)\n\n", current->username, current->id);
    }

    puts("1. 📝 Student Registration");
    puts("2. 🔐 Student Login");
    puts("3. 📚 Browse Lessons");
    puts("4. 🧠 Practice Quiz");
    puts("5. 💻 Assignments");
    puts("6. ⭐ View My Progress");
    puts("7. 🛠️  Admin Panel");
    puts("8. 🚪 Logout");
    puts("0. ❌ Exit");
}

/* Say goodbye (and close the session if someone is logged in). */
static void say_goodbye(int logged_in) {
    if (logged_in) {
        session_end("EXIT");
    }

    mascot_success("Thanks for learning with Code Nest!");
    puts("Keep coding and keep growing! 🌱");
}

/*
 * The student typed something that is not a menu choice.
 * Offer to start again or exit. Returns 1 if they want to exit.
 */
static int handle_invalid_choice(void) {
    int choice;

    mascot_invalid_choice();
    puts("\n1. 🔄 Start Again");
    puts("2. 🚪 Exit Code Nest");

    choice = ask_number("\nEnter your choice: ", 1, 2);
    return choice != 1;
}

/* Log a student in (ending any session that was already running). */
static void do_login(Student *current, int *logged_in) {
    Student student;

    if (!student_login(&student)) {
        return;
    }

    if (*logged_in) {
        session_end("LOGOUT");
    }

    *current = student;
    *logged_in = 1;
    session_start(current);
    mascot_success("Welcome back! Let's continue learning!");
}

/* Log the student out. */
static void do_logout(int *logged_in) {
    if (!*logged_in) {
        mascot_message("You are not logged in.");
        return;
    }

    session_end("LOGOUT");
    *logged_in = 0;
    mascot_message("You have logged out. See you soon!");
}

/* Run a feature that needs a logged-in student. */
static int need_login(int logged_in, const char *message) {
    if (!logged_in) {
        mascot_message(message);
    }

    return logged_in;
}

/* Carry out one menu choice (1 to 8). */
static void run_choice(int choice, Student *current, int *logged_in) {
    switch (choice) {
        case 1:
            student_register();
            break;
        case 2:
            do_login(current, logged_in);
            break;
        case 3:
            lessons_menu(*logged_in ? current : NULL);
            break;
        case 4:
            if (need_login(*logged_in, "Please log in before starting a quiz!")) {
                quiz_start(current);
            }
            break;
        case 5:
            if (need_login(*logged_in, "Please log in to access assignments!")) {
                assignments_menu(current);
            }
            break;
        case 6:
            if (need_login(*logged_in, "Please log in to see your progress!")) {
                student_show_progress(current);
            }
            break;
        case 7:
            admin_menu();
            break;
        case 8:
            do_logout(logged_in);
            break;
    }
}

int main(void) {
    Student current;
    int logged_in = 0;
    int choice;

    ui_init();
    storage_init();
    questions_init();
    srand((unsigned)time(NULL));

    clear_screen();
    mascot_welcome();
    wait_for_enter();

    for (;;) {
        show_main_menu(logged_in ? &current : NULL);
        choice = read_number("\n🐣 Enter your choice: ", 0, 8);

        if (choice == INPUT_EOF || choice == 0) {
            break;
        }

        if (choice == INPUT_INVALID) {
            if (handle_invalid_choice()) {
                break;
            }
            continue;
        }

        run_choice(choice, &current, &logged_in);
        wait_for_enter();
    }

    say_goodbye(logged_in);
    return 0;
}
