#include<stdio.h>
#include<conio.h>
#include<string.h>
#include<stdlib.h>



void menu();
int authenticate(char [],char []);
void inputdonation();
void viewdonation();
void updatedonation();
void distribution();
void displaydistribution();
void bubblesort();
void searchdonation();
void deldonation();




void main()
{
	
	system("color b");	
	char username[30], password[30];
	int pert;
	
		printf("\n");
		printf("         Pesase sign in to continue!  \n");
		printf("\n");
	do
	{
		printf("\n Username:");
		gets(username); fflush(stdin);
		printf("\nPassword:");
		gets(password); fflush(stdin);
		pert = authenticate(username,password);
		(pert==0);
	}

		while(pert==0);
}
	

int authenticate(char us[], char pw[])
{	
	if(strcmp(us, "robert")==0)
	{
		if(strcmp(pw, "robert123")==0)
		{
			printf("\nsign in successful!!\n\n");
			printf("\npress any key to enter Main menu\n");
			getch();
			menu();
		}
		else
		{
			printf("Sorry please enter correct password!!\n\a");
			getch();
			return 0;	
		}
	}
	else
	{
		printf("\nSorry please enter correct username!!\n\a");
		getch();
		return 0;
	}
} 

void menu()
{
	int e;
	system("cls");
	printf("\n\n...................................................\n");
	printf("\tWelcome\n");
	printf("\t\n Covid19 Donation Management system");
	printf("\t\n Authorized from Goverment of Malaysia");
	printf("\n......................................................\n");
	printf("Press 1 to input Donation\n");
	printf("Press 2 to view Donation\n");
	printf("Press 3 to add Donation\n");
	printf("press 4 to distribute Donation\n");
	printf("Press 5 to search donation\n");
	printf("Press 6 to view donation\n");
	printf("Press 7 to delete donation\n");
	printf("\nPress 8 to signed out\n");
	
	printf("\n\n\n\n\n\nWhich operation do you want to perform?\n");
	scanf("%d", &e); fflush(stdin);
	switch(e)
	{	
		case 1:inputdonation(); break;
		case 2:viewdonation();  break;
		case 3:updatedonation(); break;
		case 4:distribution(); break;
	    case 5:searchdonation(); break;
	    case 6:displaydistribution();break;
	    case 7:deldonation();break;
		case 8:printf("\n\nSignout successfully!!");
		return ;
	}	
}

void inputdonation()
{
	int choice;
	char name_of_the_supply[30];
	char supply_code[30];
	char donator[30];
	int no_of_shipments;
	float quantity_recieved;
	FILE *rc;
	rc=fopen("donation1.txt","a");
	if(rc==NULL)
	{
		printf("file could not be opened");
		getch();
		return;
	}
	for(;;)
	{
	system("cls");
	printf("\t.............................\n\n");
	printf("\t\tEnter donation records\n\n");
	printf("\t...............................\n");
	printf("name of the supply:\n"); scanf("%s", &name_of_the_supply);fflush(stdin);
	printf("\nsupply code:\n");scanf("%s", &supply_code);fflush(stdin);
	printf("\ndonator:\n"); scanf("%s", &donator);fflush(stdin);
	printf("\nNo of shipments:\n");scanf("%d", &no_of_shipments);fflush(stdin);
	printf("\nquantity recieved(in millions):\n");scanf("%f", &quantity_recieved);fflush(stdin);
	fprintf(rc,"%s %s %s %d %f\n", name_of_the_supply,supply_code,donator,no_of_shipments,quantity_recieved);
	printf("\n recorded successfully!\n\n!");
	printf("Do you want to continue?? 0[yes],1[no]"); scanf("%d", &choice);
	if(choice==0)
	{
		continue;	
	}
	else
	break;
	}
	fclose(rc);
	printf("\n\n\nPress any key to return main menu");
	getch();
	menu();
}

void viewdonation()
{	
	char name_of_the_supply[30],donator[30],supply_code[30];
	int no_of_shipments;
	float quantity_recieved; 
	FILE *rc;
	rc=fopen("donation1.txt","r");
	if(rc==NULL)
	{
		printf("file could not be read");
		getch();
		return;
	}
	printf("|_______________________|_______________|_____________|______________|______________________|\n");
	printf("| Name of supply        |  Supply code  |   Donator   |   Shipments  | quantity(in millions)|\n");
	printf("|_______________________|_______________|_____________|______________|______________________|\n");
	while(fscanf(rc,"%s %s %s %d %f\n",name_of_the_supply,supply_code,donator,&no_of_shipments,&quantity_recieved)==5)
	{
		
	printf("|%23s|%15s|%13s|%14d|%19f   |\n",name_of_the_supply,supply_code,donator,no_of_shipments,quantity_recieved);
	printf("|_______________________|_______________|_____________|______________|______________________|\n");
	}
	fclose(rc);
	printf("\n\n\npress any key to return main menu");
	getch();
	menu();	
}


void updatedonation()
{
		
		char name_of_the_supply[30];
		char supply_code[30],check_supply_code[30];
		char donator[30];
		int no_of_shipments;
		float quantity_recieved,updated_donation;

		FILE *L2= fopen("donation1.txt","r");
		FILE *L3=fopen("tmp.txt","a");

		if(L2==NULL || L3==NULL)
		{
			printf("\n sorry!error occurs"); getch(); return;
		}
		printf("\n Supply Code:\n "); scanf("%s",check_supply_code); fflush(stdin);
		printf("\n Quantity recieved(in million):\n"); scanf("%f",&updated_donation); fflush(stdin);

		while(fscanf(L2,"%s %s %s %d %f\n",name_of_the_supply,supply_code,donator,&no_of_shipments,&quantity_recieved)==5)
		{
			if(strcmp(supply_code,check_supply_code)==0)
		{
		quantity_recieved= quantity_recieved + updated_donation;
		fprintf(L3,"%s %s %s %d %f\n",name_of_the_supply,supply_code,donator,no_of_shipments,quantity_recieved);
		continue;
		}
			fprintf(L3,"%s %s %s %d %f\n",name_of_the_supply,supply_code,donator,no_of_shipments,quantity_recieved);
		}
		fclose(L2);
		fclose(L3);
		remove("donation1.txt");
		rename("tmp.txt","donation1.txt");
		printf("\n\n\npress any key to return main menu");
		getch();
		menu();
}







void distribution()
{
	char name_of_the_supply[30],supply_code[30],donator[30],check_supply[30];
	int no_of_shipments;
	double quantity_recieved,dist_quantity;

	FILE *L2=fopen("donation1.txt","r");
	FILE *L3=fopen("distribution.txt","a");
	FILE *temp=fopen("temp.txt","a");
	

	if(L2==NULL || L3==NULL)
	{
		printf("\n sorry!File Could Not be opened.\nTry again.\n"); getch(); return;
	}

	printf("\nSupply code: "); scanf("%s",&check_supply); fflush(stdin);
	printf("\nDistribution Quantity: "); scanf("%lf",&dist_quantity); fflush(stdin);
	while(fscanf(L2,"%s %s %s %d %lf\n",name_of_the_supply,supply_code,donator,&no_of_shipments,&quantity_recieved)==5)
	{
		if(strcmp(check_supply,supply_code)==0)
	{
		quantity_recieved=quantity_recieved-dist_quantity;
		fprintf(temp,"%s %s %s %d %lf\n",name_of_the_supply,supply_code,donator,no_of_shipments,quantity_recieved);
		fprintf(L3,"%s %f\n",supply_code,dist_quantity);
		continue;
	}
		fprintf(temp,"%s %s %s %d %lf\n",name_of_the_supply,supply_code,donator,no_of_shipments,quantity_recieved);
	}
	printf("\n	Data enterd successfully in distribution.txt"); getch();
	fclose(L2);
	fclose(L3);
	fclose(temp);
	remove("donation1.txt");
	rename("temp.txt","donation1.txt");
	printf("\n\npress any key to return main menu");
	getch(); 
	menu();
	
}

void searchdonation()
{
	FILE *rc;
	char name_of_the_supply[30], supply_code[30], donator[30],sc[30];
	int no_of_shipments;
	float quantity_recieved;
	rc=fopen("donation1.txt","r");
	if(rc==NULL)
	{
    	printf("\n sorry! file could not opened!\n Try again\n");
    	getch();
    	return;
	}
	printf("\n enter supply code to be searched:"); gets(sc); fflush(stdin);

	while(fscanf(rc,"%s %s %s %d %f\n", name_of_the_supply,supply_code,donator,&no_of_shipments,&quantity_recieved)==5)
	{	
    	if(strcmp(sc,supply_code)==0)
    	{
        	printf("\n name of the supply: %s \n\n quantity_recieved: %f\n", name_of_the_supply, quantity_recieved);
        	fclose(rc);
       	 	getch();
       	}
	}
	printf("\n %s Donation is not found!!\n", sc);
	fclose(rc);
	printf("\n\npress any key to return main menu");
	getch();
	menu();
}

void deldonation()
{

FILE *rc=fopen("donation1.txt","r");
FILE *rc1=fopen("tmp.txt","a");

 char name_of_the_supply[30],donator[30],supply_code[30],sc[30];
 int no_of_shipments;
 float quantity_recieved;

  printf("\n Enter supply code to delete:");
  scanf("%s",&sc); fflush(stdin);

   while(fscanf(rc,"%s %s %s %d %f\n",name_of_the_supply,supply_code,donator,&no_of_shipments,&quantity_recieved)==5)
   {

    	if(strcmp(sc,supply_code)==0)
    	{
        	continue;
    	}
        fprintf(rc1,"%s %s %s %d %f\n",name_of_the_supply,supply_code,donator,no_of_shipments,quantity_recieved);
	}
    fclose(rc);
	fclose(rc1);
	remove("donation1.txt");
    rename("tmp.txt","donation1.txt");
    printf("\n\npress any key to goto menu");
    getch();
	menu();       
 }
 
 
struct distem{
	char name_of_the_supply[30],supply_code[30],donator[30];
	int no_of_shipments;
	float quantity_recieved;
};
 
 
 void bubblesort(struct distem P[], int n)
{
	int i,j;
	struct distem tmp;
	for(i=0;i<n-1;i++)
	{
		for(j=0;j<n-i;j++)
		{
			if(P[j].quantity_recieved<P[j+1].quantity_recieved)
			{
				tmp=P[j];
				P[j]=P[j+1];
				P[j+1]=tmp;
			}
		}
	}
	return;
}
 
 
void viewdistribution(struct distem P[], int n)
{
	
	int i;
	for(i=0;i<n;i++)
	{
		printf("\n %s\t\t%f",P[i].supply_code,P[i].quantity_recieved);
	}
	printf("\n\n press any key to goto menu");
	getch();
	menu();
	
}


void displaydistribution()
{
    int i=0;
    struct distem A[40];
    struct distem tmp;
    char supply_code[30],supply_name[30],donator[30];
    float quantity_recieved;
    int shipment;
    FILE *rc=fopen("distribution.txt","r");
    if(rc==NULL)
    {
        printf("\n    No files found :|\n");  
    }
    printf("\n    Distribution List...\n");
    printf("\n    ----------------------------------");
    printf("\n    Supply Code    Dist.Quantity(M)");
    printf("\n    ----------------------------------");
    while(fscanf(rc,"%s %f",supply_code,&quantity_recieved)==2)
    {
        tmp.quantity_recieved=quantity_recieved;
        strcpy(tmp.supply_code,supply_code);
        A[i]=tmp;
        i++;
    }
    fclose(rc);
    bubblesort(A,i);
    viewdistribution(A,i);
    printf("\n\npress any key to goto menu");
    getch();
    menu();
}



