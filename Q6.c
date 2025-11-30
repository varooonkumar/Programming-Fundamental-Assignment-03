#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "members.dat"

typedef struct {
    int id;
    char name[100];
    char batch[30];
    char membership[10];
    char regDate[11];
    char dob[11];
    char interest[10];
} Student;

Student *db = NULL;
int count = 0, capacity = 0;

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void ensureCapacity() {
    if (capacity == 0) {
        capacity = 10;
        db = (Student*) malloc(capacity * sizeof(Student));
    } else if (count >= capacity) {
        capacity *= 2;
        db = (Student*) realloc(db, capacity * sizeof(Student));
    }
}
int findIndex(int id) {
    for (int i=0;i<count;i++)
        if (db[i].id==id) return i;
    return -1;
}
void loadDatabase() {
    FILE *fp = fopen(FILE_NAME,"rb");
    if (!fp) return;
    Student temp;
    while (fread(&temp, sizeof(Student),1,fp)) {
        ensureCapacity();
        db[count++] = temp;
    }
    fclose(fp);
}
void saveDatabase() {
    FILE *fp = fopen(FILE_NAME,"wb");
    if (!fp) {
        printf("Error writing file.\n");
        return;
    }
    fwrite(db, sizeof(Student), count, fp);
    fclose(fp);
}
void addStudent() {
    Student s;

    printf("Enter ID: ");
    scanf("%d", &s.id);
    clearBuffer();   

    if (findIndex(s.id) != -1) {
        printf("ID already exists.\n");
        return;
    }

    printf("Enter Name: ");
    fgets(s.name, 100, stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    fgets(s.batch,30,stdin);
    s.batch[strcspn(s.batch,"\n")] = 0;

    printf("Membership (IEEE/ACM): ");
    fgets(s.membership, 10, stdin);
    s.membership[strcspn(s.membership, "\n")] = 0;

    printf("Reg Date (YYYY-MM-DD): ");
    fgets(s.regDate, 11, stdin);
    s.regDate[strcspn(s.regDate, "\n")] = 0;
    clearBuffer();    

    printf("DOB (YYYY-MM-DD): ");
    fgets(s.dob,11,stdin);
    s.dob[strcspn(s.dob,"\n")] = 0;
    clearBuffer();

    printf("Interest (IEEE/ACM/Both): ");
    fgets(s.interest,10,stdin);
    s.interest[strcspn(s.interest,"\n")] = 0;

    ensureCapacity();
    db[count++] = s;

    saveDatabase();
    printf("Student added.\n");
}

void updateStudent() {
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);
    clearBuffer();

    int idx = findIndex(id);
    if (idx == -1) {
        printf("Not found.\n");
        return;
    }

    printf("New Batch: ");
    fgets(db[idx].batch, 30, stdin);
    db[idx].batch[strcspn(db[idx].batch, "\n")] = 0;

    printf("New Membership: ");
    fgets(db[idx].membership, 10, stdin);
    db[idx].membership[strcspn(db[idx].membership, "\n")] = 0;

    saveDatabase();
    printf("Record updated.\n");
}

void deleteStudent() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    clearBuffer();

    int idx = findIndex(id);
    if (idx == -1) {
        printf("Not found.\n");
        return;
    }

    db[idx] = db[count - 1];  
    count--;

    saveDatabase();
    printf("Deleted.\n");
}

void viewAll() {
    if (count == 0) {
        printf("No records.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nID: %d\nName: %s\nBatch: %s\nMembership: %s\nReg: %s\nDOB: %s\nInterest: %s\n",
               db[i].id, db[i].name, db[i].batch, db[i].membership,
               db[i].regDate, db[i].dob, db[i].interest);
    }
}

void batchReport() {
    char batch[30];
    int found = 0;

    printf("Enter batch: ");
    fgets(batch, 30, stdin);
    batch[strcspn(batch, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].batch, batch) == 0) {
            printf("ID: %d | Name: %s | Interest: %s\n",
                   db[i].id, db[i].name, db[i].interest);
            found = 1;
        }
    }

    if (!found) {
        printf("No students found in batch: %s\n", batch);
    }
}


int main() {
    loadDatabase();

    int ch;
    while (1) {
        printf("\n1. Add\n2. Update\n3. Delete\n4. View All\n5. Batch Report\n6. Exit\n");
        printf("Choice: ");
        scanf("%d", &ch);
        clearBuffer();

        switch (ch) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: viewAll(); break;
            case 5: batchReport(); break;
            case 6: saveDatabase(); printf("Goodbye!\n"); return 0;
            default: printf("Invalid.\n");
        }
    }
}

