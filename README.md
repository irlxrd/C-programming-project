# Student Exercise Points Tracker

A C program for managing student exercise points using a linked list and dynamic memory. Data can be saved and loaded from a text file, and students are listed in descending order by total points using merge sort.

## Features

- Add students to the database
- Update exercise round points per student
- List all students sorted by total points (descending)
- Save and load the database to/from a text file

## Usage

Compile and run:

```bash
gcc -o tracker project.c
./tracker
```

### Commands

| Command | Description |
|---|---|
| `A <number> <surname> <name>` | Add a new student |
| `U <number> <round> <points>` | Update points for a student |
| `L` | List all students by total points |
| `W <filename>` | Save database to a file |
| `O <filename>` | Load database from a file |
| `Q` | Quit the program |

## Notes

- Student number must be at most 6 characters
- Points support 6 exercise rounds per student
- Loading a file replaces the current database
