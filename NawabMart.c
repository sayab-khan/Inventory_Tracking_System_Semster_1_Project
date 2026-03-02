//header files
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>

//for adding colors
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

//structures
typedef struct
{
	int ID;
	char Name[50];
	float Price;
	int Quantity;
} Product;

typedef struct
{
	int ID;
	char Name[50];
	char Phone[20];
	char Address[100];
} Supplier;

typedef struct
{
	int ID;
	char Name[50];
	float Price;
	int Quantity;
} Purchase;

typedef struct
{
	int ID;
	char Name[50];
	float Price;
	int Quantity;
} Sale;

//File Pointers
FILE *fproduct, *temp1, *fsupplier, *temp2, *fpurchase, *temp3, *fsale, *temp4;

//Common Functions
void WelcomeScreen();
void LoadingBar();
void PressEnter();
void MainMenu();

//Product Managment Functions
void ProductMenu();
void ProdAdd();
void ProdView();
void ProdSearch();
void ProdUpdate();
void ProdDelete();

//Supplier Managment Functions
void SupplierMenu();
void SuppAdd();
void SuppView();
void SuppSearch();
void SuppUpdate();
void SuppDelete();

//Purchase Managment Functions
void PurchaseMenu();
void PurchaseAdd();
void PurchaseView();
void PurchaseSearch();
void PurchaseUpdate();
void PurchaseDelete();

//Sale Managment Functions
void SaleMenu();
void SaleAdd();
void SaleView();
void SaleSearch();
void SaleUpdate();
void SaleDelete();

//Welcome Screen Function
void WelcomeScreen()
{
    system("cls");
	printf("\n");
	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_CYAN"  |                 WELCOME TO NAWAB MART                   |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
 	printf("\n");
    printf(ANSI_COLOR_RED"      _     _     ____     _       _     ____     _ ____                     \n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_RED"     | |\\  | |   /    \\   | |  __ | |   /    \\   | |    \\                  \n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_RED"     | | \\ | |  |  /\\  |  | | //\\ | |  |  /\\  |  | |____/                 \n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_RED"     | |  \\| |  | |__| |  | |//  \\| |  | |__| |  | |    \\                  \n"ANSI_COLOR_RESET);
    printf(ANSI_COLOR_RED"     |_|   \\_|  |_|  |_|  |__/    \\_|  |_|  |_|  |_|____/                  \n"ANSI_COLOR_RESET);
	printf("\n\n");
	LoadingBar();
}

//Loading Bar Function
void LoadingBar()
{
	printf("\n\n   Loading Program  ");
	for(int i=0; i<40; i++)
	{
	    printf("%c", 219);
    	for(int j=0; j<70000000; j++);
	}	
}

//Continue Function
void PressEnter()
{
	printf("\n\n   Press Enter to Continue..........");
	getch();
}


//Product Managment Functions
void ProdAdd()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                       Add Product                       |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Product ID: ");
	scanf("%d",&PID);
	
	Product p;
	fproduct = fopen("product.dat","rb");
	
	while(fread(&p, sizeof(Product),1,fproduct))
	{
		if(PID==p.ID)
		{
		  printf("\n   This Product ID Already Exists!\n");
		  Found++;
		}
    }
    fclose(fproduct);
	if(Found==0)
	{
	fproduct = fopen("product.dat","ab");
	p.ID=PID;
	printf("\n   Product ID: %d\n", p.ID);
	printf("\n   Enter Name: ");
	getchar();
	gets(p.Name);
	printf("\n   Enter Price: ");
	scanf("%f",&p.Price);
	printf("\n   Enter Quantity: ");
	scanf("%d",&p.Quantity); 
	fwrite(&p, sizeof(Product),1,fproduct);
	fclose(fproduct);
	
	printf("\n   Product added successfully!");
}
    PressEnter();
}

void ProdView()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Listed Products                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	fproduct = fopen("product.dat","rb");
	
	printf("\n   %-20s %-30s %-20s %-20s", "ID", "Name", "Price", "Stock");
	printf("\n   ------------------------------------------------------------------------------------------");
	
	Product p;
	while(fread(&p, sizeof(Product), 1, fproduct))
	{
		printf("\n   %-20d %-30s %-20.2f %-20d", p.ID, p.Name, p.Price, p.Quantity);
	}
	fclose(fproduct);
	PressEnter();
}

void ProdSearch()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Search Product                      |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Product ID: ");
	scanf("%d",&PID);
	Product p;
	fproduct = fopen("product.dat","rb");
	while(fread(&p,sizeof(Product),1,fproduct))
	{
		if(PID==p.ID)
		{
			printf("\n   Product Found!\n");
			printf("\n   ID: %d \n   Name: %s \n   Price: %.2f \n   Stock: %d", p.ID, p.Name, p.Price, p.Quantity);
		    printf("\n\n   -----------------------------------------------------------\n\n");
		    Found++;
		}
	}
	if(Found==0)
	{
		printf("\n   Product Can't Found!\n");
	}
	fclose(fproduct);
	PressEnter();
}

void ProdUpdate()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Update Product                      |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Product ID: ");
	scanf("%d",&PID);
	
	fproduct = fopen("product.dat","rb+");
	Product p;
	while(fread(&p,sizeof(Product),1,fproduct))
	{
		if(PID==p.ID)
		{
			printf("\n   Product Found!\n");
			printf("\n   Enter new details:\n");
			printf("\n   Enter Name: ");
			getchar();
			gets(p.Name);
			printf("\n   Enter Price: ");
			scanf("%f",&p.Price);
			printf("\n   Enter Quantity: ");
			scanf("%d",&p.Quantity);
	        printf("\n\n   Product Details Updated Successfully!");
	        
	        fseek(fproduct, -sizeof(Product), SEEK_CUR);
            fwrite(&p, sizeof(Product), 1, fproduct);
            
		    Found++;
		    break;
		}
	}
	if(Found==0)
	{
		printf("\n   Product Can't Found!\n");
	}
	fclose(fproduct);
	PressEnter();
}

void ProdDelete()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                      Delete Product                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Product ID: ");
	scanf("%d",&PID);
	Product p;
	fproduct = fopen("product.dat","rb");
	temp1 = fopen("temp1.dat", "wb");
	
	while(fread(&p,sizeof(Product),1,fproduct))
	{
		if(PID==p.ID)
		{
		    Found++;
		}
	    else
	    {
		    fwrite(&p, sizeof(Product), 1, temp1);
	    }
    }
	fclose(fproduct);
	fclose(temp1);
	
	remove("product.dat");
	rename("temp1.dat", "product.dat");
	 
	if(Found>0)
	{
	 printf("\n   Product Deleted Successfully!");
    }
	else
	{
	 printf("\n   Product ID can't Found!");
    }
	PressEnter();
}

//Supplier Managment Functions
void SuppAdd()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                       Add Supplier                      |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Supplier ID: ");
	scanf("%d",&SID);
	
	Supplier s;
	fsupplier = fopen("supplier.dat","rb");
	
	while(fread(&s, sizeof(Supplier),1,fsupplier))
	{
		if(SID==s.ID)
		{
		  printf("\n   This Supplier ID Already Exists!\n");
		  Found++;
		}
    }
    fclose(fsupplier);
	if(Found==0)
	{
	fsupplier = fopen("supplier.dat","ab");
	s.ID=SID;
	printf("\n   Supplier ID: %d\n", s.ID);
	printf("\n   Enter Name: ");
	getchar();
	gets(s.Name);
	printf("\n   Enter Phone Number: ");
	gets(s.Phone);
	printf("\n   Enter Address: ");
	gets(s.Address);
	
	fwrite(&s, sizeof(Supplier),1,fsupplier);
	fclose(fsupplier);
	
	printf("\n   Supplier added successfully!");
}
    PressEnter();
}

void SuppView()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                      Listed Supplier                    |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	fsupplier = fopen("supplier.dat","rb");
	
	printf("\n   %-20s %-30s %-20s %-30s", "ID", "Name", "Contact", "Address");
	printf("\n   ------------------------------------------------------------------------------------------------------------------");
	
	Supplier s;
	while(fread(&s, sizeof(Supplier), 1, fsupplier))
	{
		printf("\n   %-20d %-30s %-20s %-30s", s.ID, s.Name, s.Phone, s.Address);
	}
	fclose(fsupplier);
	PressEnter();
}

void SuppSearch()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                      Search Supplier                    |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Supplier ID: ");
	scanf("%d",&SID);
	Supplier s;
	fsupplier = fopen("supplier.dat","rb");
	while(fread(&s,sizeof(Supplier),1,fsupplier))
	{
		if(SID==s.ID)
		{
			printf("\n   Supplier Found!\n");
			printf("\n   ID: %d \n   Name: %s \n   Phone No: %s \n   Address: %d", s.ID, s.Name, s.Phone, s.Address);
		    printf("\n\n   -----------------------------------------------------------\n\n");
		    Found++;
		}
	}
	if(Found==0)
	{
		printf("\n   Supplier Can't Found!\n");
	}
	fclose(fsupplier);
	PressEnter();
}

void SuppUpdate()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Update Supplier                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Supplier ID: ");
	scanf("%d",&SID);
	
	fsupplier = fopen("supplier.dat","rb+");
	Supplier s;
	while(fread(&s,sizeof(Supplier),1,fsupplier))
	{
		if(SID==s.ID)
		{
			printf("\n   Supplier Found!\n");
			printf("\n   Enter new details:\n");
			printf("\n   Enter Name: ");
			getchar();
			gets(s.Name);
			printf("\n   Enter Phone No: ");
	        gets(s.Phone);
			printf("\n   Enter Address: ");
			gets(s.Address);
			
	        printf("\n\n   Supplier Details Updated Successfully!");
	        
	        fseek(fsupplier, -sizeof(Supplier), SEEK_CUR);
            fwrite(&s, sizeof(Supplier), 1, fsupplier);
            
		    Found++;
		    break;
		}
	}
	if(Found==0)
	{
		printf("\n   Supplier Can't Found!\n");
	}
	fclose(fsupplier);
	PressEnter();
}

void SuppDelete()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Delete Supplier                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Supplier ID: ");
	scanf("%d",&SID);
	Supplier s;
	fsupplier = fopen("supplier.dat","rb");
	temp2 = fopen("temp2.dat", "wb");
	
	while(fread(&s,sizeof(Supplier),1,fsupplier))
	{
		if(SID==s.ID)
		{
		    Found++;
		}
	    else
	    {
		    fwrite(&s, sizeof(Supplier), 1, temp2);
	    }
    }
	fclose(fsupplier);
	fclose(temp2);
	
	remove("supplier.dat");
	rename("temp2.dat", "supplier.dat");
	 
	if(Found>0)
	{
	 printf("\n   Supplier Deleted Successfully!");
    }
	else
	{
	 printf("\n   Supplier ID can't Found!");
    }
	PressEnter();
}

//Purchase Managment Functions
void PurchaseAdd()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                       Add Purchase                      |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Purchase ID: ");
	scanf("%d",&PID);
	
	Purchase p;
	fpurchase = fopen("purchase.dat","rb");
	
	while(fread(&p, sizeof(Purchase),1,fpurchase))
	{
		if(PID==p.ID)
		{
		  printf("\n   This Purchase ID Already Exists!\n");
		  Found++;
		}
    }
    fclose(fpurchase);
	if(Found==0)
	{
	fpurchase = fopen("purchase.dat","ab");
	p.ID=PID;
	printf("\n   Purchase ID: %d\n", p.ID);
	printf("\n   Enter Name: ");
	getchar();
	gets(p.Name);
	printf("\n   Enter Purchased Amount: ");
	scanf("%f",&p.Price);
	printf("\n   Enter Purchased Quantity: ");
	scanf("%d",&p.Quantity); 
	fwrite(&p, sizeof(Purchase),1,fpurchase);
	fclose(fpurchase);
	
	printf("\n   Purchase added successfully!");
}
    PressEnter();
}

void PurchaseView()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                      Listed Purchase                    |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	fpurchase = fopen("purchase.dat","rb");
	
	printf("\n   %-20s %-30s %-20s %-20s", "ID", "Name", "Price", "Quantity");
	printf("\n   ------------------------------------------------------------------------------------------");
	
	Purchase p;
	while(fread(&p, sizeof(Purchase), 1, fpurchase))
	{
		printf("\n   %-20d %-30s %-20.2f %-20d", p.ID, p.Name, p.Price, p.Quantity);
	}
	fclose(fpurchase);
	PressEnter();
}

void PurchaseSearch()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Search Purchase                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Purchase ID: ");
	scanf("%d",&PID);
	Purchase p;
	fpurchase = fopen("purchase.dat","rb");
	while(fread(&p,sizeof(Purchase),1,fpurchase))
	{
		if(PID==p.ID)
		{
			printf("\n   Purchase Found!\n");
			printf("\n   ID: %d \n   Name: %s \n   Purchased Amount: %.2f \n   Purchased Quantity: %d", p.ID, p.Name, p.Price, p.Quantity);
		    printf("\n\n   -----------------------------------------------------------\n\n");
		    Found++;
		}
	}
	if(Found==0)
	{
		printf("\n   Purchase Can't Found!\n");
	}
	fclose(fpurchase);
	PressEnter();
}

void PurchaseUpdate()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Update Purchase                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Purchase ID: ");
	scanf("%d",&PID);
	
	fpurchase = fopen("purchase.dat","rb+");
	Purchase p;
	while(fread(&p,sizeof(Purchase),1,fpurchase))
	{
		if(PID==p.ID)
		{
			printf("\n   Purchase Found!\n");
			printf("\n   Enter new details:\n");
			printf("\n   Enter Name: ");
			getchar();
			gets(p.Name);
			printf("\n   Enter Puchased Amount: ");
			scanf("%f",&p.Price);
			printf("\n   Enter Purchased Quantity: ");
			scanf("%d",&p.Quantity);
	        printf("\n\n   Product Details Updated Successfully!");
	        
	        fseek(fpurchase, -sizeof(Purchase), SEEK_CUR);
            fwrite(&p, sizeof(Purchase), 1, fpurchase);
            
		    Found++;
		    break;
		}
	}
	if(Found==0)
	{
		printf("\n   Purchase Can't Found!\n");
	}
	fclose(fpurchase);
	PressEnter();
}

void PurchaseDelete()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                     Delete Purchase                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int PID, Found=0;
	printf("   Enter Purchase ID: ");
	scanf("%d",&PID);
	Purchase p;
	fpurchase = fopen("purchase.dat","rb");
	temp3 = fopen("temp3.dat", "wb");
	
	while(fread(&p,sizeof(Purchase),1,fpurchase))
	{
		if(PID==p.ID)
		{
		    Found++;
		}
	    else
	    {
		    fwrite(&p, sizeof(Purchase), 1, temp3);
	    }
    }
	fclose(fpurchase);
	fclose(temp3);
	
	remove("purchase.dat");
	rename("temp3.dat", "purchase.dat");
	 
	if(Found>0)
	{
	 printf("\n   Purchase Deleted Successfully!");
    }
	else
	{
	 printf("\n   Purchase ID can't Found!");
    }
	PressEnter();
}

//Sale Managment Functions
void SaleAdd()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                         Add Sale                        |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Sale ID: ");
	scanf("%d",&SID);
	
	Sale s;
	fsale = fopen("sale.dat","rb");
	
	while(fread(&s, sizeof(Sale),1,fsale))
	{
		if(SID==s.ID)
		{
		  printf("\n   This Sale ID Already Exists!\n");
		  Found++;
		}
    }
    fclose(fsale);
	if(Found==0)
	{
	fsale = fopen("sale.dat","ab");
	s.ID=SID;
	printf("\n   Sale ID: %d\n", s.ID);
	printf("\n   Enter Name: ");
	getchar();
	gets(s.Name);
	printf("\n   Enter Sale Amount: ");
	scanf("%f",&s.Price);
	printf("\n   Enter Sale Quantity: ");
	scanf("%d",&s.Quantity); 
	fwrite(&s, sizeof(Sale),1,fsale);
	fclose(fsale);
	
	printf("\n   Sale added successfully!");
}
    PressEnter();
}

void SaleView()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                         View Sale                       |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	fsale = fopen("sale.dat","rb");
	
	printf("\n   %-20s %-30s %-20s %-20s", "ID", "Name", "Price", "Quantity");
	printf("\n   ------------------------------------------------------------------------------------------");
	
	Sale s;
	while(fread(&s, sizeof(Sale), 1, fsale))
	{
		printf("\n   %-20d %-30s %-20.2f %-20d", s.ID, s.Name, s.Price, s.Quantity);
	}
	fclose(fsale);
	PressEnter();
}

void SaleSearch()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                       Search Sale                       |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Sale ID: ");
	scanf("%d",&SID);
	Sale s;
	fsale = fopen("sale.dat","rb");
	while(fread(&s,sizeof(Sale),1,fsale))
	{
		if(SID==s.ID)
		{
			printf("\n   Sale Found!\n");
			printf("\n   ID: %d \n   Name: %s \n   Sale Amount: %.2f \n   Sale Quantity: %d", s.ID, s.Name, s.Price, s.Quantity);
		    printf("\n\n   -----------------------------------------------------------\n\n");
		    Found++;
		}
	}
	if(Found==0)
	{
		printf("\n   Sale Can't Found!\n");
	}
	fclose(fsale);
	PressEnter();
}

void SaleUpdate()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                       Update Sale                       |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Sale ID: ");
	scanf("%d",&SID);
	
	fsale = fopen("sale.dat","rb+");
	Sale s;
	while(fread(&s,sizeof(Sale),1,fsale))
	{
		if(SID==s.ID)
		{
			printf("\n   Sale Found!\n");
			printf("\n   Enter new details:\n");
			printf("\n   Enter Name: ");
			getchar();
			gets(s.Name);
			printf("\n   Enter Sale Amount: ");
			scanf("%f",&s.Price);
			printf("\n   Enter Sale Quantity: ");
			scanf("%d",&s.Quantity);
	        printf("\n\n   Sale Details Updated Successfully!");
	        
	        fseek(fsale, -sizeof(Sale), SEEK_CUR);
            fwrite(&s, sizeof(Sale), 1, fsale);
            
		    Found++;
		    break;
		}
	}
	if(Found==0)
	{
		printf("\n   Sale Can't Found!\n");
	}
	fclose(fsale);
	PressEnter();
}

void SaleDelete()
{
	system("cls");
	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_RED"  |                       Delete Sale                       |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_RED"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	int SID, Found=0;
	printf("   Enter Sale ID: ");
	scanf("%d",&SID);
	Sale s;
	fsale = fopen("sale.dat","rb");
	temp4 = fopen("temp4.dat", "wb");
	
	while(fread(&s,sizeof(Sale),1,fsale))
	{
		if(SID==s.ID)
		{
		    Found++;
		}
	    else
	    {
		    fwrite(&s, sizeof(Sale), 1, temp4);
	    }
    }
	fclose(fsale);
	fclose(temp4);
	
	remove("sale.dat");
	rename("temp4.dat", "sale.dat");
	 
	if(Found>0)
	{
	 printf("\n   Sale Deleted Successfully!");
    }
	else
	{
	 printf("\n   Sale ID can't Found!");
    }
	PressEnter();
}

//Main Menu Function
void MainMenu()
{
	system("cls");
	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_CYAN"  |                       Main Menu                         |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
	printf("\n");
	
	printf("   1. Product Management\n");
	printf("   2. Supplier Management\n");
	printf("   3. Puchase Management\n");
	printf("   4. Sale Management\n");
	printf("   5. Exit Program");
	printf("\n\n");
	int choice;
	printf("   Enter your Choice: ");
	scanf("%d",&choice);
		switch(choice)
	{
		case 1: ProductMenu(); break;
		case 2: SupplierMenu(); break;
		case 3: PurchaseMenu(); break;
		case 4: SaleMenu(); break;
		case 5: printf("\n\n   Program Has Been Closed....."); exit(0); break;
		default: system("cls"); printf("\n\n   Choice is invalid...."); PressEnter(); MainMenu(); break;
    }
}

//product Menu Function
 void ProductMenu()
 {
 	system("cls");
 	printf("\n");
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_CYAN"  |                     Product Managment                   |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
 	printf("\n");
	printf("   1. Add Product\n");
	printf("   2. View Product\n");
	printf("   3. Search Product\n");
	printf("   4. Update Product\n");
	printf("   5. Delete Product\n");
	printf("   6. Return to Main Menu");
	printf("\n\n");
	int choice;
	printf("   Enter Your Choice: ");
	scanf("%d",&choice);
	switch(choice)
	{
		case 1: ProdAdd(); ProductMenu(); break;
		case 2: ProdView(); ProductMenu(); break;
		case 3: ProdSearch(); ProductMenu(); break;
		case 4: ProdUpdate(); ProductMenu(); break;
		case 5: ProdDelete(); ProductMenu(); break;
		case 6: MainMenu(); break;
		default: system("cls"); printf("\n\n   Choice is invalid...."); PressEnter(); ProductMenu(); break;
	}
}

//supplier menu Function
  void SupplierMenu()
 {
 	system("cls");
 	printf("\n");
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_CYAN"  |                    Supplier Managment                   |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
 	printf("\n");
	printf("   1. Add Supplier\n");
	printf("   2. View Supplier\n");
	printf("   3. Search Supplier\n");
	printf("   4. Update Supplier\n");
	printf("   5. Delete Supplier\n");
	printf("   6. Return to Main Menu");
	printf("\n\n");
	int choice;
	printf("   Enter Your Choice: ");
	scanf("%d",&choice);
		switch(choice)
	{
		case 1: SuppAdd(); SupplierMenu(); break;
		case 2: SuppView(); SupplierMenu(); break;
		case 3: SuppSearch(); SupplierMenu(); break;
		case 4: SuppUpdate(); SupplierMenu(); break;
		case 5: SuppDelete(); SupplierMenu(); break;
		case 6: system("cls"); MainMenu(); break;
		default: system("cls"); printf("\n\n   Choice is invalid...."); PressEnter(); SupplierMenu(); break;
	}
 }
 
//purchase menu Function
  void PurchaseMenu()
 {
 	system("cls");
 	printf("\n");
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_CYAN"  |                    Purchase Managment                   |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
 	printf("\n");
	printf("   1. Add Purchase\n");
	printf("   2. View Purchase\n");
	printf("   3. Search Purchase\n");
	printf("   4. Update Purchase\n");
	printf("   5. Delete Purchase\n");
	printf("   6. Return to Main Menu");
	printf("\n\n");
	int choice;
	printf("   Enter Your Choice: ");
	scanf("%d",&choice);
		switch(choice)
	{
		case 1: PurchaseAdd(); PurchaseMenu(); break;
		case 2: PurchaseView(); PurchaseMenu(); break;
		case 3: PurchaseSearch(); PurchaseMenu(); break;
		case 4: PurchaseUpdate(); PurchaseMenu(); break;
		case 5: PurchaseDelete(); PurchaseMenu(); break;
		case 6: system("cls"); MainMenu(); break;
		default: system("cls"); printf("\n\n   Choice is invalid...."); PressEnter(); PurchaseMenu(); break;
	}
 }
 
//sale menu Function
  void SaleMenu()
 {
 	system("cls");
 	printf("\n");
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);                       
 	printf(ANSI_COLOR_CYAN"  |                      Sale Managment                     |              \n"ANSI_COLOR_RESET);
 	printf(ANSI_COLOR_CYAN"   ---------------------------------------------------------               \n"ANSI_COLOR_RESET);
 	printf("\n");
	printf("   1. Add Sales\n");
	printf("   2. View Sales\n");
	printf("   3. Search Product\n");
	printf("   4. Update Sales\n");
	printf("   5. Delete Sales\n");
	printf("   6. Return to Main Menu");
	printf("\n\n");
	int choice;
	printf("   Enter Your Choice: ");
	scanf("%d",&choice);
	switch(choice)
	{
		case 1: SaleAdd(); SaleMenu(); break;
		case 2: SaleView(); SaleMenu(); break;
		case 3: SaleSearch(); SaleMenu(); break;
		case 4: SaleUpdate(); SaleMenu(); break;
		case 5: SaleDelete(); SaleMenu(); break;
		case 6: system("cls"); MainMenu(); break;
		default: system("cls"); printf("\n\n   Choice is invalid...."); PressEnter(); SaleMenu(); break;
	}
 }

//Main Function
 int main ()
 {
    WelcomeScreen();
	MainMenu();
 	return 0;
 } 