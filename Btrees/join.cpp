#include "Initialisations.h"
#include<Windows.h>
struct student{
	int id;
	char name[32];
};
struct marks{
	int sid;
	int mark[4];
};
struct dataPage1{
	byte page_type=	1;
	byte tid;
	char unused[18];
	struct student data[3];
}dp1;


struct dataPage2{
	byte page_type = 1;
	byte tid;
	char unused[6];
	struct marks data[6];
}dp2;

struct indexPage{
	byte page_type = 2;
	byte tid;
	char unused[2];
	int childPageId[16];
	int key[15];
}ip;
int ind = 0;
struct tablePage{
	byte page_type = 3;
	byte tid;
	char unused[6];
	int rootPageId[10];
	char tableName[10][8];
}tp;

void insertStudentData(int *value){

	FILE *fp = fopen("randomuserdata.csv", "r");
	FILE *fp1 = fopen("2tables.bin", "wb");
	struct student *s;
	char buff[255];
	int count = 0, len = 0, tot = 0;
	char **arr;
	fgets(buff, 255, fp);
	s = (struct student*)malloc(sizeof(struct student) * 3);
	int pivot = 0;
	while (fgets(buff, 255, fp) != NULL){
		
		len = 0;
		arr = tokenize(buff, &len);
		s[count].id = to_num(arr[0]);
		strcpy(s[count].name, arr[1]);

		dp1.data[count] = s[count];
		count++;
		if (count % 3 == 0){
			pivot++;
			dp1.tid = 0;
			fwrite(&dp1, sizeof(struct dataPage1), 1, fp1);
			for (int i = 0; i < 3; i++){
				printf("%d %s\n", dp1.data[i].id, dp1.data[i].name);
			}
			count = 0;
			tot++;
		}
		
		if (tot == 16){
			break;
		}
	}
	fclose(fp);
	fclose(fp1);


	FILE *ff = fopen("2tables.bin", "a+b");
	fseek(ff, 0, SEEK_END);
	long int  end = ftell(fp);
	long int cur;

	ff = fopen("2tables.bin", "a+b");
	pivot = 0;
	int c = 0, counter = *value;
	fread(&dp1, sizeof(struct dataPage1), 1, ff);
	while (1){
		if (ftell(ff) == end)
			break;
			fread(&dp1, sizeof(struct dataPage1), 1, ff);
			ip.childPageId[pivot] = counter;
			ip.key[pivot] = dp1.data[0].id;
			printf("%d %d \n", ip.childPageId[pivot], ip.key[pivot]);
			pivot++;
			counter++;
	}
	
	ip.childPageId[pivot] = counter;
	fread(&dp1, sizeof(struct dataPage1), 1, ff);
	counter++;
	cur = ftell(ff);
	fseek(ff, 0, SEEK_END);

	for (int i = 0; i < 15; i++)
		printf("%d %d|| ", ip.childPageId[i], ip.key[i]);

	printf("\n");
	fwrite(&ip, sizeof(struct indexPage), 1, ff);
	fseek(ff, cur, SEEK_SET);

	fseek(ff, 0, SEEK_END);
	tp.rootPageId[ind] = ftell(fp);
	strcpy(tp.tableName[ind], "Student");
	ind++;
	*value = counter;
}
void insertMarksData(int *value){
	FILE *fp = fopen("StudentMarksData.csv", "r");
	FILE *fp1 = fopen("2tables.bin", "a+b");
	fseek(fp1, 0, SEEK_END);
	long int start = ftell(fp1);
	struct marks *m;
	char buff[255];
	int count = 0, len = 0, tot = 0;
	char **arr;
	fgets(buff, 255, fp);
	m = (struct marks*)malloc(sizeof(struct marks) * 6);
	int pivot = 0;
	while (fgets(buff, 255, fp) != NULL){
		len = 0;
		arr = tokenize(buff, &len);
		m[count].sid = to_num(arr[0]);
		m[count].mark[0] = to_num(arr[1]);
		m[count].mark[1] = to_num(arr[2]);
		m[count].mark[2] = to_num(arr[3]);
		m[count].mark[3] = to_num(arr[4]);
		dp2.tid = 1;

		dp2.data[count] = m[count];

		count++;
		if (count % 6 == 0){
			pivot++;
			dp2.tid = 1;
			fwrite(&dp2, sizeof(struct dataPage2), 1, fp1);
			/*for (int i = 0; i < 6; i++){

				printf("%d ", dp2.data[i].sid);
				for (int j = 0; j < 6; j++){
					printf("%d ", dp2.data[i].mark[j]);
				}
				printf("\n");
			}*/
			count = 0;
			tot++;
		}
		if (tot == 8){
			break;
		}
	}
	fclose(fp);
	fclose(fp1);

	
	FILE *ff = fopen("2tables.bin", "a+b");
	fseek(ff, 0, SEEK_END);
	long int  end = ftell(fp);
	long int cur;

	ff = fopen("2tables.bin", "a+b");
	fseek(ff, start, SEEK_SET);
	pivot = 0;
	int c = 0, counter = *value+1;
	fread(&dp2, sizeof(struct dataPage2), 1, ff);
	/*for (int i = 0; i < 6; i++){

		printf("%d ", dp2.data[i].sid);
		for (int j = 0; j < 6; j++){
			printf("%d ", dp2.data[i].mark[j]);
		}
		printf("\n");
	}*/

	while (1){
		if (ftell(ff) == end)
			break;
		fread(&dp2, sizeof(struct dataPage2), 1, ff);
		ip.childPageId[pivot] = counter;
		ip.key[pivot] = dp2.data[0].sid;
		printf("%d %d \n", ip.childPageId[pivot], ip.key[pivot]);
		pivot++;
		counter++;
	}

	ip.childPageId[pivot] = counter;
	fread(&dp2, sizeof(struct dataPage2), 1, ff);
	counter++;
	cur = ftell(ff);
	fseek(ff, 0, SEEK_END);

	if (pivot != 16){
	c++;
	for (int i = pivot; i < 15; i++){
			ip.childPageId[i] = -1;
			ip.key[i] = -1;
	}
	ip.childPageId[15] = -1;
	fseek(ff, 0, SEEK_END);
		fwrite(&ip, sizeof(struct indexPage), 1, ff);
	}
	

	fseek(ff, end, SEEK_SET);
	fread(&ip, sizeof(struct indexPage), 1, ff);

	for (int i = 0; i < 15; i++)
		printf("%d %d|| ", ip.childPageId[i], ip.key[i]);

	printf("\n");
	//fwrite(&ip, sizeof(struct indexPage), 1, ff);
	//fseek(ff, cur, SEEK_SET);
	fseek(ff, 0, SEEK_END);

	tp.rootPageId[ind] = ftell(fp);
	strcpy(tp.tableName[ind], "Marks");
	ind++;
	*value = counter;
}


int get_seek_position(int id){
	int x = 0;
	int flag = 0;
	for (int i = 0; i < 15; i++){
		if (ip.key[i] == -1)
		{
			break;
			flag = 1;
		}
		if (ip.key[i] > id)
		{
		//	printf("\n%d\n", ip.childPageId[i]-1);
			x = (ip.childPageId[i]-1) * 128;
			break;
		}
	}
	if (id > ip.key[14] && ip.key[14]!=-1){
		x = (ip.childPageId[15]-1) * 128;
	}
	return x;
}

void get_student_id(int id,FILE *ff,long end){
	fseek(ff, end, SEEK_SET);

	fread(&ip, sizeof(struct indexPage), 1, ff);
	
//	for (int i = 0; i < 15; i++){
//		printf("%d %d ", ip.childPageId[i], ip.key[i]);
//	}
	int x = get_seek_position(id);

	fseek(ff, x, SEEK_SET);

	fread(&dp1, sizeof(struct dataPage1), 1, ff);
	for (int i = 0; i < 3; i++){
		if (dp1.data[i].id==id)
		printf("\n\n%d %s  ", dp1.data[i].id, dp1.data[i].name);
	}
}

void get_student_marks(int id, FILE *ff, long end){
	fseek(ff, end, SEEK_SET);

	fread(&ip, sizeof(struct indexPage), 1, ff);

	int x = get_seek_position(id);

	fseek(ff, x, SEEK_SET);

	fread(&dp2, sizeof(struct dataPage2), 1, ff);
	for (int i = 0; i < 6; i++){
		if (dp2.data[i].sid == id){
	//		printf("\n%d ", dp2.data[i].sid);
			for (int j = 0; j < 4; j++){
				printf("%d ", dp2.data[i].mark[j]);
			}
		}
	}
}


void read(){
	FILE *ff = fopen("2tables.bin", "rb");
	fseek(ff, 0, SEEK_END);
	printf("%d \n", ftell(ff));
	fread(&tp, sizeof(struct tablePage), 1, ff);

	printf("%d %d ", tp.rootPageId[0], tp.rootPageId[1]);


	fseek(ff, tp.rootPageId[0], SEEK_SET);
	fread(&ip, sizeof(struct indexPage), 1, ff);

	printf("\n");
	for (int i = 0; i < 15; i++)
		printf("%d %d|| ", ip.childPageId[i], ip.key[i]);
	printf("\n\n");

	struct indexPage ip1;

	fseek(ff, tp.rootPageId[1], SEEK_SET);
	fread(&ip1, sizeof(struct indexPage), 1, ff);
	for (int i = 0; i < 15; i++)
		printf("%d %d|| ", ip1.childPageId[i], ip1.key[i]);

	int x;
	printf("\n");
	for (int i = 0; i < 15; i++){
		x = ip.childPageId[i] * 128;
		fseek(ff, x, SEEK_SET);
		fread(&dp1, sizeof(struct dataPage1), 1, ff);
		for (int i = 0; i < 3; i++){
			printf("%d %s ", dp1.data[i].id, dp1.data[i].name);
		}
		printf("\n");
	}

}


int main(){
	int counter = 1;
	insertStudentData(&counter);
	insertMarksData(&counter);

	FILE *ff = fopen("2tables.bin", "a+b");
	fwrite(&tp,sizeof(struct tablePage),1,ff );
	fclose(ff);


	long int end1, end2;
	end1 = tp.rootPageId[0];
	end2 = tp.rootPageId[1];
	ff = fopen("2tables.bin", "rb");
	for (int i = 1; i <= 40; i++)
	{
		get_student_id(i, ff, end1);
		get_student_marks(i, ff, end2);
	}
//	read();

	_getch();
	return 0;

}