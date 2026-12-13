/*
 * quiz.c - the practice quiz.
 * Each quiz asks 5 random questions from the question bank.
 * A question gives points only the first time it is answered correctly.
 */

#include <stdio.h>
#include <stdlib.h>
#include "codenest.h"

#define QUIZ_LENGTH          5
#define POINTS_PER_QUESTION  10

static Question pool[MAX_QUESTIONS];

/* Put the numbers in order[] into a random order. */
static void shuffle(int order[], int count) {
    int i;
    int j;
    int temp;

    for (i = count - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
}

/* Print a question and its four options. */
static void show_question(const Question *q, int number, int total) {
    int i;

    printf("\n" COLOR_CYAN "Question %d of %d" COLOR_RESET "  (Week %d)\n",
           number, total, q->week);
    printf("%s\n\n", q->text);

    for (i = 0; i < 4; i++) {
        printf("  %d) %s\n", i + 1, q->options[i]);
    }
}

/*
 * Ask one question and tell the student if they were right.
 * Returns 1 for a correct answer, 0 for a wrong one,
 * or INPUT_EOF if the input ended.
 */
static int ask_question(const Question *q, int number, int total) {
    int answer;

    show_question(q, number, total);
    answer = ask_number("\nYour answer (1-4): ", 1, 4);

    if (answer == INPUT_EOF) {
        return INPUT_EOF;
    }

    if (answer == q->answer) {
        printf(COLOR_GREEN "✅ Correct!" COLOR_RESET "\n");
    } else {
        printf(COLOR_RED "❌ Not quite." COLOR_RESET
               " The answer is %d) %s\n", q->answer, q->options[q->answer - 1]);
    }

    printf("   %s\n", q->explanation);
    return answer == q->answer;
}

/* Give points for a correct answer, but only the first time. */
static int award_points(Student *s, int question_index) {
    if (answered_before(s->id, question_index)) {
        puts("   (No new points: you already answered this one correctly.)");
        return 0;
    }

    answered_add(s->id, question_index);
    s->points += POINTS_PER_QUESTION;
    printf("   +%d points!\n", POINTS_PER_QUESTION);
    return POINTS_PER_QUESTION;
}

/* Save the result and show the final score. */
static void finish_quiz(Student *s, int score, int asked, int earned) {
    char detail[64];

    s->quizzes++;
    student_save(s);

    snprintf(detail, sizeof detail, "Score %d/%d, +%d points", score, asked, earned);
    session_log("QUIZ", detail);

    printf("\n" COLOR_YELLOW "Quiz complete! Score: %d/%d" COLOR_RESET
           " | Points earned: %d | Total points: %d\n",
           score, asked, earned, s->points);

    if (score == asked) {
        mascot_success("Perfect score! You are a C star!");
    } else {
        mascot_message("Good try! Read the lessons again and retake the quiz.");
    }
}

/*
 * Load the questions and choose which ones to ask, in random order.
 * Fills order[] and returns how many questions the quiz will have.
 */
static int pick_questions(int order[]) {
    int count = questions_load(pool, MAX_QUESTIONS);
    int i;

    for (i = 0; i < count; i++) {
        order[i] = i;
    }

    shuffle(order, count);
    return count < QUIZ_LENGTH ? count : QUIZ_LENGTH;
}

/* Run one quiz for a logged-in student. */
void quiz_start(Student *s) {
    int order[MAX_QUESTIONS];
    int total;
    int i;
    int result;
    int score = 0;
    int asked = 0;
    int earned = 0;

    show_title("PRACTICE QUIZ");
    total = pick_questions(order);

    if (total == 0) {
        mascot_message("The question bank is empty. Ask an admin to add questions!");
        return;
    }

    for (i = 0; i < total; i++) {
        result = ask_question(&pool[order[i]], i + 1, total);

        if (result == INPUT_EOF) {
            break;
        }

        asked++;

        if (result == 1) {
            score++;
            earned += award_points(s, order[i]);
        }
    }

    if (asked > 0) {
        finish_quiz(s, score, asked, earned);
    }
}
