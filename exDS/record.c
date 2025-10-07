#include <stdio.h>
#include <string.h>

// Define the struct (record)
struct Student {
    int id;
    char name[50];
    float gpa;
};

// Function to print a student record
void printStudent(struct Student s) {
    printf("ID: %d, Name: %s, GPA: %.2f\n", s.id, s.name, s.gpa);
}

int main() {
    // Create an instance of the struct
    struct Student student1;
    student1.id = 101;
    strcpy(student1.name, "Alice");
    student1.gpa = 3.8;

    // Use the function to display
    printStudent(student1);

    return 0;
}