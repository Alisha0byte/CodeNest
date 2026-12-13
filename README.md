# Code Nest — C Edition

A terminal-based C learning platform written entirely in C.

## What it does
- Student registration (each student gets an ID) and login
- Six-week C course (13 lessons); lessons you open are remembered per student
- Practice quiz: 5 random questions from a question bank, with explanations
- Coding assignments with hints and a link to an online C compiler
- Progress screen with points, progress bars and recent sessions
- Admin panel: add questions, view the question bank, see how many students are
  registered (with IDs), view every student's progress, and view session history

## Build and run
From inside the project folder (GCC):

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c ui.c mascot.c storage.c questions.c student.c lessons.c quiz.c assignments.c admin.c -o codenest
```

Linux / macOS: `./codenest`   Windows: `codenest.exe`

Always run it from the project folder, because the data is stored in the
relative folder `data/` (it is created automatically if missing).

## Files
| File | Job |
| --- | --- |
| `codenest.h` | The one shared header: types, constants, function list |
| `main.c` | Main menu |
| `ui.c` | Clearing the screen, titles, safe keyboard input |
| `mascot.c` | Nesty the bird's messages |
| `storage.c` | Students file and session log |
| `questions.c` | Question bank (with starter questions) |
| `student.c` | Register, login, progress screen |
| `lessons.c` | The course text and lesson menus |
| `quiz.c` | The practice quiz |
| `assignments.c` | Assignments and the online compiler link |
| `admin.c` | Admin panel |

## Data files (plain text, in `data/`)
- `students.txt` — one student per line: `id username password points quizzes assignments_mask lessons_mask`
- `questions.txt` — `question|option1|option2|option3|option4|answer|week|explanation`
- `answered.txt` — which questions each student already got points for
- `sessions.txt` — `session|student id|date time|event|detail` (LOGIN, LESSON, QUIZ, ASSIGNMENT, LOGOUT, EXIT)

## Admin password
`nest-admin` — change `ADMIN_PASSWORD` at the top of `admin.c` before sharing.

## Changing the online compiler link
Edit `COMPILER_URL` at the top of `assignments.c`.

## Notes
- Passwords are stored as plain text. This is a local learning project, not a secure system.
- Assignment completion is self-reported; the program does not compile or grade code.
- Points: 10 per quiz question (first correct answer only), 20 per assignment (once).
