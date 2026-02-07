#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Validasi
#define MIN_LENGTH 5
#define MAX_LENGTH 32
#define MIN_NUMBER 1
#define MAX_NUMBER 11
#define MIN_GRADE 0
#define MAX_GRADE 100
#define MIN_PASS 65
#define TOTAL_SUBJECT 3

char col_char = '-';

char section_char = '|';

int isrunning = 1;
// Struktur Grade
typedef struct{
	float gradeSubject[3];
	float sum_grade;
	float average_grade;
	int pass;
	char status[10];
} Grade;
// Struktur Student
typedef struct{
	char name[MAX_LENGTH];
	char id[11];
	Grade grade;
	
} Student;

// Menu & Input function declaration
// menu utama 
void mainMenu();
// menu  menambahkan data
void addStudentMenu();
// mengambil input yang berkaitan dengan identitas
void identificationInput(Student *student);
// get all grade input
void gradeInput(Student *student);

// Merge Sort
void merge(Student student[],int left, int middle, int right);
void mergeSort(Student student[],int left,  int right);
// Memanggil sort data dengan data yang udah disiapkan
void sortData();
// tambah siswa
void addNewStudent(Student *student);
// menampilkan siswa
void displayStudent();
// menghitung total siswa
int countStudent();
// menghitung total nilai
float sumGrade(float grade_1, float grade_2, float grade_3);
// menghitung nilai rata rata
float avgGrade(float totalGrade);
// menentukan pass atau tidak
int checkPass(float grade);
// tulis ulang data
void writeData(Student student[], int data_count);
// tabel
void printCol(); 

int main()
{
	mainMenu();	
	return 0;
}
void mainMenu()
{
	do{
		printf("============================================\n");
		printf("\tStudent Managament System\n")	;
		printf("============================================\n");
		printf("1.\tTambah Siswa Baru\n");
		printf("2.\tTampilkan Semua Data Siswa\n");
		printf("0.\tExit\n");
		int option;
		while(1)
		{
			printf("Pilihan: ");
			if(scanf("%d", &option) == 1)
			{
				break;
			}
			else
			{
				printf("[ERROR] Pilihan harus berupa angka\n");
				int buffer;
	        	while ((buffer = getchar()) != '\n' && buffer != EOF);
			}
		}
		getchar();
		switch(option)
		{
			case 1:
			{
			
				addStudentMenu();

				break;	
			}
			case 2:
			{
				printf("\n\tData Siswa\n\n");
				 displayStudent();
				break;	
			}
			case 0:
			{
				isrunning = 0;
				break;		
			}
			default:
				{
					printf("Masukan Opsi yang valid (1, 2, 0)\n");
					continue;
				}
		}
	}
	while(isrunning == 1);
}
void addStudentMenu()
{
	int studentCount;
	
	while(1)
	{
		printf("Masukan jumlah siswa yang ingin ditambahkan: \t");
		if(scanf("%d", &studentCount) == 1)
		{
			if(studentCount < 0)
			{
				
				printf("[ERROR] Input Invalid (Harus Lebih Dari 0)\n");
			}
			else
			{
				break;	
			}
			
		}
		else
		{
			
				printf("[ERROR] Harus berupa angka\n");
			int buffer;
        	while ((buffer = getchar()) != '\n' && buffer != EOF);
		}
	}
	getchar();
	for(int j=0; j<studentCount; j++)
	{
		Student student;
		identificationInput(&student);	
	}
	sortData();
}
void identificationInput(Student *student)
{
	char name[256];
	while(1)
	{
		printf("Masukan Nama siswa :\t");
		scanf("%[^\n]", name);
		getchar();
		int salah = 1;
		if(strlen(name) < MIN_LENGTH || strlen(name) > MAX_LENGTH)
		{
			printf("[ERROR] Nama siswa harus terdiri dari %d karakter sampai %d karakter\n", MIN_LENGTH, MAX_LENGTH);
			continue;
		}
		else
		{
			for(int i=0; i<strlen(name); i++)
			{
				if(name[i] >= 'A' && name[i] <= 'Z' || name[i] >= 'a' && name[i]<= 'z' || name[i] == ' ' || name[i] == '_')
				{
					
				}
				else
				{
					salah = 0;
				}
			}
			if(salah == 0)
			{
				printf("[ERROR] Nama Harus Berupa Huruf\n");	
			}
			else
			{
				break;
			}
		}
	}	
	while(strlen(name) < MIN_LENGTH || strlen(name) > MAX_LENGTH);
	strcpy(student->name, name);
	
	printf("Masukan ID siswa :\t");
	scanf("%s", student->id);
	getchar();
	while(strlen(student->id) < MIN_NUMBER || strlen(student->id) > MAX_NUMBER)
	{
		printf("[ERROR] ID Siswa harus memiliki panjang karakter %d sampai %d\n", MIN_NUMBER, MAX_NUMBER);
		printf("Masukan ID siswa:\t");
		scanf("%s", student->id);
		getchar();
	}
	
	gradeInput(student);
}
void gradeInput(Student *student)
{
	for(int i=0; i<TOTAL_SUBJECT; i++)
	{
		while(1)
		{
			printf("Masukan nilai ke %d : \t", i+1);
			if(scanf("%f", &student->grade.gradeSubject[i]) == 1)
			{
				if(student->grade.gradeSubject[i] < MIN_GRADE || student->grade.gradeSubject[i] > MAX_GRADE)
				{
					printf("[ERROR] Range nilai Invalid  (%d-%d)\n", MIN_GRADE, MAX_GRADE);	
				}
				else
				{
					break;
				}
			}
			else
			{
				printf("[ERROR] Nilai harus berupa angka!\n");
				int buffer;
        		while ((buffer = getchar()) != '\n' && buffer != EOF);	
			}	
		}	
	}
	getchar();
	student->grade.sum_grade = sumGrade(student->grade.gradeSubject[0],student->grade.gradeSubject[1],student->grade.gradeSubject[2]);
	student->grade.average_grade = avgGrade(student->grade.sum_grade);
	student->grade.pass	 = checkPass(student->grade.average_grade);
	addNewStudent(student);
}
void addNewStudent(Student *student)
{
	FILE* dataStudent;
	dataStudent = fopen("datastudent.txt","a");
	char passStatus[10];
	if(student->grade.pass == 0)
	{
		strcpy(passStatus,"Failed");
	}
	else
	{
		strcpy(passStatus,"Pass");
	}
	int total_data = countStudent();
	if(total_data == 0)
	{
			fprintf(dataStudent,"%-34s %-14s %-8s %-8s %-16s %-16s %s  \t\tStatus \n", "Name", "ID", "Grade 1", "Grade 2", "Grade 3","Grade Sum", "Average_Grade");
	}
	fprintf(dataStudent,"%-*s %-*s %8.2f %8.2f %8.2f %16.2f %16.2f \t\t %s",MAX_LENGTH + 2, student->name,MAX_NUMBER + 1, student->id,student->grade.gradeSubject[0],student->grade.gradeSubject[1],student->grade.gradeSubject[2],student->grade.sum_grade,student->grade.average_grade, passStatus);
	fprintf(dataStudent,"\n");
	printf("Sukses menambahkan siswa dengan ID %s\n", student->id);
	fclose(dataStudent);
	
}
int countStudent()
{
    FILE* dataStudent = fopen("datastudent.txt", "r");
    if (!dataStudent) return 0;
    char header[256];
	fgets(header, sizeof(header), dataStudent);
	
    char a[2056];
    int index = 0;
    while (fgets(a, sizeof(a), dataStudent) != NULL)
    {
        index++;
    }
    fclose(dataStudent);
    return index;
}
void printCol()
{
	// based on min_number max_number
	int max_col = MAX_LENGTH-1 + MAX_NUMBER+1 + 10 + 10 + 36;
	for(int i=0; i<max_col; i++)
	{
		if(i ==  MAX_LENGTH-1 || i == 0 || i == MAX_LENGTH-1 + MAX_NUMBER+1 || i == MAX_LENGTH-1 + MAX_NUMBER+1 + 8 || i == MAX_LENGTH-1 + MAX_NUMBER+1 + 16 || i == MAX_LENGTH-1 + MAX_NUMBER+1 + 8 + 8 + 8 || i == MAX_LENGTH-1 + MAX_NUMBER+1 + 24 || i == MAX_LENGTH-1 + MAX_NUMBER+1 + 40) 
		{
			printf("%c", section_char);
		}
		printf("%c",col_char);
	}
	printf("%c", section_char);
	printf("\n");
}
void displayStudent()
{
	int total_student = countStudent();
	FILE* dataStudent;
	dataStudent = fopen("datastudent.txt","r");
	if (total_student == 0) 
	{
	    printf("Belum ada data student yang ditambahkan\n");
	    fclose(dataStudent);
	    return;
	}
	Student *data_student = (Student*) malloc(total_student * sizeof(Student));
	char header[256];
	fgets(header, sizeof(header), dataStudent);
	printCol();      
	printf(" %-*s %-*s %-*s %-8s %-8s %-22s %s\n", MAX_LENGTH - 1, "Nama", MAX_NUMBER + 1,"ID", 8, "Nilai 1","Nilai 2","Nilai 3","Nilai Terakhir","Status" );
	int index = 0;
	while(fscanf(dataStudent, "%31[^0-9] %s %f %f %f %f %f %s",data_student[index].name,data_student[index].id, &data_student[index].grade.gradeSubject[0], &data_student[index].grade.gradeSubject[1], &data_student[index].grade.gradeSubject[2], &data_student[index].grade.sum_grade,&data_student[index].grade.average_grade, 
	data_student[index].grade.status) != EOF)
	{	
			fgetc(dataStudent);
			index++;
	}
	for(int i=0; i<index; i++)
	{	
		printCol();
		printf(" %s %-*s %7.2f %7.2f %7.2f %10.2f \t\t%s\n", data_student[i].name, MAX_NUMBER + 1,data_student[i].id, data_student[i].grade.gradeSubject[0],data_student[i].grade.gradeSubject[1],data_student[i].grade.gradeSubject[2],data_student[i].grade.average_grade,data_student[i].grade.status );	
	}
	
	printCol();
	fclose(dataStudent);
	free(data_student);
}
void writeData(Student student[], int data_count)
{
	FILE* dataStudent;
	dataStudent = fopen("datastudent.txt","w");
	fprintf(dataStudent,"%-34s %-14s %-8s %-8s %-16s %-16s %s \t\tStatus\n", "Nama", "ID", "Nilai 1", "Nilai 2", "Nilai 3","Total Nilai", "Nilai Rata-Rata");
	for(int index=0; index<data_count; index++)
	{
		fprintf(dataStudent,"%-*s %-*s %8.2f %8.2f %8.2f %16.2f %16.2f \t\t\t%s",MAX_LENGTH + 2, student[index].name,MAX_NUMBER + 1, student[index].id,student[index].grade.gradeSubject[0],student[index].grade.gradeSubject[1],student[index].grade.gradeSubject[2],student[index].grade.sum_grade,student[index].grade.average_grade, student[index].grade.status);
		fprintf(dataStudent,"\n");
	}
	
	fclose(dataStudent);
}
float sumGrade(float grade1, float grade2, float grade3)                                          
{
	return grade1 + grade2 + grade3;
}

float avgGrade(float totalGrade)
{
	return totalGrade/3;
}

int checkPass(float grade)
{
	if(grade >= MIN_PASS)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}
// Sorting Algorithm
void merge(Student student[],int left, int middle, int right)
{
	int nLeft = middle - left + 1;
	int nRight = right - middle;
	
	Student *leftData = (Student*) malloc(nLeft * sizeof(Student));
	Student *rightData = (Student*) malloc(nRight * sizeof(Student));
	
	for(int z=0; z<nLeft; z++)
	{
		leftData[z] = student[z + left];
	}
	for(int y=0; y<nRight; y++)
	{
		rightData[y] = student[y + middle + 1];
	}
	int i,j,k;
	i=0;
	j=0;
	k = left;
	
	while(i < nLeft && j < nRight)
	{
		if(leftData[i].grade.average_grade >= rightData[j].grade.average_grade)
		{
			student[k] = leftData[i];
			i++;
		}
		else
		{
			student[k] = rightData[j];
			j++;
		}
		k++;
	}
	while(i <nLeft)
	{
			student[k] = leftData[i];
			i++;
			k++;
	}
	while(j <nRight)
	{
			student[k] = rightData[j];
			j++;
			k++;
	}
	free(leftData);
	free(rightData);
}
void mergeSort(Student student[],int left,  int right)
{
	if(left >= right) return;
	int middle = left + (right - left ) / 2;
	mergeSort(student,left,middle);
	mergeSort(student,middle+1,right);
	merge(student,left,middle,right);
}
void sortData()
{
	int total_student = countStudent();
	char skip[1024];
	FILE* dataStudent;
	if (total_student <= 1) return;
	dataStudent = fopen("datastudent.txt","r");
	if (!dataStudent) return;
	Student *data_student = (Student*) malloc(total_student * sizeof(Student));
	int index = 0;
	char header[256];
	fgets(header, sizeof(header), dataStudent);
	while(fscanf(dataStudent, "%31[^0-9] %s %f  %f  %f  %f  %f  %s",data_student[index].name,data_student[index].id, &data_student[index].grade.gradeSubject[0], &data_student[index].grade.gradeSubject[1], &data_student[index].grade.gradeSubject[2], &data_student[index].grade.sum_grade,&data_student[index].grade.average_grade, 
	data_student[index].grade.status) != EOF)
	{	
		fgetc(dataStudent);
		index++;
	
	}
	mergeSort(data_student,0,index - 1);
	writeData(data_student,index);
	fclose(dataStudent);
	free(data_student);
}