#include <stdio.h>

#define NO_SCORE 5
#define NO_STD 10

typedef struct {
    char name[16];
    char surname[20];
    int score[NO_SCORE];
    float total;
} Student;

void readStudentData(Student *pStd);
void findTotalScore(Student *pStd);
float findAverage(Student s);
void findLessThanTen(Student s);

int main() {

    Student std[NO_STD];
    FILE *fp;
    int i,j;
    float avg;

    /* ---------- Write file ---------- */

    fp = fopen(".\\lab11\\no2\\std10.txt","w");

    if(fp == NULL){
        printf("Cannot open file\n");
        return 1;
    }

    for(i=0;i<NO_STD;i++){

        printf("\nStudent %d\n",i+1);
        readStudentData(&std[i]);

        fprintf(fp,"%s %s",std[i].name,std[i].surname);

        for(j=0;j<NO_SCORE;j++){
            fprintf(fp," %d",std[i].score[j]);
        }

        fprintf(fp,"\n");
    }

    fclose(fp);

    /* ---------- Read file ---------- */

    fp = fopen(".\\lab11\\no2\\std10.txt","r");

    if(fp == NULL){
        printf("Cannot open file\n");
        return 1;
    }

    printf("\n\n========== STUDENT REPORT ==========\n");

    for(i=0;i<NO_STD;i++){

        fscanf(fp,"%s %s",
               std[i].name,
               std[i].surname);

        for(j=0;j<NO_SCORE;j++){
            fscanf(fp,"%d",&std[i].score[j]);
        }

        findTotalScore(&std[i]);

        avg = findAverage(std[i]);

        printf("\nAverage score = %.2f",avg);

        findLessThanTen(std[i]);

        printf("\n------------------------------------\n");
    }

    fclose(fp);

    return 0;
}

void readStudentData(Student *pStd){

    int i;

    printf("Name : ");
    scanf("%s",pStd->name);

    printf("Surname : ");
    scanf("%s",pStd->surname);

    for(i=0;i<NO_SCORE;i++){
        printf("Score %d : ",i+1);
        scanf("%d",&pStd->score[i]);
    }
}

void findTotalScore(Student *pStd){

    int i;

    printf("\n%s %s scores :",pStd->name,pStd->surname);

    pStd->total = 0;

    for(i=0;i<NO_SCORE;i++){
        printf("%6d",pStd->score[i]);
        pStd->total += pStd->score[i];
    }

    printf("\nTotal score = %.2f",pStd->total);
}

float findAverage(Student s){
    return s.total/NO_SCORE;
}

void findLessThanTen(Student s){

    int i,count=0;

    printf("\nScore less than 10");

    for(i=0;i<NO_SCORE;i++){

        if(s.score[i] < 10){
            printf("\nTest %d = %d",i+1,s.score[i]);
            count++;
        }

    }

    if(count==0)
        printf(" -> None");
}
