/*
 * student.c - registration, login and the progress screen.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "codenest.h"

/* Count how many bits are 1 (used for "lessons viewed" and so on). */
int count_bits(unsigned mask) {
    int count = 0;

    while (mask != 0) {
        count += (int)(mask & 1u);
        mask >>= 1;
    }

    return count;
}

/* Compare two names, ignoring upper/lower case. Returns 1 if the same. */
static int same_name(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }

    return *a == *b;
}

/* Find a student by username. Returns the position, or -1 if not found. */
static int find_student(const Student list[], int count, const char *name) {
    int i;

    for (i = 0; i < count; i++) {
        if (same_name(list[i].username, name)) {
            return i;
        }
    }

    return -1;
}

/* The next free student ID. */
static int next_id(const Student list[], int count) {
    int highest = FIRST_STUDENT_ID - 1;
    int i;

    for (i = 0; i < count; i++) {
        if (list[i].id > highest) {
            highest = list[i].id;
        }
    }

    return highest + 1;
}

/*
 * Ask for one word (a username or a password) and check it.
 * Returns 1 and fills dest when it is fine, otherwise prints why not.
 */
static int ask_word(const char *prompt, char *dest, int max_len,
                    const char *what) {
    char text[128];

    printf("%s", prompt);

    if (!read_line(text, sizeof text)) {
        return 0;
    }

    if (text[0] == '\0') {
        printf("%s cannot be empty.\n", what);
        return 0;
    }

    if ((int)strlen(text) >= max_len) {
        printf("%s can have at most %d characters.\n", what, max_len - 1);
        return 0;
    }

    if (strpbrk(text, " \t") != NULL) {
        printf("%s cannot contain spaces.\n", what);
        return 0;
    }

    snprintf(dest, (size_t)max_len, "%s", text);
    return 1;
}

/* Create a new student account. */
void student_register(void) {
    static Student all[MAX_STUDENTS];
    Student s;
    int count;

    show_title("REGISTRATION");
    count = students_load(all, MAX_STUDENTS);

    if (count >= MAX_STUDENTS) {
        mascot_message("The student list is full.");
        return;
    }

    memset(&s, 0, sizeof s);

    if (!ask_word("Choose username: ", s.username, USER_LEN, "Username")) {
        return;
    }

    if (find_student(all, count, s.username) >= 0) {
        puts("That username already exists.");
        return;
    }

    if (!ask_word("Choose password: ", s.password, PASS_LEN, "Password")) {
        return;
    }

    s.id = next_id(all, count);
    all[count++] = s;

    if (students_save(all, count)) {
        mascot_success("Registration successful!");
        printf("Your student ID is %d. You can now log in.\n", s.id);
    }
}

/* Log in. Returns 1 and fills *out when the details are correct. */
int student_login(Student *out) {
    static Student all[MAX_STUDENTS];
    char username[128];
    char password[128];
    int count;
    int position;

    show_title("LOGIN");
    count = students_load(all, MAX_STUDENTS);

    if (count == 0) {
        puts("No accounts found. Register first.");
        return 0;
    }

    printf("Username: ");
    if (!read_line(username, sizeof username)) {
        return 0;
    }

    printf("Password: ");
    if (!read_line(password, sizeof password)) {
        return 0;
    }

    position = find_student(all, count, username);

    if (position < 0 || strcmp(all[position].password, password) != 0) {
        puts("Incorrect username or password.");
        return 0;
    }

    *out = all[position];
    return 1;
}

/* Save one student's progress back into the students file. */
void student_save(const Student *s) {
    static Student all[MAX_STUDENTS];
    int count = students_load(all, MAX_STUDENTS);
    int i;

    for (i = 0; i < count; i++) {
        if (all[i].id == s->id) {
            all[i] = *s;
            students_save(all, count);
            return;
        }
    }

    puts("Could not save progress: student not found.");
}

/* The "View My Progress" screen. */
void student_show_progress(const Student *s) {
    show_title("MY PROGRESS");

    printf("👤 %s (ID %d)\n\n", s->username, s->id);
    printf("⭐ Points:             %d\n", s->points);
    printf("🧠 Quizzes completed:  %d\n", s->quizzes);

    printf("📚 Lessons viewed:     ");
    show_bar(count_bits(s->lessons_mask), lessons_total());

    printf("💻 Assignments done:   ");
    show_bar(count_bits(s->assignments_mask), assignments_total());

    printf("\n🕒 Recent sessions:\n");
    session_print(s->id, 5);
}
