#include <stdlib.h>
#include <stdio.h>

#define STUDENT_COUNT 50

typedef struct Student {
    double gpa;
    int id;
    short age;
} Student;

enum Type {
    BSc, MSc, PhD
};

typedef struct {
    union {
        int completed;
        double credit;
        struct {
            double ifact;
            int erdos; 
        };
    } data;
    enum Type type;
} AdvStudent;

Student * student_new() {
    Student *student = (Student*)malloc(sizeof(Student));
    if (!student) {
        fprintf(stderr, "Failed to allocate memory to student in student_new!");
        return NULL;
    }
    student->id = rand();
    student->gpa = rand() / (double) RAND_MAX * 4 + 1;
    student->age = rand() % 100;
    return student;
}

void student_init(int count, Student **students){
    for (int i = 0; i < count; ++i) {
        students[i] = student_new();
    }
}

void student_print(Student * s) {
    printf("%i: gpa: %g, age: %hi;", s->id, s->gpa, s->age);
}

AdvStudent * advstudent_new(enum Type type) {
    // Foglalás
    switch (type) {
        case BSc:
        //...
        break;
        case MSc:
        //...
        break;
        case PhD:
        //...
        break;
        default:
        // ...
        break;

    }
    // visszaadjuk
}

void advstudent_print(AdvStudent *s) {

}

int main(){
    srand(2384523);
    Student *students[STUDENT_COUNT];
    student_init(STUDENT_COUNT, students);
    for (int i = 0; i < STUDENT_COUNT; ++i) {
        student_print(students[i]);
        printf("\n");
    }

    AdvStudent s;
    s.type = MSc;
    s.data.credit = 43.4;
    //s.data.completed = 14;
    printf("%i", s.data.completed);

    printf("\nsize: %zu\n", sizeof(AdvStudent));
}