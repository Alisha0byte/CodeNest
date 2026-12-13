/*
 * questions.c - the question bank.
 *
 * Questions live in data/questions.txt, one per line:
 *   question|option1|option2|option3|option4|answer|week|explanation
 * The first run creates the file from the starter questions below.
 *
 * answered.txt remembers "student_id question_number" pairs so that a
 * question only gives points the first time it is answered correctly.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codenest.h"

#define FIELDS_PER_QUESTION 8

static const char *starter_questions[] = {
    /* Week 1: Basics */
    "Which step turns C source code into a program?|Writing|Compiling|Printing|Saving|2|1|A compiler translates your .c source file into a program the computer can run.",
    "Which function is the usual entry point of a C program?|start()|main()|run()|begin()|2|1|Every C program starts running at main().",
    "Which header declares printf?|stdlib.h|string.h|stdio.h|math.h|3|1|#include <stdio.h> gives you printf and scanf.",
    "Which symbol ends most C statements?|:|,|.|;|4|1|Most statements end with a semicolon.",
    "Which line correctly reads an int called age?|scanf(\"%d\", age);|scanf(\"%d\", &age);|scanf(\"%s\", &age);|scanf(age);|2|1|scanf needs the address of the variable, so put & before the name.",

    /* Week 2: Decisions and Loops */
    "Which loop always runs its body at least once?|for|while|do-while|None of them|3|2|A do-while loop checks its condition after the body, so the body runs at least once.",
    "What does the == operator do?|Assigns a value|Compares two values|Adds two values|Ends a statement|2|2|== checks if two values are equal. A single = assigns a value.",
    "Which keyword leaves a loop immediately?|stop|exit|break|end|3|2|break jumps out of the nearest loop (or switch).",
    "How many times does for (int i = 0; i < 3; i++) run its body?|2|3|4|Forever|2|2|i takes the values 0, 1 and 2, so the body runs 3 times.",
    "In a switch statement, what does default handle?|The first case|Values that no case matches|Only the last value|Compiler errors|2|2|default runs when none of the case labels match.",

    /* Week 3: Patterns and Functions */
    "In a pattern made with nested loops, what does the outer loop usually control?|The rows|The columns|The comments|The header files|1|3|The outer loop counts the rows, and the inner loop prints the columns in each row.",
    "What is a function?|A named block of code you can call|A kind of variable|A comment|A header file|1|3|Functions let you reuse code by calling it by name.",
    "What does a function with return type void give back?|An int|A char|Nothing|A string|3|3|void means the function does not return a value.",
    "What does a recursive function need so that it can stop?|A base case|A global variable|A pointer|A header file|1|3|The base case ends the recursion. Without it the function calls itself forever.",

    /* Week 4: Arrays and Strings */
    "What is the first valid index of an array?|0|1|-1|It depends|1|4|Arrays in C start counting at index 0.",
    "Which indexes are valid for int a[5]?|1 to 5|0 to 4|0 to 5|1 to 4|2|4|Five elements means indexes 0, 1, 2, 3 and 4.",
    "Which character ends every C string?|'\\n'|' '|'\\0'|'.'|3|4|A C string always ends with the null character '\\0'.",
    "Which function reads a whole line, including spaces?|scanf with %s|fgets|printf|strlen|2|4|fgets reads a full line and lets you set the buffer size.",

    /* Week 5: Pointers, Structs and Memory */
    "What does a pointer store?|A memory address|A string only|A loop count|A file name|1|5|A pointer holds the address of another variable.",
    "Which operator gives the address of a variable?|*|&|#|@|2|5|&x is the address of x.",
    "Which keyword groups related variables under one name?|group|struct|loop|union only|2|5|A struct lets you keep related values, such as a name and a mark, together.",
    "Which function reserves memory while the program is running?|malloc|printf|scanf|strlen|1|5|malloc reserves memory while the program runs.",
    "What should you call when you have finished using memory from malloc?|delete|free|close|release|2|5|free gives the memory back so it is not wasted.",

    /* Week 6: Files and Final Project */
    "Which function opens a file?|fopen|fprint|openfile|fload|1|6|fopen opens a file and gives you a FILE pointer.",
    "What does fopen return if the file cannot be opened?|0 as an int|NULL|An empty string|A new file|2|6|Always check for NULL before using the file.",
    "Which mode adds new text to the end of a file?|\"r\"|\"w\"|\"a\"|\"x\"|3|6|\"a\" appends to the file. \"w\" would erase what was already there.",
    "What should you do when you have finished using a file?|Nothing|Call fclose|Call free|Call main|2|6|fclose releases the file and makes sure your data is saved.",
    "When a program gives a wrong answer, what is a good first step?|Print the variable values|Delete the program|Ignore it|Add more loops|1|6|Printing values shows you where the program stops doing what you expect."
};

/* Create the question file from the starter set if it is missing. */
void questions_init(void) {
    FILE *f = fopen(QUESTIONS_FILE, "r");
    size_t i;

    if (f != NULL) {
        fclose(f);
        return;
    }

    f = fopen(QUESTIONS_FILE, "w");
    if (f == NULL) {
        return;
    }

    for (i = 0; i < sizeof starter_questions / sizeof starter_questions[0]; i++) {
        fprintf(f, "%s\n", starter_questions[i]);
    }

    fclose(f);
}

/* Turn one line of text into a Question. Returns 1 if the line is valid. */
static int parse_question(char *line, Question *q) {
    char *fields[FIELDS_PER_QUESTION];
    int answer;
    int i;

    if (split_fields(line, fields, FIELDS_PER_QUESTION) < FIELDS_PER_QUESTION) {
        return 0;
    }

    answer = atoi(fields[5]);
    if (answer < 1 || answer > 4) {
        return 0;
    }

    snprintf(q->text, sizeof q->text, "%s", fields[0]);
    for (i = 0; i < 4; i++) {
        snprintf(q->options[i], sizeof q->options[i], "%s", fields[1 + i]);
    }
    q->answer = answer;
    q->week = atoi(fields[6]);
    snprintf(q->explanation, sizeof q->explanation, "%s", fields[7]);
    return 1;
}

/* Read all questions. Returns how many were read. */
int questions_load(Question list[], int max) {
    FILE *f = fopen(QUESTIONS_FILE, "r");
    char line[1024];
    int count = 0;

    if (f == NULL) {
        return 0;
    }

    while (count < max && fgets(line, sizeof line, f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';

        if (parse_question(line, &list[count])) {
            count++;
        }
    }

    fclose(f);
    return count;
}

/* Add one question to the end of the file. Returns 1 on success. */
int questions_add(const Question *q) {
    FILE *f = fopen(QUESTIONS_FILE, "a");

    if (f == NULL) {
        perror("Could not open the question bank");
        return 0;
    }

    fprintf(f, "%s|%s|%s|%s|%s|%d|%d|%s\n", q->text, q->options[0],
            q->options[1], q->options[2], q->options[3], q->answer,
            q->week, q->explanation);
    fclose(f);
    return 1;
}

/* Did this student already answer this question correctly before? */
int answered_before(int student_id, int question_index) {
    FILE *f = fopen(ANSWERED_FILE, "r");
    int id;
    int index;

    if (f == NULL) {
        return 0;
    }

    while (fscanf(f, "%d %d", &id, &index) == 2) {
        if (id == student_id && index == question_index) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

/* Remember that this student answered this question correctly. */
void answered_add(int student_id, int question_index) {
    FILE *f = fopen(ANSWERED_FILE, "a");

    if (f == NULL) {
        return;
    }

    fprintf(f, "%d %d\n", student_id, question_index);
    fclose(f);
}
