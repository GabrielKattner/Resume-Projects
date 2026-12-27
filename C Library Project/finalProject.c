#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int year;
    int month;
    int day;
};


struct Book {
    //id, title, author, category, isAvailable, borrower, dueDate
    int id;
    char title[100];
    char author[100];
    char category[50];
    int isAvailable; // 1 = available, 0 = borrowed
    char borrower[100];
    struct Date dueDate; //Create another struct for Date which has year/month/day
    struct Book *next;
};

int getMaxID(struct Book *head){
    int max = 0;
    
    while(head != NULL){
        if(head->id > max){
            max = head->id;
        }
        head = head->next;
    }

    return max;
}

struct Book* loadBooksFromFile(const char *filename){
    FILE *fp = fopen(filename, "r");
    if (fp == NULL){
        return NULL;
    }

    struct Book *head = NULL;
    struct Book *tail = NULL;
    struct Book *newBook = NULL;
    char dateStr[20]; // Temporary string to hold the date in the file

    while(1){
        newBook = malloc(sizeof(struct Book));
        if (newBook == NULL){
            return head;
        }

        int check = fscanf(fp, "%d,%99[^,],%99[^,],%99[^,],%d,%99[^,],%19s", &newBook->id, newBook->title, newBook->author, newBook->category, &newBook->isAvailable, newBook->borrower, dateStr);

        if(check != 7){
            free(newBook);
            break;
        }

        // Parse the date string (format: year-month-day)
        sscanf(dateStr, "%d-%d-%d", &newBook->dueDate.year, &newBook->dueDate.month, &newBook->dueDate.day);

        newBook->next = NULL;

        if(head == NULL){
            head = newBook;
            tail = newBook;
        } else{
            tail -> next = newBook;
            tail = newBook;
        }

    }

    fclose(fp);
    return head;
};

struct Book* addBook(struct Book *head){
    
    int max = getMaxID(head);

    struct Book *newBook = malloc(sizeof(struct Book));
    if (newBook == NULL) return head;

    newBook->next = NULL;

    printf("Please Enter Book ID: ");
    scanf("%d", &newBook->id);

    if((newBook->id > 101 && newBook->id < max) || newBook->id < 101){
        printf("Invalid ID. Generating a Valid ID...\n");
        newBook->id = max + 1;
        printf("Your New Book ID is: %d!\n", newBook->id);
    }
    printf("\n Please Enter Book Title: ");
    getchar();
    fgets(newBook->title, sizeof(newBook->title), stdin);
    newBook->title[strcspn(newBook->title, "\n")] = '\0';

    printf("\n Please Enter Author Name: ");
    fgets(newBook->author, sizeof(newBook->author), stdin);
    newBook->author[strcspn(newBook->author, "\n")] = '\0';

    printf("\n Please Enter The Books Genre: ");
    fgets(newBook->category, sizeof(newBook->category), stdin);
    newBook->category[strcspn(newBook->category, "\n")] = '\0';

    //The code above takes in the user input for the new book's title, author, and category and removes the newline character from the end of the string that fgets adds

    printf("\n Please Enter 1 if the Book is Currently Avaliable or Not: ");
    scanf("%d", &newBook->isAvailable);

    strcpy(newBook -> borrower, "None");
    
    newBook->dueDate.year = 0;
    newBook->dueDate.month = 0;
    newBook->dueDate.day = 0;

    newBook->next = head;
    head = newBook;

    return head;

};

struct Book* deleteBook(struct Book *head, int id){
    
    struct Book *explodeBook = head;
    struct Book *prev = NULL;

    while(explodeBook != NULL){
        if(explodeBook->id == id){
            if(prev == NULL){
                head = explodeBook -> next;
            }else{
                prev -> next = explodeBook -> next;
            }
            //finds the book with the matching id and removes it from the linked list, then frees the memory allocated for that book
            free(explodeBook);
            printf("The Book Has Been Removed :)!\n");
            return head;
        }
        prev = explodeBook;
        explodeBook = explodeBook -> next;
    }

    printf("Couldn't Find a Book With That ID :c");
    return head;
};

struct Book* searchBookById(struct Book *head, int id){

    struct Book *current = head;

    while(current != NULL){
        if(current->id == id){
            printf("%s\n", current->title);
            return head;
        }

        current = current->next;
        
    }
    printf("Couldn't Find a Book With That ID :c");
    return head;
};

//The code above searches through the linked list for a book with the matching id and if it finds it then it prints the title of the book, if it doesn't find it then it prints an error message

struct Book* searchBookByName(struct Book *head){
    struct Book *current = head;

    char testName[100];
    
    printf("Please Enter the Name of the Book You Want to Search For: ");
    scanf("%s", testName);
    printf("\n");

    while(current != NULL){
        if(strcmp(current->title, testName) == 0){
            printf("%d\n", current->id);
            return head;
        }

        current = current->next;
        
    }
    printf("Couldn't Find a Book With That Title :c");
    return head;
};

//The code above searches through the linked list for a book with the matching title and if it finds it then it prints the id of the book, if it doesn't find it then it prints an error message

void saveBooksToFile(struct Book *head, const char *filename){
    FILE *fp = fopen(filename, "w");

    struct  Book *current = head;

    while(current != NULL){
        fprintf(fp, "%d,%s,%s,%s,%d,%s,%d-%d-%d\n", current->id, current->title, current->author, current->category, current->isAvailable, current->borrower, current->dueDate.year, current->dueDate.month, current->dueDate.day);

        current = current -> next;
    }
    
    fclose(fp);

};

//The code above saves the linked list of books to a file in the same format that it is read in, it iterates through the linked list and prints each book's information to the file

void displayBooks(struct Book *head){

    struct  Book *current = head;

    while(current != NULL){
        printf("%d, ", current->id);
        printf("%s, ", current->title);
        printf("%s, ", current->author);
        printf("%s, ", current->category);
        printf("%d, ", current->isAvailable);
        printf("%s, ", current->borrower);
        printf("%d-%d-%d\n", current->dueDate.year, current->dueDate.month, current->dueDate.day);

        current = current -> next;
    }

    //The code above iterates through the linked list and prints out the information of each book in a readable format

}



void borrowBook(struct Book *head){
    
    int idRequest;
    int year;
    int month;
    int day;
    int dueDay;
    int dueMonth;
    int dueYear;

    struct Book *current = head;

    printf("Please Enter the ID of the Book You'd Like to Borrow: ");
    scanf("%d", &idRequest);
    printf("\n");
    printf("Please Enter the Current Year: ");
    scanf("%d", &year);
    printf("Please Enter the Current Month(): ");
    scanf("%d", &month);
    printf("Please Enter the Current Day: ");
    scanf("%d", &day);

    dueYear = year;
    dueMonth = month + 1;
    dueDay = day;

    if(month == 1 && day == 31){
        dueDay = 3;
        dueMonth = 3;
    }if(month == 2 && day == 28){
        dueDay = 31;
        dueMonth = 3;
    }if((month == 3 || month == 5 || month == 8 || month == 10) && day == 31){
        dueDay = 1;
        dueMonth = month + 2;
    }if((month == 4 || month == 6 || month == 9 || month == 11) && day == 30){
        dueDay = 30;
        dueMonth = month + 1;
    }if(month == 7 && day == 31){
        dueDay = 31;
        dueMonth = month + 1;
    }if(month == 12){
        dueDay = 31;
        dueMonth = 1;
        dueYear = year + 1;
    }
    if(dueMonth > 12){
        dueMonth -= 12;
        dueYear++;
    }

    //The code above calculates the due date of the book being borrowed which will be an exact month from the date of checking out the book
    
    while(current != NULL){
        if(idRequest == current->id){
            if(current->isAvailable == 1){
                current->isAvailable = 0;
                current->dueDate.year = dueYear;
                current->dueDate.month = dueMonth;
                current->dueDate.day = dueDay;
                printf("Now Please Enter Your Name: ");
                scanf("%s", current->borrower);
                printf("\n");
                printf("Your Due Date is Going to be: %d-%d-%d",dueYear,dueMonth,dueDay);
            }else{
                printf("Sorry it Seems That Book is Already Being Borrowed but Should be Returned on or Before: %d-%d-%d", current->dueDate.year, current->dueDate.month, current->dueDate.day);
            }
        }

        current = current -> next;
    } //The code above iterates through the linked list to find the book with the matching id, if it finds it then it checks if the book is available, if it is then it changes the availability to 0, takes in the borrower's name, and sets the due date of the book, if it isn't then it prints a message saying that the book is already being borrowed and when it is due back
}

void returnBook(struct Book *head){
    
    int idCheck;
    int found = 0;

    struct Book *current = head;
    
    printf("Please Enter the ID of the Book Being Returned: ");
    scanf("%d", &idCheck);
    printf("\n");

    while(current != NULL){
        if(current->id == idCheck){
            current->isAvailable = 1;
            strcpy(current->borrower, "None");
            current->dueDate.year = 0;
            current->dueDate.month = 0;
            current->dueDate.day = 0;
            printf("Thank You For Returning Your Book! :)");
            found = 1;
            break;
        }

        current = current -> next;

    }

    if(!found){
        printf("We Either Can't Find a Book With That ID in Our System or You Entered the Wrong ID, Please Try Again.");
    }
}

//The code above iterates through the linked list to find the book with the matching id, if it finds it then it changes the availability to 1 and resets the due date of the book, if it doesn't find it then it prints an error message

int countBooksByCategory(struct Book *head){

    struct Book *current = head;

    char testBorrower[50];
    int count = 0;
    
    printf("Please Enter the Category You Would Like to Count: ");
    scanf("%s", testBorrower);
    printf("\n");

    while(current != NULL){
        if(strcmp(current->category, testBorrower) == 0){
            count++;
        }
        current = current -> next;
    }
    
    printf("The Count of Books of That Genre is: %d", count);
    
    return count;

}

//The code above iterates through the linked list and counts how many books are in the category that the user inputted, then it prints that count to the user


void displayOverdueBooks(struct Book *head){
    struct Book *current = head;

    int year;
    int month;
    int day;

    printf("Please Enter the Current Year: ");
    scanf("%d", &year);
    printf("Please Enter the Current Month(): ");
    scanf("%d", &month);
    printf("Please Enter the Current Day: ");
    scanf("%d", &day);

    while(current != NULL){
        if(year > current->dueDate.year || (year == current->dueDate.year && month > current->dueDate.month) || (year == current->dueDate.year && month == current->dueDate.month && day > current->dueDate.day)){
            printf("%s\n", current->title);
        }
        //above calculates if the current date is past the due date of the book, if it is then it prints the title of the book as an overdue book
        current = current -> next;

    }

}

void menu(){
    printf("=====Library Management System=====\n");
    printf("1. Display all books\n");
    printf("-----------------------------------\n");
    printf("2. Add a New Book\n");
    printf("-----------------------------------\n");
    printf("3. Delete a Book\n");
    printf("-----------------------------------\n");
    printf("4. Search For a Book by ID\n");
    printf("-----------------------------------\n");
    printf("5. Search For a Book by Title\n");
    printf("-----------------------------------\n");
    printf("6. Borrow a Book\n");
    printf("-----------------------------------\n");
    printf("7. Return a Book\n");
    printf("-----------------------------------\n");
    printf("8. Count Books by Category\n");
    printf("-----------------------------------\n");
    printf("9. Display Overdue Books\n");
    printf("-----------------------------------\n");
    printf("10. Save and Exit\n");
    printf("-----------------------------------\n");
    printf("Enter Your Choice: ");

}

//The code above prints the menu for the user to interact with

int main(){

    struct Book *head = loadBooksFromFile("C:\\Users\\eziop\\OneDrive\\Desktop\\Library Project\\book.txt");

    int userChoice = 11;

    while(userChoice != 10)
    {   
        if(userChoice == 11){
            menu();
            scanf("%d", &userChoice);
            printf("\n");
        }
        
        if(userChoice == 1){
            displayBooks(head);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 2){
            head = addBook(head);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 3){
            int id = 0;
            printf("Please Enter the ID of the Book You Want Removed: ");
            scanf("%d", &id);
            head = deleteBook(head, id);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 4){
            int id = 0;
            printf("Please Enter the ID of the Book You Want to Search For: ");
            scanf("%d", &id);
            searchBookById(head, id);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 5){
            searchBookByName(head);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 6){
            borrowBook(head);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 7){
            returnBook(head);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 8){
            countBooksByCategory(head);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }else if(userChoice == 9){
            displayOverdueBooks(head);
            printf("Press 11 to Return to the Main Menu.");
            scanf("%d", &userChoice);
            printf("\n");
        }

    }

    saveBooksToFile(head, "C:\\Users\\eziop\\OneDrive\\Desktop\\Library Project\\book.txt");

    return 0;

} //The Main function loads the books from the file into a linked list, then it displays the menu and takes in the user's choice, then it calls the appropriate function based on the user's choice, and finally it saves the linked list back to the file before exiting the program