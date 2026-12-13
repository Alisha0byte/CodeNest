/*
 * lessons.c - the six-week course and the lessons menus.
 */

#include <stdio.h>
#include "codenest.h"

#define WEEK_COUNT        6
#define LESSONS_PER_WEEK  3

typedef struct {
    const char *title;
    const char *body;
    const char *example;
    const char *key_idea;
} Lesson;

/* Number of lessons in each week */
static const int lesson_count[WEEK_COUNT] = {3, 2, 2, 2, 2, 2};

static const char *week_titles[WEEK_COUNT] = {
    "Week 1: Basics",
    "Week 2: Decisions and Loops",
    "Week 3: Patterns and Functions",
    "Week 4: Arrays and Strings",
    "Week 5: Pointers, Structs and Memory",
    "Week 6: Files and Final Project"
};

/* All 13 lessons from the Code Nest course */
static const Lesson lessons[WEEK_COUNT][LESSONS_PER_WEEK] = {

    /* WEEK 1 */
    {
        {
            "Lesson 1: What is C and how does a program run?",
            "C is a programming language. A programming language is a way "
            "of writing instructions that a computer can follow.\n\n"
            "C is fast and small, and it has been used for more than "
            "50 years. Learning C helps you understand how computers work.\n\n"
            "You write instructions in a text file called source code. "
            "A C source file ends in .c.\n\n"
            "The computer cannot directly run your source code. A compiler "
            "translates it into a program. One common C compiler is gcc.\n\n"
            "A C program goes through three steps:\n"
            "1. Write the code.\n"
            "2. Compile the code.\n"
            "3. Run the program.\n\n"
            "You can practise using an online C compiler without installing "
            "anything.",
            "gcc hello.c -o hello\n"
            "./hello",
            "Write the code, compile it, and run it. The compiler "
            "translates your C source code into a program."
        },

        {
            "Lesson 2: Your first program",
            "Let's look at a simple C program that prints a message.\n\n"
            "#include <stdio.h> loads the standard input and output "
            "library. It allows us to use printf().\n\n"
            "int main() is where the program starts running.\n\n"
            "The curly braces { } contain the instructions that belong "
            "to main().\n\n"
            "printf() displays text on the screen.\n\n"
            "The symbol \\n moves the output to a new line.\n\n"
            "Every instruction in this example ends with a semicolon.\n\n"
            "return 0 tells the computer that the program finished "
            "successfully.",
            "#include <stdio.h>\n\n"
            "int main() {\n"
            "    printf(\"Hello, Code Nest!\\n\");\n"
            "    return 0;\n"
            "}",
            "Every C program starts at main(). Remember to use semicolons "
            "at the end of instructions."
        },

        {
            "Lesson 3: Variables, types and scanf",
            "A variable is a named place where a program stores a value.\n\n"
            "Before using a variable, you must declare its data type.\n\n"
            "Common C data types include:\n"
            "- int: stores whole numbers, such as 7.\n"
            "- float: stores decimal numbers, such as 3.5.\n"
            "- char: stores a single character, such as 'A'.\n\n"
            "printf() displays values. scanf() reads values entered "
            "by the user.\n\n"
            "Format codes tell C what type of value is being used:\n"
            "- %d for int\n"
            "- %f for float\n"
            "- %c for char\n\n"
            "When using scanf(), put & before the variable name. "
            "It tells scanf where to store the input.\n\n"
            "C also has arithmetic operators:\n"
            "+ addition, - subtraction, * multiplication, "
            "/ division and % remainder.\n\n"
            "Remember: dividing two integers can remove the decimal "
            "part. For example, 7 / 2 gives 3.",
            "#include <stdio.h>\n\n"
            "int main() {\n"
            "    int a, b;\n\n"
            "    printf(\"Enter two numbers: \");\n"
            "    scanf(\"%d %d\", &a, &b);\n\n"
            "    printf(\"Sum = %d\\n\", a + b);\n"
            "    return 0;\n"
            "}",
            "Choose the correct data type, use the matching format code, "
            "and remember & when reading a variable with scanf()."
        }
    },

    /* WEEK 2 */
    {
        {
            "Lesson 4: Making decisions with if and switch",
            "Programs often need to make decisions.\n\n"
            "The if statement runs a block of code when a condition "
            "is true.\n\n"
            "else runs when the if condition is false. else if lets "
            "you check additional conditions.\n\n"
            "Comparison operators include:\n"
            "== equal to\n"
            "!= not equal to\n"
            "< less than\n"
            "> greater than\n"
            "<= less than or equal to\n"
            ">= greater than or equal to\n\n"
            "You can combine conditions using && (AND), || (OR) "
            "and ! (NOT).\n\n"
            "Use switch when you need to choose between several fixed "
            "values. Each case usually ends with break.",
            "int marks;\n"
            "scanf(\"%d\", &marks);\n\n"
            "if (marks >= 90) {\n"
            "    printf(\"Grade A\\n\");\n"
            "} else if (marks >= 50) {\n"
            "    printf(\"Grade B\\n\");\n"
            "} else {\n"
            "    printf(\"Try again\\n\");\n"
            "}",
            "Use == to compare two values and = to assign a value. "
            "Conditions are checked from top to bottom."
        },

        {
            "Lesson 5: Repeating with loops",
            "A loop repeats instructions so that you do not have to "
            "write the same code many times.\n\n"
            "C has three main types of loops:\n\n"
            "1. for loop: useful when you know how many times to repeat.\n\n"
            "2. while loop: repeats while its condition remains true.\n\n"
            "3. do-while loop: runs its instructions at least once "
            "before checking the condition.\n\n"
            "The break statement exits a loop early.\n\n"
            "The continue statement skips the current round and moves "
            "to the next iteration.\n\n"
            "Be careful with infinite loops. Make sure something changes "
            "so that the loop can eventually stop.",
            "for (int i = 1; i <= 5; i++) {\n"
            "    printf(\"%d \", i);\n"
            "}\n\n"
            "Output:\n"
            "1 2 3 4 5",
            "A loop needs a starting point, a condition and a change. "
            "Without the change, a loop may never stop."
        }
    },

    /* WEEK 3 */
    {
        {
            "Lesson 6: Nested loops and patterns",
            "A nested loop is a loop placed inside another loop.\n\n"
            "The outer loop usually controls the rows. The inner loop "
            "runs completely for each row and controls the columns.\n\n"
            "Nested loops are useful for printing patterns, working "
            "with tables and processing rows and columns.\n\n"
            "For example, a triangle pattern can be printed by making "
            "the number of stars depend on the current row number.",
            "int n = 4;\n\n"
            "for (int row = 1; row <= n; row++) {\n"
            "    for (int col = 1; col <= row; col++) {\n"
            "        printf(\"*\");\n"
            "    }\n"
            "    printf(\"\\n\");\n"
            "}\n\n"
            "Output:\n"
            "*\n"
            "**\n"
            "***\n"
            "****",
            "The inner loop finishes all its iterations each time "
            "the outer loop moves to the next row."
        },

        {
            "Lesson 7: Functions and recursion",
            "A function is a named block of code that performs a task. "
            "Functions help divide large programs into smaller, reusable "
            "parts.\n\n"
            "A function can accept inputs called parameters and return "
            "a result using return.\n\n"
            "Use void when a function does not return a value.\n\n"
            "C passes function parameters by value. This means the "
            "function receives a copy of the value.\n\n"
            "Recursion happens when a function calls itself.\n\n"
            "A recursive function must have a base case. The base case "
            "stops the function from calling itself forever.",
            "int square(int n) {\n"
            "    return n * n;\n"
            "}\n\n"
            "int factorial(int n) {\n"
            "    if (n <= 1) {\n"
            "        return 1;\n"
            "    }\n"
            "    return n * factorial(n - 1);\n"
            "}",
            "Functions make code reusable. Recursive functions need "
            "a base case so they can stop."
        }
    },

    /* WEEK 4 */
    {
        {
            "Lesson 8: Arrays",
            "An array stores multiple values of the same data type "
            "under one name.\n\n"
            "For example, int marks[5] creates an array that can store "
            "five integers.\n\n"
            "Every array item has an index. In C, indexes start at 0.\n\n"
            "For an array of five elements, the valid indexes are "
            "0, 1, 2, 3 and 4.\n\n"
            "You can use a for loop to visit every element in an array.\n\n"
            "Be careful not to access an index outside the array.",
            "int a[5] = {4, 9, 1, 7, 3};\n"
            "int max = a[0];\n\n"
            "for (int i = 1; i < 5; i++) {\n"
            "    if (a[i] > max) {\n"
            "        max = a[i];\n"
            "    }\n"
            "}\n\n"
            "printf(\"Largest = %d\\n\", max);",
            "Array indexes start at zero. The last valid index is "
            "the array size minus one."
        },

        {
            "Lesson 9: Strings",
            "C does not have a separate string data type.\n\n"
            "A string is an array of characters that ends with a "
            "special character called the null character, written "
            "as \\0.\n\n"
            "A word with five letters needs six character positions "
            "because the final position stores the null character.\n\n"
            "The string.h library provides useful functions:\n"
            "- strlen() finds the length of a string.\n"
            "- strcpy() copies a string.\n"
            "- strcat() joins strings.\n"
            "- strcmp() compares strings.\n\n"
            "Do not compare strings using ==. Use strcmp(), which "
            "returns 0 when two strings are equal.\n\n"
            "Use fgets() when you want to read a line that may contain "
            "spaces. scanf() with %s stops at the first space.",
            "#include <stdio.h>\n"
            "int main() {\n"
            "    char name[20] = \"Nest\";\n\n"
            "    printf(\"%s has %d letters\\n\",\n"
            "           name, (int)strlen(name));\n\n"
            "    if (strcmp(name, \"Nest\") == 0) {\n"
            "        printf(\"Same\\n\");\n"
            "    }\n\n"
            "    return 0;\n"
            "}",
            "A C string ends with \\0. Use strcmp() to compare strings, "
            "not ==."
        }
    },

    /* WEEK 5 */
    {
        {
            "Lesson 10: Pointers",
            "Every variable is stored somewhere in computer memory. "
            "That storage location has an address.\n\n"
            "A pointer is a variable that stores a memory address.\n\n"
            "The & operator gives the address of a variable.\n\n"
            "The * operator is used to access the value stored at "
            "the address held by a pointer.\n\n"
            "For example, if p = &x, then *p refers to the value "
            "of x.\n\n"
            "Pointers allow functions to work with the original "
            "variables by receiving their addresses.\n\n"
            "Array names can also be used as addresses.",
            "int x = 5;\n"
            "int *p = &x;\n\n"
            "*p = 9;\n\n"
            "printf(\"%d\\n\", x);\n\n"
            "Output:\n"
            "9",
            "& gives an address. * accesses the value stored at "
            "that address."
        },

        {
            "Lesson 11: Structs and dynamic memory",
            "A structure, or struct, groups related values of different "
            "data types into one type.\n\n"
            "For example, a student record might contain a name, "
            "roll number and marks.\n\n"
            "Use the dot operator (.) to access a structure field.\n\n"
            "Dynamic memory allows a program to request memory while "
            "it is running.\n\n"
            "malloc() requests memory and returns a pointer to it. "
            "Always check whether malloc() returned NULL.\n\n"
            "When you no longer need dynamically allocated memory, "
            "release it using free().\n\n"
            "Forgetting to release allocated memory can cause a "
            "memory leak.",
            "struct Student {\n"
            "    char name[30];\n"
            "    int roll;\n"
            "    float marks;\n"
            "};\n\n"
            "int n = 3;\n"
            "int *a = malloc(n * sizeof(int));\n\n"
            "if (a == NULL) {\n"
            "    return 1;\n"
            "}\n\n"
            "/* Use a[0] to a[2] here */\n"
            "free(a);",
            "A struct groups related fields. Every successful malloc() "
            "allocation should eventually be released with free()."
        }
    },

    /* WEEK 6 */
    {
        {
            "Lesson 12: Reading and writing files",
            "Files allow a program to save information even after "
            "the program stops running.\n\n"
            "Use fopen() to open a file. It takes a filename and "
            "a mode.\n\n"
            "Common file modes include:\n"
            "- r: open a file for reading.\n"
            "- w: open a file for writing. Old contents are erased.\n"
            "- a: add new content at the end of a file.\n\n"
            "fopen() returns NULL if the file cannot be opened. "
            "Always check the result.\n\n"
            "Use fprintf() to write formatted information to a file "
            "and fscanf() to read formatted information.\n\n"
            "When finished, close the file using fclose().",
            "FILE *f = fopen(\"score.txt\", \"w\");\n\n"
            "if (f == NULL) {\n"
            "    return 1;\n"
            "}\n\n"
            "fprintf(f, \"%d\\n\", 10);\n\n"
            "fclose(f);",
            "Open the file, check for NULL, read or write the data, "
            "and close the file."
        },

        {
            "Lesson 13: Finding and fixing mistakes",
            "Every programmer makes mistakes. These mistakes are "
            "called bugs.\n\n"
            "A compile error happens when the compiler cannot "
            "translate your code. A missing semicolon or bracket "
            "is a common example.\n\n"
            "A runtime bug happens while the program is running.\n\n"
            "Common problems include:\n"
            "- Using a variable before giving it a value.\n"
            "- Accessing an array outside its valid indexes.\n"
            "- Forgetting & in scanf().\n"
            "- Using a pointer that was never initialized.\n\n"
            "A segmentation fault means the program tried to access "
            "memory it was not allowed to use.\n\n"
            "A useful debugging habit is to print variable values "
            "with printf() to understand what your program is doing.\n\n"
            "Fix the first compiler error before moving to later errors. "
            "Some later errors may be caused by the first one.",
            "int total;\n\n"
            "for (int i = 1; i <= 3; i++) {\n"
            "    total = total + i;\n"
            "}\n\n"
            "printf(\"%d\\n\", total);\n\n"
            "Problem: total was not given a starting value.\n\n"
            "Correction:\n"
            "int total = 0;",
            "Read the first error, test small parts of your program, "
            "and print variable values to find problems."
        }
    }
};

/* ---------- Code below shows the lessons ---------- */

/* What the student chose to do after reading a lesson */
enum { GO_LIST, GO_WEEKS };

/* How many lessons there are in the whole course. */
int lessons_total(void) {
    int week;
    int total = 0;

    for (week = 0; week < WEEK_COUNT; week++) {
        total += lesson_count[week];
    }

    return total;
}

/* Remember that a logged-in student has opened this lesson. */
static void mark_viewed(Student *s, int week, int number) {
    unsigned bit = 1u << (week * LESSONS_PER_WEEK + number);

    if (s == NULL) {
        return;
    }

    session_log("LESSON", lessons[week][number].title);

    if ((s->lessons_mask & bit) == 0) {
        s->lessons_mask |= bit;
        student_save(s);
    }
}

/* Print a heading, a line, and the text under it. */
static void print_section(const char *heading, const char *text) {
    printf("\n" COLOR_YELLOW "%s" COLOR_RESET "\n", heading);
    printf("----------------------------------------\n");
    printf("%s\n", text);
}

/* Display one lesson. */
static void show_lesson(int week, int number) {
    const Lesson *lesson = &lessons[week][number];

    show_title(week_titles[week]);

    printf(COLOR_GREEN "%s" COLOR_RESET "\n", lesson->title);
    printf("----------------------------------------\n\n");
    printf("%s\n", lesson->body);

    print_section("CODE EXAMPLE", lesson->example);
    print_section("KEY IDEA TO REMEMBER", lesson->key_idea);
    printf("\n----------------------------------------\n");
}

/*
 * Show a lesson and let the student move around.
 * Returns GO_LIST (choose another lesson) or GO_WEEKS (back to the weeks).
 */
static int study_lessons(Student *s, int week, int number) {
    int choice;

    for (;;) {
        show_lesson(week, number);
        mark_viewed(s, week, number);

        puts("\nWhat would you like to do?");
        puts("1. Move to the next lesson");
        puts("2. Choose another lesson");
        puts("3. Return to week selection");

        choice = ask_number("\nEnter your choice: ", 1, 3);

        if (choice == 2) {
            return GO_LIST;
        }

        if (choice == 3 || choice == INPUT_EOF) {
            return GO_WEEKS;
        }

        if (number + 1 >= lesson_count[week]) {
            puts("\nYou have completed all lessons in this week!");
            puts("Great work! Keep learning with Nesty!");
            wait_for_enter();
            return GO_WEEKS;
        }

        number++;
    }
}

/* The list of lessons for one week. */
static void week_menu(Student *s, int week) {
    int choice;
    int i;

    for (;;) {
        show_title(week_titles[week]);

        for (i = 0; i < lesson_count[week]; i++) {
            printf("%d. %s\n", i + 1, lessons[week][i].title);
        }

        puts("\n0. Back to week selection");

        choice = ask_number("\nChoose a lesson: ", 0, lesson_count[week]);

        if (choice <= 0) {
            return;
        }

        if (study_lessons(s, week, choice - 1) == GO_WEEKS) {
            return;
        }
    }
}

/* The main lessons menu. s is NULL when nobody is logged in. */
void lessons_menu(Student *s) {
    int choice;
    int i;

    for (;;) {
        show_title("LESSONS");

        for (i = 0; i < WEEK_COUNT; i++) {
            printf("%d. %s\n", i + 1, week_titles[i]);
        }

        puts("\n0. Return to main menu");

        if (s == NULL) {
            mascot_hint("Log in first and Nesty will remember the lessons you read!");
        }

        choice = ask_number("\nChoose a week: ", 0, WEEK_COUNT);

        if (choice <= 0) {
            return;
        }

        week_menu(s, choice - 1);
    }
}
