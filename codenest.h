/*
 * codenest.h - the one shared header for Code Nest.
 * Every .c file includes this, so all the types, constants and
 * function declarations live in a single easy-to-find place.
 */

#ifndef CODENEST_H
#define CODENEST_H

#include <stddef.h>

/* ---------- Sizes ---------- */
#define USER_LEN          32
#define PASS_LEN          32
#define TEXT_LEN          200
#define OPTION_LEN        80
#define MAX_STUDENTS      1000
#define MAX_QUESTIONS     200
#define FIRST_STUDENT_ID  1001

/* ---------- Data files (all plain text, all inside data/) ---------- */
#define STUDENTS_FILE   "data/students.txt"
#define QUESTIONS_FILE  "data/questions.txt"
#define ANSWERED_FILE   "data/answered.txt"
#define SESSIONS_FILE   "data/sessions.txt"

/* ---------- Results of reading a number ---------- */
#define INPUT_INVALID  -1   /* the text was not a valid choice */
#define INPUT_EOF      -2   /* input ended (Ctrl+D / Ctrl+Z)   */

/* ---------- Terminal colours ---------- */
#define COLOR_RESET    "\033[0m"
#define COLOR_RED      "\033[31m"
#define COLOR_GREEN    "\033[32m"
#define COLOR_YELLOW   "\033[33m"
#define COLOR_MAGENTA  "\033[35m"
#define COLOR_CYAN     "\033[36m"

/* ---------- Data types ---------- */

/* One student. The two masks remember which lessons / assignments are
 * done: bit number N is 1 when item N has been completed. */
typedef struct {
    int id;
    char username[USER_LEN];
    char password[PASS_LEN];
    int points;
    int quizzes;
    unsigned assignments_mask;
    unsigned lessons_mask;
} Student;

/* One multiple-choice quiz question. */
typedef struct {
    char text[TEXT_LEN];
    char options[4][OPTION_LEN];
    int answer;                  /* 1 to 4 */
    int week;                    /* 1 to 6 */
    char explanation[TEXT_LEN];
} Question;

/* ---------- ui.c: screen and keyboard input ---------- */
void ui_init(void);
void clear_screen(void);
void wait_for_enter(void);
void show_title(const char *title);
void show_bar(int done, int total);
int read_line(char *buffer, size_t size);
int read_number(const char *prompt, int min, int max);
int ask_number(const char *prompt, int min, int max);

/* ---------- mascot.c: Nesty the bird ---------- */
void mascot_welcome(void);
void mascot_message(const char *message);
void mascot_success(const char *message);
void mascot_hint(const char *message);
void mascot_invalid_choice(void);

/* ---------- storage.c: students file and session log ---------- */
void storage_init(void);
int split_fields(char *line, char *fields[], int max);
int students_load(Student list[], int max);
int students_save(const Student list[], int count);
void session_start(const Student *s);
void session_log(const char *event, const char *detail);
void session_end(const char *event);
void session_print(int student_id, int max_lines);

/* ---------- questions.c: question bank ---------- */
void questions_init(void);
int questions_load(Question list[], int max);
int questions_add(const Question *q);
int answered_before(int student_id, int question_index);
void answered_add(int student_id, int question_index);

/* ---------- student.c: accounts and progress ---------- */
void student_register(void);
int student_login(Student *out);
void student_save(const Student *s);
void student_show_progress(const Student *s);
int count_bits(unsigned mask);

/* ---------- The learning features ---------- */
void lessons_menu(Student *s);      /* s may be NULL when not logged in */
int lessons_total(void);
void quiz_start(Student *s);
void assignments_menu(Student *s);
int assignments_total(void);
void admin_menu(void);

#endif
