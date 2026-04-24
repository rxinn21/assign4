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
    long courseNum;
    COURSE temp;
    COURSE newCourse;
    int result;

    FILE *file = fopen("courses.dat", "r+b");

    if (file == NULL) {
        printf("File could not be opened\n");
        return 1;
    }

    printf("Enter one of the following actions or press CTRL-D to exit.\nC - create a new course record\nR - read an existing course record\nU - update an existing course record\nD - delete an exisitng course record\n");


    while (fgets(input, 255, stdin) != NULL) {
        COURSE temp;
        COURSE newCourse;
        printf("Enter one of the following actions or press CTRL-D to exit.\nC - create a new course record\nR - read an exisitng course record\nU - update an existing course record\nD - delete an exisitng course record");

        input[0] = toupper(input[0]);
        printf("DEBUG action: %c\n", input[0]);
        memset(&newCourse, 0, sizeof(COURSE));
        switch (input[0]) {
            case 'C':
                // create a course
                fgets(input, 255, stdin);
                sscanf(input, "%ld", &courseNum);
                fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                result = fread(&temp, sizeof(COURSE), 1, file);
                printf("DEBUG result: %d, courseHours: %u\n", result, temp.courseHours);
                if (temp.courseHours != 0 || result == 0) {
                    printf("ERROR: course already exists\n");
                    fgets(input, 255, stdin); // skip name
                    fgets(input, 255, stdin); // skip sched
                    fgets(input, 255, stdin); // skip hours
                    fgets(input, 255, stdin); // skip size
                } else {
                    fgets(newCourse.courseName, 255, stdin); // reads new course name into COURSE variable newCourse
                    strcpy(newCourse.courseName, temp.courseName);
                    newCourse.courseName[strcspn(newCourse.courseName, "\n")] = '\0'; // gets rid of newline character of courseName

                    fgets(input, 255, stdin); // reads new course schedule into COURSE variable newCourse
                    sscanf(input, "%s", newCourse.courseSched);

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
                sscanf(input, "%ld", &courseNum);

                // seek to the right position
                fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                result = fread(&temp, sizeof(COURSE), 1, file);

                // if course exists
                if (temp.courseHours != 0 || result == 0) {
                    // print all fields
                    printf("Course number: %d\n"
                           "Course name: %s\n"
                           "Scheduled days: %s\n"
                           "Credit hours: %u\n"
                           "Enrolled Students: %u\n", courseNum, temp.courseName, temp.courseSched, temp.courseHours, temp.courseSize);
                } else {

                    // print error
                    printf("ERROR: course not found\n");
                    break;
                }
                break;
            case 'U':
                // update a course file

                // read course number
                fgets(input, 255, stdin);
                sscanf(input, "%ld", &courseNum);

                // fseek and fread into temp
                fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                result = fread(&temp, sizeof(COURSE), 1, file);

                if (temp.courseHours != 0 || result == 0) {
                    // course name update
                    fgets(input, 255, stdin);
                    if (input[0] != '\n') {
                        strcpy(temp.courseName, input);
                        temp.courseName[strcspn(temp.courseName, "\n")] = '\0';
                    }

                    // course schedule update
                    fgets(input, 255, stdin);
                    if (input[0] != '\n') {
                        sscanf(input, "%s", temp.courseSched);
                    }


                    // course hours update
                    fgets(input, 255, stdin);
                    sscanf(input, "%u", &temp.courseHours);
                    if (input[0] != '\n') {
                        sscanf(input, "%u", &temp.courseHours);
                    }

                    // course size update
                    fgets(input, 255, stdin);
                    sscanf(input, "%u", &temp.courseSize);
                    if (input[0] != '\n') {
                        sscanf(input, "%u", &temp.courseSize);
                    }

                    // set back to beginning of file
                    fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                    fwrite(&temp, sizeof(COURSE), 1, file);
                } else {
                    printf("ERROR: course not found\n");
                    fgets(input, 255, stdin); // skip name
                    fgets(input, 255, stdin); // skip sched
                    fgets(input, 255, stdin); // skip hours
                    fgets(input, 255, stdin); // skip size
                    break;
                }
                break;
            case 'D':
                // delete a course file

                // read the course number
                fgets(input, 255, stdin);
                sscanf(input, "%ld", &courseNum);

                // fseek and fread into temp
                fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                result = fread(&temp, sizeof(COURSE), 1, file);


                if (temp.courseHours != 0 || result == 0) {
                    memset(&temp, 0, sizeof(COURSE));
                    fseek(file, courseNum * sizeof(COURSE), SEEK_SET);
                    fwrite(&temp, sizeof(COURSE), 1, file);
                    printf("%d was successfully deleted.\n", courseNum);
                } else {
                    printf("ERROR: course not found\n");
                    break;
                }
                break;
            default:
                printf("ERROR: invalid option\n");
        }
        printf("Enter one of the following actions or press CTRL-D to exit.\nC - create a new course record\nR - read an existing course record\nU - update an existing course record\nD - delete an exisitng course record\n");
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

