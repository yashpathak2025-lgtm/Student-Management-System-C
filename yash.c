#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student {
    int roll;
    char name[50];
    float cMarks, maths, english;
    float total, percentage;
    char grade;
};

struct Student s[100];
int count = 0;

void login();
void addStudent();
void displayStudent();
void searchStudent();
void deleteStudent();
void updateStudent();
void calculateResult(int i);
void showTopper();
void showFailed();
void showStatistics();

void login() {
    char user[20], pass[20];
    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", pass);

    if(strcmp(user,"admin")==0 && strcmp(pass,"1234")==0) {
        printf("\nLogin Successful!\n");
    } else {
        printf("Invalid Login!\n");
        exit(0);
    }
}


void calculateResult(int i) {
    s[i].total = s[i].cMarks + s[i].maths + s[i].english;
    s[i].percentage = s[i].total / 3;

    if(s[i].percentage >= 90) s[i].grade = 'A';
    else if(s[i].percentage >= 75) s[i].grade = 'B';
    else if(s[i].percentage >= 60) s[i].grade = 'C';
    else s[i].grade = 'F';
}

void addStudent() {
    printf("\nEnter Roll: ");
    scanf("%d", &s[count].roll);

    printf("Enter Name: ");
    scanf("%s", s[count].name);

    printf("Enter C Marks: ");
    scanf("%f", &s[count].cMarks);

    printf("Enter Maths Marks: ");
    scanf("%f", &s[count].maths);

    printf("Enter English Marks: ");
    scanf("%f", &s[count].english);

    calculateResult(count);
    count++;
    printf("Student Added!\n");
}

void displayStudent() {
    int i;
    for(i=0;i<count;i++) {
        printf("\nRoll: %d", s[i].roll);
        printf("\nName: %s", s[i].name);
        printf("\nC: %.2f Maths: %.2f English: %.2f", s[i].cMarks, s[i].maths, s[i].english);
        printf("\nTotal: %.2f Percentage: %.2f Grade: %c\n", s[i].total, s[i].percentage, s[i].grade);
    }
}

void searchStudent() {
    int roll, i, found=0;
    printf("Enter Roll to Search: ");
    scanf("%d",&roll);

    for(i=0;i<count;i++) {
        if(s[i].roll==roll) {
            printf("\nFound: %s %.2f%% Grade %c\n", s[i].name, s[i].percentage, s[i].grade);
            found=1;
        }
    }
    if(!found) printf("Not Found!\n");
}

void deleteStudent() {
    int roll,i,j,found=0;
    printf("Enter Roll to Delete: ");
    scanf("%d",&roll);

    for(i=0;i<count;i++) {
        if(s[i].roll==roll) {
            for(j=i;j<count-1;j++) s[j]=s[j+1];
            count--;
            printf("Deleted!\n");
            found=1;
            break;
        }
    }
    if(!found) printf("Not Found!\n");
}

void updateStudent() {
    int roll,i,found=0;
    printf("Enter Roll to Update: ");
    scanf("%d",&roll);

    for(i=0;i<count;i++) {
        if(s[i].roll==roll) {
            printf("Enter New Marks (C Maths Eng): ");
            scanf("%f%f%f",&s[i].cMarks,&s[i].maths,&s[i].english);
            calculateResult(i);
            printf("Updated!\n");
            found=1;
        }
    }
    if(!found) printf("Not Found!\n");
}

void showTopper() {
    int i,j;
    struct Student temp;
    for(i=0;i<count-1;i++)
        for(j=i+1;j<count;j++)
            if(s[i].percentage < s[j].percentage) {
                temp=s[i]; s[i]=s[j]; s[j]=temp;
            }

    printf("\n--- Topper List ---\n");
    for(i=0;i<count;i++)
        printf("%d. %s %.2f%%\n", i+1, s[i].name, s[i].percentage);
}

void showFailed() {
    int i;
    printf("\nFailed Students:\n");
    for(i=0;i<count;i++)
        if(s[i].grade=='F')
            printf("%s %.2f%%\n", s[i].name, s[i].percentage);
}

void showStatistics() {
    int i;
    float sum=0, high=0, low=100;

    for(i=0;i<count;i++) {
        sum += s[i].percentage;
        if(s[i].percentage > high) high = s[i].percentage;
        if(s[i].percentage < low) low = s[i].percentage;
    }

    printf("\nTotal Students: %d", count);
    printf("\nAverage: %.2f", sum/count);
    printf("\nHighest: %.2f", high);
    printf("\nLowest: %.2f\n", low);
}

int main() {
    int ch;

    while(1) {
        printf("\n1.Add 2.Display 3.Search 4.Delete 5.Update\n");
        printf("6.Topper 7.Failed 8.Stats 9.Exit\nChoice: ");
        scanf("%d",&ch);

        switch(ch) {
            case 1: addStudent(); break;
            case 2: displayStudent(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: updateStudent(); break;
            case 6: showTopper(); break;
            case 7: showFailed(); break;
            case 8: showStatistics(); break;
            default: printf("Invalid Choice");
        }
    }
}