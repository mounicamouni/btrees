//#include "Initialisations.h"
//struct student{
//	int id;
//	char name[32];
//};
//struct dataPage{
//	struct student data[3];
//	char unused[20];
//}dp;
//struct indexPage{
//	int childPageId[16];
//	int key[15];
//	char unused[4];
//}ip;
//int get_seek_position(int id){
//	int x = 0;
//	for (int i = 0; i < 15; i++){
//		if (ip.key[i] > id)
//		{
//			printf("\n%d\n", ip.childPageId[i]-1);
//			x = (ip.childPageId[i]-1) * 128;
//			break;
//		}
//	}
//	if (id > ip.key[14]){
//		x = (ip.childPageId[15]-1) * 128;
//	}
//	return x;
//}
//
//void get_student_id(int id,FILE *ff,long end){
//	fseek(ff, end, SEEK_SET);
//	fread(&ip, sizeof(struct indexPage), 1, ff);
//	int x = get_seek_position(id);
//
//	fseek(ff, x, SEEK_SET);
//
//	fread(&dp, sizeof(struct dataPage), 1, ff);
//	for (int i = 0; i < 3; i++){
//		if (dp.data[i].id==id)
//		printf("%d %s  ", dp.data[i].id, dp.data[i].name);
//	}
//}
//
//int contains(char *str, char *substr){
//	int len1 = 0, len2 = 0;
//	for (len1 = 0; str[len1] != '\0'; len1++){}
//	for (len2 = 0; substr[len2] != '\0'; len2++){}
//	int flag = 1;
//	for (int i = 0; i<len1-len2; i++){
//		flag = 1;
//		for (int j = 0; j < len2; j++){
//			if (str[i+j] != substr[j])
//				flag = 0;
//		}
//		if (flag == 1)
//			return 1;
//	}
//
//	return 0;
//}
//
//void get_range_id_name(int a, int b, char *s, FILE *ff, long end){
//	fseek(ff, end, SEEK_SET);
//	fread(&ip, sizeof(struct indexPage), 1, ff);
//
//	long  start = get_seek_position(a);
//	long  last = get_seek_position(b);
//
//	fseek(ff, start, SEEK_SET);
//
//	while (1){
//		if (ftell(ff) == last)
//			break;
//
//		fread(&dp, sizeof(struct dataPage), 1, ff);
//		for (int i = 0; i < 3; i++){
//			if (dp.data[i].id >= a &&dp.data[i].id <= b && contains(dp.data[i].name,s))
//				printf("%d %s  \n", dp.data[i].id, dp.data[i].name);
//		}
//		
//	}
//	fread(&dp, sizeof(struct dataPage), 1, ff);
//	for (int i = 0; i < 3; i++){
//		if (dp.data[i].id >= a &&dp.data[i].id <= b)
//			printf("%d %s  ", dp.data[i].id, dp.data[i].name);
//	}
//	printf("\n");
//}
//
//void get_range_id(int a, int b, FILE *ff, long end){
//	fseek(ff, end, SEEK_SET);
//	fread(&ip, sizeof(struct indexPage), 1, ff);
//
//	long  start = get_seek_position(a);
//	long  last = get_seek_position(b);
//
//	fseek(ff, start, SEEK_SET);
//
//	while (1){
//		if (ftell(ff) == last)
//			break;
//
//		fread(&dp, sizeof(struct dataPage), 1, ff);
//		for (int i = 0; i < 3; i++){
//			if (dp.data[i].id >= a &&dp.data[i].id <= b )
//			printf("%d %s  ", dp.data[i].id, dp.data[i].name);
//		}
//		printf("\n");
//	}
//	fread(&dp, sizeof(struct dataPage), 1, ff);
//	for (int i = 0; i < 3; i++){
//		if (dp.data[i].id >= a &&dp.data[i].id <= b)
//		printf("%d %s  ", dp.data[i].id, dp.data[i].name);
//	}
//	printf("\n");
//}
//
//
//int main(){
//	FILE *fp = fopen("randomuserdata.csv", "r");
//	FILE *fp1 = fopen("pagelevel148.bin", "wb");
//
//	struct student *s;
//	char buff[255];
//	int count = 0, len = 0, tot = 0;
//	char **arr;
//	fgets(buff, 255, fp);
//	s = (struct student*)malloc(sizeof(struct student) * 3);
//	int pivot = 0;
//	while (fgets(buff, 255, fp) != NULL){
//		tot++;
//		len = 0;
//		arr = tokenize(buff, &len);
//		s[count].id = to_num(arr[0]);
//		strcpy(s[count].name, arr[1]);
//
//		dp.data[count] = s[count];
//		count++;
//		if (count % 3 == 0){
//			pivot++;
//			fwrite(&dp, sizeof(struct dataPage), 1, fp1);
//			count = 0;
//		}
//	}
//
//	for (int i = 0; i < 3 - count; i++){
//		s[i + count].id = 0;
//		strcpy(s[i + count].name, "");
//
//		dp.data[i + count] = s[i + count];
//	}
//	fwrite(&dp, sizeof(struct dataPage), 1, fp1);
//
//	fclose(fp);
//	fclose(fp1);
//
//
//	FILE *ff = fopen("pagelevel148.bin", "a+b");
//	fseek(ff, 0, SEEK_END);
//	long int  end = ftell(fp);
//	long int cur;
//
//	ff = fopen("pagelevel148.bin", "a+b");
//	pivot = 0;
//	int c = 0, counter = 1;
//	fread(&dp, sizeof(struct dataPage), 1, ff);
//	while (1){
//		if (ftell(ff) == end)
//			break;
//
//		if (pivot != 15){
//			fread(&dp, sizeof(struct dataPage), 1, ff);
//			ip.childPageId[pivot] = counter;
//			ip.key[pivot] = dp.data[0].id;
//			pivot++;
//			counter++;
//		}
//		else{
//			c++;
//			ip.childPageId[pivot] = counter;
//			fread(&dp, sizeof(struct dataPage), 1, ff);
//			pivot = 0;
//			counter++;
//			cur = ftell(ff);
//			fseek(ff, 0, SEEK_END);
//			fwrite(&ip, sizeof(struct indexPage), 1, ff);
//			fseek(ff, cur, SEEK_SET);
//			break;
//		}
//	}
//	if (pivot != 0){
//		c++;
//		for (int i = pivot; i < 16; i++){
//			ip.childPageId[i] = -1;
//			ip.key[i] = -1;
//		}
//		ip.childPageId[15] = -1;
//		fseek(ff, 0, SEEK_END);
//		fwrite(&ip, sizeof(struct indexPage), 1, ff);
//	}
//
//	fclose(ff);
//	
//	ff = fopen("pagelevel148.bin", "rb");
//	fseek(ff, end, SEEK_SET);
//	
//	fread(&ip, sizeof(struct indexPage), 1, ff);
//	int id;
//	printf("enter student id\n");
//	scanf("%d", &id);
//	get_student_id(id, ff,end);
//
//	int a, b;
//	printf("enter range values\n");
//	scanf("%d %d", &a, &b);
//	get_range_id(a, b, ff, end);
//
//	char *name = (char*)malloc(sizeof(char) * 20);
//	printf("enter range values and substring\n");
//	scanf("%d %d", &a, &b);
//	scanf("%s", name);
//	get_range_id_name(a, b,name, ff, end);
//
//
//	fclose(ff);
//	_getch();
//}
//
//
//
////////////////////////////////////////////////student id rnage name values