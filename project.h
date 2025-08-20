#ifndef _PROJECT__H_
#define _PROJECT__H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* declaring struct to store data of one student*/
typedef struct {
    char* number;
    char* surname;
    char* name;
    int round1;
    int round2;
    int round3;
    int round4;
    int round5;
    int round6;  
    int total;
} Student;


/* Node for linked list of students */
typedef struct StudentNode {
    Student data;
    struct StudentNode* next;
} StudentNode;

/* StudentList now points to the head of the linked list */
typedef struct {
    StudentNode* head;
    int num;
} StudentList;

#define MAXLENGTH 1000

/* function definitions*/
void initialise_points(Student* student);
int check_command(const char* command_str);
int add_student(const char* user_cmd, StudentList *students);
int update_points(const char* user_cmd, StudentList* students);
void print_database(StudentList *students, FILE* out);
int write_to_file (const char* user_cmd, StudentList *students);
void free_student_list(StudentList* students);
StudentNode* find_student(StudentList* students, const char* number);


#endif //! _PROJECT__H_
