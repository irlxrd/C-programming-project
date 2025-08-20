#include "project.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stddef.h>
#include <ctype.h>

// Merge sort for linked list for it to list database in descending order
StudentNode* merge_sorted_lists(StudentNode* a, StudentNode* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->data.total >= b->data.total) {
        a->next = merge_sorted_lists(a->next, b);
        return a;
    } else {
        b->next = merge_sorted_lists(a, b->next);
        return b;
    }
}

void split_list(StudentNode* source, StudentNode** front, StudentNode** back) {
    StudentNode* fast;
    StudentNode* slow;
    slow = source;
    fast = source->next;
    while (fast) {
        fast = fast->next;
        if (fast) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

void merge_sort_students(StudentNode** headRef) {
    StudentNode* head = *headRef;
    StudentNode* a;
    StudentNode* b;
    if (!head || !head->next) return;
    split_list(head, &a, &b);
    merge_sort_students(&a);
    merge_sort_students(&b);
    *headRef = merge_sorted_lists(a, b);
}


// Remove non-ASCII characters from a string in-place
void sanitize_ascii(char *str) {
    int i, j = 0;
    for (i = 0; str[i] != '\0'; ++i) {
        if ((unsigned char)str[i] < 128 && str[i] != '\n') {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}


void initialise_points(Student* student){
    /* Set all rounds and total points to 0 */
    student->round1 = 0;
    student->round2 = 0;
    student->round3 = 0;
    student->round4 = 0;
    student->round5 = 0;
    student->round6 = 0;
    student->total = 0;
}

int check_command(const char* command_str){
    /* Check if the command is valid */
    unsigned int i;
    int count = 0, str_len = 0;

    for (i = 0; i <strlen(command_str); i++){
        if (isspace(command_str[i]) && str_len > 0){
            count++;
            str_len = 0;
        }
        else
            str_len++;
    }
    return count;
}

int add_student(const char* user_cmd, StudentList *students){
        char number[7], surname[128], name[128];

        // Parse command using sscanf
        if (sscanf(user_cmd, "A %127s %127s %127s", number, surname, name) != 3) {
            printf("Invalid number of inputs\n");
            return 1;
        }

        // Check student number length
        if (strlen(number) < 1 || strlen(number) > 6) {
            printf("Student number must contain at most 6 characters\n");
            return 1;
        }

        // Check for duplicate student number
        StudentNode* current = students->head;
        while (current != NULL) {
            if (strcmp(current->data.number, number) == 0) {
                printf("Student %s is already in the database.\n", number);
                return 1;
            }
            current = current->next;
        }

        // Sanitize input strings
        sanitize_ascii(number);
        sanitize_ascii(surname);
        sanitize_ascii(name);

        // Allocate new node
        StudentNode* new_node = (StudentNode*)malloc(sizeof(StudentNode));
        if (!new_node) {
            printf("Memory allocation failed\n");
            return 1;
        }
        new_node->data.number = calloc(strlen(number)+1, sizeof(char));
        strcpy(new_node->data.number, number);
        new_node->data.surname = calloc(strlen(surname)+1, sizeof(char));
        strcpy(new_node->data.surname, surname);
        new_node->data.name = calloc(strlen(name)+1, sizeof(char));
        strcpy(new_node->data.name, name);
        initialise_points(&new_node->data);
        new_node->next = students->head;
        students->head = new_node;
        students->num++;
        return 0;
}

int update_points(const char* user_cmd, StudentList* students){
    char *number;
    int round;
    unsigned int points;
    int str_len = 0;
    int current_index = 0;
    int flag = 0;

    if (check_command(user_cmd) != 4){
        printf("Invalid number of inputs\n");
        return 1;
    }
    
    for (unsigned int i = 0; i < strlen(user_cmd); i++){
        if (isalpha(user_cmd[i]) || isdigit(user_cmd[i])){
            str_len++;
        }
        else if (isspace(user_cmd[i])){
            if (current_index == 1) {
                if (str_len > 6){
                    printf("Student number must contain at most 6 characters\n");
                    return 1;
                }
                else
                    number = calloc(str_len + 1, sizeof(char));
            }
            str_len = 0;
            current_index++;
        }
    }
    sscanf(user_cmd, "U %s %d %u", number, &round, &points);


    StudentNode* current = students->head;
    while (current != NULL) {
        if (strcmp(current->data.number, number) == 0) {
            switch (round) {
                case 1:
                    current->data.total -= current->data.round1;
                    current->data.round1 = points;
                    current->data.total += points;
                    break;
                case 2:
                    current->data.total -= current->data.round2;
                    current->data.round2 = points;
                    current->data.total += points;
                    break;
                case 3:
                    current->data.total -= current->data.round3;
                    current->data.round3 = points;
                    current->data.total += points;
                    break;
                case 4:
                    current->data.total -= current->data.round4;
                    current->data.round4 = points;
                    current->data.total += points;
                    break;
                case 5:
                    current->data.total -= current->data.round5;
                    current->data.round5 = points;
                    current->data.total += points;
                    break;
                case 6:
                    current->data.total -= current->data.round6;
                    current->data.round6 = points;
                    current->data.total += points;
                    break;
            }
            flag = 1;
            break;
        }
        current = current->next;
    }

    free(number);

    if (flag == 0){
        printf("Student is not registered\n");
        return 1;
    }  

    return 0;
}

void print_database(StudentList *students, FILE* out){
    merge_sort_students(&students->head);
    StudentNode* current = students->head;
    char buffer[1024];
    while (current != NULL) {
        int pos = 0;
        // Copy number
        for (char *p = current->data.number; *p; ++p) {
            if ((unsigned char)*p < 128 && *p != '\n') buffer[pos++] = *p;
        }
        buffer[pos++] = ' ';
        // Copy surname
        for (char *p = current->data.surname; *p; ++p) {
            if ((unsigned char)*p < 128 && *p != '\n') buffer[pos++] = *p;
        }
        buffer[pos++] = ' ';
        // Copy name
        for (char *p = current->data.name; *p; ++p) {
            if ((unsigned char)*p < 128 && *p != '\n') buffer[pos++] = *p;
        }
        // Add points
        pos += snprintf(buffer+pos, sizeof(buffer)-pos, " %d %d %d %d %d %d %d\n", current->data.round1, current->data.round2, current->data.round3, current->data.round4, current->data.round5, current->data.round6, current->data.total);
        buffer[pos] = '\0';
        fputs(buffer, out);
        current = current->next;
    }
}

int write_to_file (const char* user_cmd, StudentList *students) {
    char filename[256] = {0};
    if (sscanf(user_cmd, "W %255s", filename) != 1) {
        printf("Invalid filename\n");
        return 1;
    }
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Cannot write to file %s.\n", filename);
        return 1;
    }
    print_database(students, file);
    fclose(file);
    return 0;
}

int read_file (const char *user_cmd, StudentList *students){
    char filename[256] = {0};
    char line[MAXLENGTH];
    if (sscanf(user_cmd, "O %255s", filename) != 1) {
        printf("Invalid filename\n");
        return 1;
    }
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Cannot read file %s.\n", filename);
        return 1;
    }
    // Free current database
    StudentNode *current = students->head;
    while (current != NULL) {
        StudentNode *next = current->next;
        free(current->data.number);
        free(current->data.surname);
        free(current->data.name);
        free(current);
        current = next;
    }
    students->head = NULL;
    students->num = 0;

    // Read new students
    while (fgets(line, MAXLENGTH-1, file)) {
        char number[20], surname[128], name[128];
        int r1, r2, r3, r4, r5, r6, total;
        if (sscanf(line, "%19s %127s %127s %d %d %d %d %d %d %d", number, surname, name, &r1, &r2, &r3, &r4, &r5, &r6, &total) != 10) {
            printf("Error loading file\n");
            fclose(file);
            return 1;
        }
        sanitize_ascii(number);
        printf("Student %s is not in the database.\n", number);
        sanitize_ascii(name);
        StudentNode* new_node = (StudentNode*)malloc(sizeof(StudentNode));
        if (!new_node) {
            printf("Memory allocation failed\n");
            fclose(file);
            return 1;
        }
        new_node->data.number = calloc(strlen(number)+1, sizeof(char));
        strcpy(new_node->data.number, number);
        new_node->data.surname = calloc(strlen(surname)+1, sizeof(char));
        strcpy(new_node->data.surname, surname);
        new_node->data.name = calloc(strlen(name)+1, sizeof(char));
        strcpy(new_node->data.name, name);
        new_node->data.round1 = r1;
        new_node->data.round2 = r2;
        new_node->data.round3 = r3;
        new_node->data.round4 = r4;
        new_node->data.round5 = r5;
        new_node->data.round6 = r6;
        new_node->data.total = total;
        new_node->next = students->head;
        students->head = new_node;
        students->num++;
    }
    fclose(file);
    return 0;
}

int main(void){
    // command;
    char command_str[MAXLENGTH];

    StudentList students;
    students.num = 0;
    students.head = NULL;

    // printing intro and command instructions
    printf("Exercise Points Tracker\n");
    printf("Commands:\n");
    printf("A <student number> <surname> <name> - add a new student\n");
    printf("U <student number> <exercise number> <points> - update points for a student\n");
    printf("L - list all students and their points in descending order\n");
    printf("W <filename> - write the database to a file\n");
    printf("O <filename> - read the database from a file\n");
    printf("Q - quit the program\n");


    while (1){
        fgets(command_str, MAXLENGTH-1, stdin);
        if (command_str[0] == 'A'){
            if (!add_student(command_str, &students))
                printf("SUCCESS\n");
            else
                printf("error\n");
        }
        else if (command_str[0] == 'U'){
            if (!update_points(command_str, &students))
                printf("SUCCESS\n");
            else
                printf("error\n");
        }
        else if (command_str[0] == 'L'){
            print_database(&students, stdout);
            printf("SUCCESS\n");
        }
        else if (command_str[0] == 'W'){
            if (!write_to_file(command_str, &students))
                printf("SUCCESS\n");
            else
                printf("error\n");
        }
        else if (command_str[0] == 'O'){
            if (!read_file(command_str, &students))
                printf("SUCCESS\n");
            else 
                printf("error\n");
        
        }
        else if (command_str[0] == 'Q') {
                StudentNode *current = students.head;
                while (current != NULL) {
                    StudentNode *next = current->next;
                    free(current->data.number);
                    free(current->data.surname);
                    free(current->data.name);
                    free(current);
                    current = next;
                }
                printf("SUCCESS\n");
                return 0;
        }
        else{
            printf("Invalid command %c", command_str[0]);
        }
        command_str[0] = '\0';
    }
    return 0;
}
