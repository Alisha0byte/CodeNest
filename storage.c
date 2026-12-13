/*
 * storage.c - saving and loading.
 *   students.txt : one student per line
 *   sessions.txt : one line for every event (login, lesson, quiz ...)
 *
 * Session line format:  session_id|student_id|date and time|event|detail
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "codenest.h"

#ifdef _WIN32
#include <direct.h>
#define MAKE_DIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MAKE_DIR(path) mkdir(path, 0777)
#endif

#define LINE_LEN   200
#define MAX_SHOWN  20

/* The session that is running right now (0 means nobody is logged in). */
static int current_student = 0;
static int current_session = 0;

/* Create the data folder if it does not exist yet. */
void storage_init(void) {
    MAKE_DIR("data");
}

/*
 * Cut a line at every '|' and point fields[] at the pieces.
 * Returns how many pieces were found (at most max).
 * The last piece keeps any '|' characters that remain.
 */
int split_fields(char *line, char *fields[], int max) {
    int count = 0;
    char *bar;

    fields[count++] = line;

    while (count < max && (bar = strchr(fields[count - 1], '|')) != NULL) {
        *bar = '\0';
        fields[count++] = bar + 1;
    }

    return count;
}

/* ---------- Students ---------- */

/* Read all students from the file. Returns how many were read. */
int students_load(Student list[], int max) {
    FILE *f = fopen(STUDENTS_FILE, "r");
    char line[256];
    Student s;
    int count = 0;

    if (f == NULL) {
        return 0;
    }

    while (count < max && fgets(line, sizeof line, f) != NULL) {
        /* %31s matches USER_LEN and PASS_LEN (32) */
        if (sscanf(line, "%d %31s %31s %d %d %u %u", &s.id, s.username,
                   s.password, &s.points, &s.quizzes,
                   &s.assignments_mask, &s.lessons_mask) == 7) {
            list[count++] = s;
        }
    }

    fclose(f);
    return count;
}

/* Write all students to the file. Returns 1 on success, 0 on failure. */
int students_save(const Student list[], int count) {
    FILE *f = fopen(STUDENTS_FILE ".tmp", "w");
    int i;

    if (f == NULL) {
        perror("Could not save students");
        return 0;
    }

    fprintf(f, "# id username password points quizzes "
               "assignments_mask lessons_mask\n");

    for (i = 0; i < count; i++) {
        fprintf(f, "%d %s %s %d %d %u %u\n", list[i].id, list[i].username,
                list[i].password, list[i].points, list[i].quizzes,
                list[i].assignments_mask, list[i].lessons_mask);
    }

    if (fclose(f) != 0) {
        perror("Could not save students");
        return 0;
    }

#ifdef _WIN32
    remove(STUDENTS_FILE);   /* Windows cannot rename over an existing file */
#endif

    if (rename(STUDENTS_FILE ".tmp", STUDENTS_FILE) != 0) {
        perror("Could not save students");
        return 0;
    }

    return 1;
}

/* ---------- Sessions ---------- */

/* The next unused session number. */
static int next_session_id(void) {
    FILE *f = fopen(SESSIONS_FILE, "r");
    char line[LINE_LEN];
    int highest = 0;
    int id;

    if (f == NULL) {
        return 1;
    }

    while (fgets(line, sizeof line, f) != NULL) {
        id = atoi(line);
        if (id > highest) {
            highest = id;
        }
    }

    fclose(f);
    return highest + 1;
}

/* Add one line to the session log right away. */
static void write_event(const char *event, const char *detail) {
    FILE *f = fopen(SESSIONS_FILE, "a");
    char when[32];
    time_t now = time(NULL);

    if (f == NULL) {
        return;
    }

    strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S", localtime(&now));
    fprintf(f, "%d|%d|%s|%s|%s\n", current_session, current_student,
            when, event, detail);
    fclose(f);
}

/* A student logged in: start a new session. */
void session_start(const Student *s) {
    current_student = s->id;
    current_session = next_session_id();
    write_event("LOGIN", "Logged in");
}

/* Record something the student did (ignored if nobody is logged in). */
void session_log(const char *event, const char *detail) {
    if (current_session != 0) {
        write_event(event, detail);
    }
}

/* Close the running session (LOGOUT or EXIT). */
void session_end(const char *event) {
    if (current_session == 0) {
        return;
    }

    write_event(event, strcmp(event, "LOGOUT") == 0 ? "Logged out"
                             : "Closed the program");
    current_session = 0;
    current_student = 0;
}

/*
 * Collect the newest session lines for one student (0 = everyone).
 * Returns how many lines were stored in lines[].
 */
static int collect_sessions(int student_id, int max_lines,
                            char lines[][LINE_LEN]) {
    FILE *f = fopen(SESSIONS_FILE, "r");
    char line[LINE_LEN];
    char copy[LINE_LEN];
    char *fields[5];
    int count = 0;
    int i;

    if (f == NULL) {
        return 0;
    }

    while (fgets(line, sizeof line, f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        snprintf(copy, sizeof copy, "%s", line);

        if (split_fields(copy, fields, 5) < 5) {
            continue;
        }

        if (student_id != 0 && atoi(fields[1]) != student_id) {
            continue;
        }

        if (count == max_lines) {            /* drop the oldest line */
            for (i = 1; i < count; i++) {
                strcpy(lines[i - 1], lines[i]);
            }
            count--;
        }

        strcpy(lines[count++], line);
    }

    fclose(f);
    return count;
}

/* Print one stored session line in a readable way. */
static void print_session_line(char *line, int show_student) {
    char *fields[5];

    split_fields(line, fields, 5);
    printf("  #%-3s %s  ", fields[0], fields[2]);

    if (show_student) {
        printf("ID %-5s ", fields[1]);
    }

    printf("%-11s %s\n", fields[3], fields[4]);
}

/* Show the newest session lines for a student (0 = every student). */
void session_print(int student_id, int max_lines) {
    char lines[MAX_SHOWN][LINE_LEN];
    int count;
    int i;

    if (max_lines > MAX_SHOWN) {
        max_lines = MAX_SHOWN;
    }

    count = collect_sessions(student_id, max_lines, lines);

    if (count == 0) {
        puts("  No sessions recorded yet.");
        return;
    }

    for (i = 0; i < count; i++) {
        print_session_line(lines[i], student_id == 0);
    }
}
