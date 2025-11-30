#include<stdio.h>
#include<string.h>

typedef struct{
	char name[50];
	char rollno[10];
	int marks[3];
	char grade[3];
	float percentage;
} Student;

int main(){
	int n;
	printf("Enter number of students: ");
	scanf("%d", &n);
	Student students[n];
	int sum[n];
	for(int i=0; i<n; i++){
		sum[i]=0;
	}
	float total_sum=0;
	for(int i=0; i<n; i++){
		printf("\nEnter Student %d name: ", i+1);
		scanf(" %[^\n]", students[i].name);
		printf("Enter Student roll no: ");
		scanf("%s", students[i].rollno);
		printf("Enter marks for three subjects:\n");
		for(int j=0; j<3; j++){
			int temp;	
			do{
				printf("Subject %d marks (0-100): ", j+1);
				scanf("%d", &temp);
				if(temp<0 || temp>100){
					printf("Please input valid marks!\n");
				}
			} while(temp<0 || temp>100);
			students[i].marks[j]=temp;				
			sum[i]+=students[i].marks[j];
		}
		float avg=(float)sum[i]/3;
		total_sum+=avg;
		students[i].percentage=avg;
		if(avg>=90 && avg<=100) strcpy(students[i].grade, "A+");
		else if(avg>=80 && avg<90) strcpy(students[i].grade, "A");
		else if(avg>=70 && avg<80) strcpy(students[i].grade, "B+");
		else if(avg>=60 && avg<70) strcpy(students[i].grade, "B");				
		else if(avg>=50 && avg<60) strcpy(students[i].grade, "C");
		else if(avg<50) strcpy(students[i].grade, "F");
		
		printf("Percentage = %.2f\n", students[i].percentage);
		printf("Grade = %s\n", students[i].grade);
	}
	float class_avg=total_sum/n;
	printf("\nClass Average = %.2f\n\n", class_avg);
	
	printf("Students below average:\n");
	printf("Roll No\tName\tPercentage\n");
	printf("------------------------------------------\n");
	for(int i=0; i<n; i++){
		if(students[i].percentage<class_avg){
			printf("%s\t%s\t%.2f\n", students[i].rollno, students[i].name, students[i].percentage);
		}
	}
	
	printf("\nStudents above average:\n");
	printf("Roll No\tName\tPercentage\n");
	printf("------------------------------------------\n");
	for(int i=0; i<n; i++){
		if(students[i].percentage>=class_avg){
			printf("%s\t%s\t%.2f\n", students[i].rollno, students[i].name, students[i].percentage);
		}
	}		
	
	int choice;
					
	do{
		printf("\n\tSEARCH MENU\n");
		printf("1. Search By Grade\n");
		printf("2. Search By Name\n");
		printf("3. Display Students Rank\n");
		printf("4. Exit\n");
		printf("Enter you choice: ");
		scanf("%d", &choice);
		char search_grade[3];
		char search_name[50];
		switch(choice){
			case 1:
				printf("Enter Grade: ");
				scanf("%s", search_grade);
				printf("Roll No\tName\tPercentage\tGrade\n");
				printf("------------------------------------------\n");
				for(int i=0; i<n; i++){
					if(strcmp(search_grade, students[i].grade)==0){
						printf("%s\t%s\t%.2f\t%s\n", students[i].rollno, students[i].name, students[i].percentage, students[i].grade);
					}
				}
				break;
			case 2:
				printf("Enter Name: ");
				scanf(" %[^\n]", search_name);
				for(int i=0; i<n; i++){
					if(strcmp(search_name, students[i].name)==0){
						printf("%s\t%s\t%.2f\t%s\n", students[i].rollno, students[i].name, students[i].percentage, students[i].grade);
					}
				}
				break;
			case 3:{
				Student sorted[n];
				for(int i=0; i<n; i++){
					sorted[i]=students[i];
				}
				for(int i=0; i<n-1; i++){
					for(int j=0; j<n-i-1; j++){
						if(sorted[j].percentage<sorted[j+1].percentage){
							Student temp=sorted[j];
							sorted[j]=sorted[j+1];
							sorted[j+1]=temp;
						}
					}
				}
				
				printf("\nRank\tRoll No\tName\tPercentage\tGrade\n");
				printf("-------------------------------------------------------------\n");
				
				for(int i=0; i<n; i++){
					printf("%d\t%s\t%s\t%.2f\t%s\n", i+1, sorted[i].rollno, sorted[i].name, sorted[i].percentage, sorted[i].grade);
				}
				break;
			}
			case 4:
				return 0;
			default:
				printf("Invalid Input! Try Again!\n");
		}
	} while(choice!=4);
	
	
	return 0;
}

