#include <stdio.h>
#include <string.h>
#include <ctype.h>

char toUpper(unsigned char c);

typedef struct {
    char courseName[64];
    char courseSched[4];
    unsigned int courseHours;
    unsigned int courseSize;
} COURSE;

int main(void) {
    char input[255];
    int courseNum;
    int courseHours;

    FILE *file = fopen("courses.dat", "r+b");

    if (file == NULL) {
        printf("File could not be opened\n");
        return 1;
    }

    while (fgets(input, 255, stdin) != NULL) {
        COURSE temp;
        COURSE newCourse;
        printf("Enter one of the following actions or press CTRL-D to exit.\nC - create a new course record\nR - read an exisitng course record\nU - update an existing course record\nD - delete an exisitng course record");

        input[0] = toUpper(input[0]);
        switch (input[0]) {
            case 'C':
                // create a course
                fgets(input, 255, stdin);
                sscanf(input, "%d", &courseNum);
                fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                fread(&temp, sizeof(COURSE), 1, file);

                if (temp.courseHours != 0) {
                    printf("Course has already been created\n");
                    break;
                } else {
                    fgets(newCourse.courseName, 64, stdin); // reads new course name into COURSE variable newCourse
                    newCourse.courseName[strcspn(newCourse.courseName, "\n")] = '\0'; // gets rid of newline character of courseName

                    fgets(newCourse.courseSched, 4, stdin); // reads new course schedule into COURSE variable newCourse
                    newCourse.courseSched[strcspn(newCourse.courseSched, "\n")] = '\0'; // gets rid of the newline character of newCourse

                    fgets(input, 255, stdin); // reads the next input ( course hours)
                    sscanf(input, "%u", &newCourse.courseHours);

                    fgets(input, 255, stdin); // reads the next input ( course size )
                    sscanf(input, "%u", &newCourse.courseSize);

                    fseek(file, courseNum * sizeof(COURSE), SEEK_SET); // sets position back to beginning of file
                    fwrite(&newCourse, sizeof(COURSE),1, file); // writes changes into files
                }

                break;
            case 'R':
                // read a course number
                fgets(input, 255, stdin);
                sscanf(input, "%d", &courseNum);

                // seek to the right position
                fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                fread(&temp, sizeof(COURSE), 1, file);

                // if course exists
                if (temp.courseHours != 0) {
                    // print all fields
                    printf("Course number: %d\n"
                           "Course name: %s\n"
                           "Scheduled days: %s\n"
                           "Credit hours: %u\n"
                           "Enrolled Students: %u\n", courseNum, temp.courseName, temp.courseSched, temp.courseHours, temp.courseSize);
                } else {
                    // print all fields
                    printf("Course number: %d\n"
                           "Course name: %s\n"
                           "Scheduled days: %s\n"
                           "Credit hours: %u\n"
                           "Enrolled Students: %u\n", courseNum, temp.courseName, temp.courseSched, temp.courseHours, temp.courseSize);
                }
                break;
            case 'U':
                // update a course file
                break;
            case 'D':
                // delete a course file
                break;
            default:
                printf("Invalid option");
        }
    }
    fclose(file);
    return 0;
}

typedef struct {
    char courseName[64];
    char courseSched[4];
    unsigned int courseHours;
    unsigned int courseSize;
} COURSE;

