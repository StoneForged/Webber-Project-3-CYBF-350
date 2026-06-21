//Brandon Webber
//CYBF 350 Summer 2026

//For some reason only runs in debug mode but could be an issue with my pc

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

int max_students = 5;

int add_grade(int *grades, int grade, int current_students, int max_students) {
    // This function would add a grade to the grades array
    if (current_students < max_students) {
        grades[current_students] = grade;
        printf("Grade added succesfully!\n\n");
        return 0; // Success, return new student count
    } else {
        // If the current number of students has reached the maximum capacity, print an error message and return failure.
        printf("Cannot add grade, capacity reached. Please expand capacity first.\n\n");
        return -1; // Failure, capacity reached
    }
}

int print_grades(int *grades, int current_students) {
    // This function would print all the grades in the grades array.
    int index = 0;
    while (index < current_students) {
        //interate through array and display each grade with it's index
        printf("%d: %d\n", index, grades[index]);
        index++;
    }
    printf("\n");
    return 0;
}

int calculate_average(int *grades, int current_students) {
    int total = 0;
    for (int i = 0; i < current_students; i++) {
        total += grades[i];
    }
    //calculate and print avaerage grade to user
    if (current_students > 0) {
        printf("Average grade: %d\n\n", total / current_students);
    }else {
        //print an error message if 0 grades are logged
        printf("No grades to calculate average.\n\n"); 
    }
    return 0;
}

int expand_capacity(int **grades, int *current_capacity) {
    // This function would double the capacity of the grades array.
    *grades = realloc(*grades, (*current_capacity) * 2 * sizeof(int));
    //check if reallocation was successful, if not print an error message and return failure
    if (*grades == NULL) {
        printf("Memory reallocation failed\n");
        return -1;
    }
    //double capacity and return success
    *current_capacity *= 2;
    return 0;
}

int main() {
    bool running = true;
    int option;
    int current_students = 0;
    int *grades = malloc(max_students * sizeof(int));
    int *previous_grades = calloc(max_students, sizeof(int));
    //make sure memory allocation was successful, if not print an error message and exit program
    if (grades == NULL || previous_grades == NULL) {
        printf("Memory allocation failed\n");
        return -1;
    }
    //main loop to display menu and process user input
    while (running) {
        printf("Enter the number for the option you wish to select:\n");
        printf("1: Add student grade\n");
        printf("2: Print all student grades\n");
        printf("3: Print average grade\n");
        printf("4: Expand Student Capacity\n");
        printf("5: Exit\n");
        scanf("%d", &option);
        printf("\n");
        if (option == 1) {
            //add a student grade to the grades array
            int grade;
            printf("Enter the student's grade: ");
            scanf("%d", &grade);
            if (add_grade(grades, grade, current_students, max_students) == 0) {
                current_students++;
            }
        } else if (option == 2) {
            //display all grades and there index to user
            print_grades(grades, current_students);
        } else if (option == 3) {
            //calculate and print average grade to user
            calculate_average(grades, current_students);
        } else if (option == 4) {
            //store previous grades before expanding capacity
            free(previous_grades);
            previous_grades = calloc(max_students, sizeof(int));
            for (int i = 0; i < current_students; i++) {
                previous_grades[i] = grades[i];
            }
            if (expand_capacity(&grades, &max_students) == 0) {
                printf("Capacity expanded successfully to %d.\n\n", max_students);
            }
        } else if (option == 5) {
            running = false;
            printf("Exiting program. Goodbye!\n");
        }
    }
    free(grades);
    free(previous_grades);
    return 0;
}


