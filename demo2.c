#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX 100


typedef struct{
	char accountId[20];
	char fullName[50];
	char phone[15];
	double balance;
	int status;
		
}Account;

Account accounts[MAX] = {
    {"ACC001", "Nguyen Van A", "0901234567", 1500000.0, 1},
    {"ACC002", "Tran Thi B", "0912345678", 2500000.0, 1},
    {"ACC003", "Le Van C", "0987654321", 500000.0, 0},
    {"ACC004", "Pham Thi D", "0931122334", 10000000.0, 1},
    {"ACC005", "Hoang Van E", "0977788999", 750000.0, 1},	
    {"ACC006", "Vo Thi F", "0834567890", 3200000.0, 0},
    {"ACC007", "Do Van G", "0856677889", 900000.0, 1},
    {"ACC008", "Bui Thi H", "0825566778", 12500000.0, 1},
    {"ACC009", "Phan Van I", "0966688899", 2000000.0, 0},
    {"ACC010", "Dang Thi K", "0945566778", 4500000.0, 1}
};
int accCount = 10;


//xoa ky tu \n cua fgets
void trimNewline(char *s){
	s[strcspn(s,"\n")]='\0';
}

int findAccountIndex(char id[]){
	for (int i=0;i<accCount;i++){
		if(strcmp(accounts[i].accountId, id)==0)
		return i;
	}
	return -1;
	
}
                                                                    
void addAccount() {
	int isDuplicate;
    if (accCount >= MAX) {
        printf("Danh sach tai khoan da day!\n");
        return;
    }

    Account acc;

    do{
    	printf("Nhap Account ID: ");
    	fgets(acc.accountId, sizeof(acc.accountId), stdin);
    	trimNewline(acc.accountId);

    	if (strlen(acc.accountId) == 0) {
        	printf("Account ID khong duoc de trong!\n");
        	continue;
        
        }
        isDuplicate = 0;
        for(int i=0;i<accCount;i++){
        	if(strcmp(accounts[i].accountId,acc.accountId)==0){
        		isDuplicate = 1;
        		break;
			}
		}
         if (isDuplicate == 1) {
        	printf("ID da ton tai !!!\n");
        	continue;
		}
    }while (isDuplicate ==1|| strlen(acc.accountId) == 0);
    
    do{
    	printf("Nhap Full Name: ");
	    fgets(acc.fullName, sizeof(acc.fullName), stdin);
	    trimNewline(acc.fullName);
	    if(strlen(acc.fullName)==0) {
			printf("Full Name khong duoc de trong!!\n ");
		}
	}while (strlen(acc.fullName)==0);
	
	do{
		printf("Nhap Phone: ");
	    fgets(acc.phone, sizeof(acc.phone), stdin);
	    trimNewline(acc.phone);
	    if(strlen(acc.phone)==0){
			printf("Phone khong duoc de trong!!\n");
			continue;
		}
		
		// Kiem tra do dài 10 so
    if (strlen(acc.phone) != 10) {
        printf("Phone phai co dung 10 ky tu so!\n");
        continue;
    }
    
    // Kiem tra tat ca deu là so
    int isDigit = 1;
    for (int i = 0; i < 10; i++) {
        if (!isdigit(acc.phone[i])) {
            isDigit = 0;
            break;
        }
    }

    if (!isDigit) {
        printf("Phone chi duoc chua cac ky tu so (0-9)!\n");
        continue;
    }
	}while (strlen(acc.phone)!=10);
    
    
    acc.balance = 0;   
    acc.status = 1;    

    accounts[accCount++] = acc;

    printf("Them tai khoan thanh cong!\n");
}
void updateAccount() {
    char id[20];
    int index;
    do {
    	printf("Nhap Account ID muon cap nhat: ");
	    fgets(id, sizeof(id), stdin);
	    trimNewline(id);
		if (strlen(id) == 0) {
            printf("Account ID khong duoc rong!\n");
            continue;
        }
        
	    index = findAccountIndex(id);
	    if (index == -1) {
	        printf("Khong tim thay tai khoan!\n");
	        continue;
	    }
	}while(strlen(id) == 0||index == -1);
	
    
	char tempName[50];
    printf("Nhap Full Name moi: ");
    fgets(tempName, sizeof(tempName), stdin);
    trimNewline(tempName);
    if(strcmp(tempName,"") == 0) {
    	printf("Ho va ten khong thay doi\n");
	} else {
		strcpy(accounts[index].fullName,tempName);
	}
	
	int isDuplicate;
	do{
    	printf("Nhap Phone: ");
    	fgets(accounts[index].phone, sizeof(accounts[index].phone), stdin);
    	trimNewline(accounts[index].phone);

    	if (strlen(accounts[index].phone) == 0) {
        	printf("Phone khong duoc de trong!\n");
        	continue;
        
        }
        isDuplicate = 0;
        for(int i=0;i<accCount;i++){
        	if (i == index) continue;
        	if(strcmp(accounts[i].phone,accounts[index].phone)==0){
        		isDuplicate = 1;
        		break;
			}
		}
         if (isDuplicate == 1) {
        	printf("phone da ton tai !!!\n");
        	continue;
		}
    }while (isDuplicate ==1|| strlen(accounts[index].phone) == 0);
    
    printf("Cap nhat thanh cong!\n");
}


void lockAccount() {
    char id[20];
    int index;

    do {
        printf("Nhap id tai khoan can khoa : ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0'; // xoa newline

        index = findAccountIndex(id); // KHÔNG khai báo l?i

        if (index==-1) {
            printf("Loi: Khong tim thay tai khoan!!\n");
        }

    } while (index == -1);  // yêu c?u nh?p l?i cho d?n khi tìm th?y ID

    // --- Hien thi thong tin tai khoan ---
    printf("\n--- Thong tin tai khoan ---\n");
    printf("ID: %s\n", accounts[index].accountId);
    printf("Ten: %s\n", accounts[index].fullName);
    printf("SDT: %s\n", accounts[index].phone);
    printf("So du: %.2lf\n", accounts[index].balance);
    printf("Trang thai: %s\n", accounts[index].status == 1 ? "Active" : "Locked");

    // Xac nhan khoa
    char confirm;
    printf("\nBan co chac muon khoa tai khoan nay? (Y/N): ");
    scanf(" %c", &confirm);
    getchar();

    if (confirm == 'N' || confirm == 'n') {
        printf("Da huy thao tac khoa tai khoan.\n");
        return;
    }

    if (confirm == 'Y' || confirm == 'y') {
        accounts[index].status = 0;   // khoa tai khoan
        printf("Khoa tai khoan thanh cong!\n");
    } else {
        printf("Lua chon khong hop le. Huy thao tac.\n");
    }
}


void searchAccount() {
    int choice;
    printf("\n===== TIM KIEM TAI KHOAN =====\n");
    printf("1. Tim theo ID (chinh xac)\n");
    printf("2. Tim theo ten (gan dung)\n");
    printf("Chon: ");
    scanf("%d", &choice);
    getchar(); // clear '\n'
	
	if (choice == 1) {
        char id[20];
        int found;
	
    do{
    	
        printf("Nhap Account ID: ");
        fgets(id, sizeof(id), stdin);
        trimNewline(id);
        
        found = 0;

        for (int i = 0; i < accCount;i++ ) {
	        if (containsIgnoreCase(accounts[i].accountId, id)) {
	           found = 1;
	            printf("ID: %s\n", accounts[i].accountId);
		        printf("Full Name: %s\n", accounts[i].fullName);
		        printf("Phone: %s\n", accounts[i].phone);
		        printf("Balance: %.2lf\n", accounts[i].balance);
		        printf("Status: %d\n", accounts[i].status);
	        }
		}
		
		if(!found){
			printf("Khong tim thay ID,vui long nhap lai\n");
		}
	}while (!found);
            
        
	}else if(choice==2){
		char name[50];
		do {
			
	        printf("Nhap ten can tim: ");
	        fgets(name, sizeof(name), stdin);
	        trimNewline(name);
			if (strcmp(name,"") == 0)	{
				printf("Vui long nhap ten !!\n");
				continue;
			}	
		} while (strcmp(name,"") == 0);
        

        printf("\n=== Ket qua tim kiem theo ten ===\n");
        int found = 0;

        for (int i = 0; i < accCount; i++) {
            if (containsIgnoreCase(accounts[i].fullName, name)) {
                found = 1;
                printf("-----------------------------\n");
                printf("ID: %s\n", accounts[i].accountId);
                printf("Full Name: %s\n", accounts[i].fullName);
                printf("Phone: %s\n", accounts[i].phone);
                printf("Balance: %.2lf\n", accounts[i].balance);
                printf("Status: %d\n", accounts[i].status);
            }
	}


        if (!found) {
            printf("Khong tim thay tai khoan phu hop!\n");
        }

    } 
	else {
        printf("Lua chon khong hop le!\n");
    }
}

void listAccountsByPage() {
    int page_number, page_size=10;

    printf("Nhap so trang muon xem: ");
    scanf("%d", &page_number);

    

    // Xóa buffer tránh loi trôi lenh
    getchar();

    // ===== VALIDATION =====
    if (page_number <= 0 || page_size <= 0) {
        printf("Loi du lieu nhap khong hop le!\n");
        return;
    }

    // Tính tong so trang
    int total_pages = (accCount + page_size - 1) / page_size;

    // Kiem tra trang có ton tai không
    if (page_number > total_pages) {
        printf("Khong tim thay du lieu (Trang vuot qua tong so trang)!\n");
        return;
    }

    // ===== HIEN THI DU LIEU THEO TRANG =====
    int start = (page_number - 1) * page_size;
    int end = start + page_size;

    if (end > accCount)
        end = accCount;

    printf("\n===== DANH SACH TAI KHOAN - TRANG %d/%d =====\n", page_number, total_pages);
    printf("%-10s | %-20s | %-12s | %-10s | %-6s\n",
           "ID", "Full Name", "Phone", "Balance", "Status");
    printf("--------------------------------------------------------------------------\n");

    for (int i = start; i < end; i++) {
        printf("%-10s | %-20s | %-12s | %-10.2lf | %s\n",
               accounts[i].accountId,
               accounts[i].fullName,
               accounts[i].phone,
               accounts[i].balance,
               accounts[i].status == 1 ? "Active" : "Locked");
    }

    printf("--------------------------------------------------------------------------\n");
}



// hàm hoán doi 2 Account
void swapAccount(Account *a, Account *b) {
    Account tmp = *a;
    *a = *b;
    *b = tmp;
}

void sortAccounts() {
    if (accCount == 0) {
        printf("Khong co du lieu can sap xep!\n");
        return;
    }

    int choice;
    printf("\n--- SAP XEP DANH SACH TAI KHOAN ---\n");
    printf("Chon tieu chi sap xep:\n");
    printf("1. Theo so du (giam dan)\n");
    printf("2. Theo ten (A-Z)\n");
    printf("Nhap lua chon (1 hoac 2): ");
    if (scanf("%d", &choice) != 1) {
        // neu scanf fail
        printf("Loi du lieu nhap. Huy thao tac.\n");
        // xoa buffer
        int c; while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    // xoa '\n' con trong buffer
    getchar();

    if (choice != 1 && choice != 2) {
        printf("Lua chon khong hop le!\n");
        return;
    }

    // Selection sort (O(n^2))
    for (int i = 0; i < accCount - 1; i++) {
        int best = i;
        for (int j = i + 1; j < accCount; j++) {
            if (choice == 1) {
                // Theo so du giam dan (chi tieu: balance)
                if (accounts[j].balance > accounts[best].balance) {
                    best = j;
                }
            } else {
                // Theo ten A-Z (chi tieu: fullName)
                // So sanh lexicographic, neu muon khong phan biet hoa-thuong, chuyen ve lowercase truoc
                if (strcmp(accounts[j].fullName, accounts[best].fullName) < 0) {
                    best = j;
                }
            }
        }
        if (best != i) {
            swapAccount(&accounts[i], &accounts[best]);
        }
    }

    printf("\nDa sap xep xong!\n");
    // In danh sach sau khi sap xep (in tat ca)
    printf("\n===== DANH SACH TAI KHOAN SAU KHI SAP XEP =====\n");
    printf("%-10s | %-20s | %-12s | %-12s | %-8s\n",
           "ID", "Full Name", "Phone", "Balance", "Status");
    printf("----------------------------------------------------------------------------\n");
    for (int i = 0; i < accCount; i++) {
        printf("%-10s | %-20s | %-12s | %12.2lf | %s\n",
               accounts[i].accountId,
               accounts[i].fullName,
               accounts[i].phone,
               accounts[i].balance,
               accounts[i].status == 1 ? "Active" : "Locked");
    }
    printf("----------------------------------------------------------------------------\n");
}

void menu(){
	printf("\n----MINI BANKING SYSTEM----\n");
	printf("1.Them tai khoan moi\n");
	printf("2.Cap nhat thong tin\n");
	printf("3.Quan ly trang thai \n");
	printf("4.Tra cuu\n");
	printf("5.Danh sach\n");
	printf("6.Sap xep danh sach\n");
	printf("7.Giao dich chuyen khoan\n");
	printf("8.Lich su giao dich\n");
	printf("9.Thoat\n");
	printf("Moi ban nhap lua chon:");
	
}


int main(){
	int choice;
	do{
		menu();
		scanf("%d",&choice);
		getchar();
		
		switch (choice){
			case 1:
				addAccount();
				break;
			case 2:
				updateAccount();
				break;
			case 3:
				lockAccount();
				break;
			case 4:
				searchAccount();
				break;
			case 5:
				listAccountsByPage();
				break;
			case 6:
				
				
				
			case 7:
			case 8:
			case 9:
				printf("Thoat chuong trinh...\n");
				break;
			default:
				printf("Lua chon khong hop le!\n");
			
		}
		
	}while (choice!=9);
	
	
	
	return 0;
} 
