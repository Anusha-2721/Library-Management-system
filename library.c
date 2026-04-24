#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char name[50];
    char author[50];
    int quantity;
};

void addBook();
void displayBooks();
void searchBook();
void issueBook();
void returnBook();
void deleteBook();

int main() {
    int choice;

    while (1) {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Delete Book\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: deleteBook(); break;
            case 7: 
                printf("Exiting Program...\n");
                exit(0);
            default:
                printf("Invalid Choice! Try Again.\n");
        }
    }
}

void addBook() {
    FILE *fp;
    struct Book b;

    fp = fopen("library.txt", "ab");
    if (fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("\nEnter Book ID: ");
    scanf("%d", &b.id);

    printf("Enter Book Name: ");
    scanf(" %[^\n]", b.name);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", b.author);

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Book Added Successfully!\n");
}

void displayBooks() {
    FILE *fp;
    struct Book b;

    fp = fopen("library.txt", "rb");
    if (fp == NULL) {
        printf("No Records Found!\n");
        return;
    }

    printf("\n===== BOOK RECORDS =====\n");

    while (fread(&b, sizeof(b), 1, fp)) {
        printf("\nBook ID: %d", b.id);
        printf("\nBook Name: %s", b.name);
        printf("\nAuthor: %s", b.author);
        printf("\nQuantity: %d\n", b.quantity);
    }

    fclose(fp);
}

void searchBook() {
    FILE *fp;
    struct Book b;
    int id, found = 0;

    fp = fopen("library.txt", "rb");
    if (fp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("\nEnter Book ID to Search: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            printf("\nBook Found!\n");
            printf("Book Name: %s\n", b.name);
            printf("Author: %s\n", b.author);
            printf("Quantity: %d\n", b.quantity);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book Not Found!\n");

    fclose(fp);
}

void issueBook() {
    FILE *fp, *temp;
    struct Book b;
    int id, found = 0;

    fp = fopen("library.txt", "rb");
    temp = fopen("temp.txt", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("\nEnter Book ID to Issue: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            if (b.quantity > 0) {
                b.quantity--;
                printf("Book Issued Successfully!\n");
            } else {
                printf("Book Out of Stock!\n");
            }
            found = 1;
        }
        fwrite(&b, sizeof(b), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (!found)
        printf("Book Not Found!\n");
}

void returnBook() {
    FILE *fp, *temp;
    struct Book b;
    int id, found = 0;

    fp = fopen("library.txt", "rb");
    temp = fopen("temp.txt", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("\nEnter Book ID to Return: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            b.quantity++;
            printf("Book Returned Successfully!\n");
            found = 1;
        }
        fwrite(&b, sizeof(b), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (!found)
        printf("Book Not Found!\n");
}

void deleteBook() {
    FILE *fp, *temp;
    struct Book b;
    int id, found = 0;

    fp = fopen("library.txt", "rb");
    temp = fopen("temp.txt", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File Error!\n");
        return;
    }

    printf("\nEnter Book ID to Delete: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            printf("Book Deleted Successfully!\n");
            found = 1;
            continue;
        }
        fwrite(&b, sizeof(b), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (!found)
        printf("Book Not Found!\n");
}