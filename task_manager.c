#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Task {
    int id;
    char title[50];
    char description[100];
    int status;   // 0 = Pending, 1 = Completed
};

void addTask() {
    FILE *fp = fopen("tasks.dat", "ab");
    struct Task t;

    printf("Enter Task ID: ");
    scanf("%d", &t.id);
    getchar();

    printf("Enter Task Title: ");
    gets(t.title);

    printf("Enter Description: ");
    gets(t.description);

    t.status = 0;

    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);

    printf("✅ Task Added Successfully\n");
}

void viewTask() {
    FILE *fp = fopen("tasks.dat", "rb");
    struct Task t;

    if (fp == NULL) {
        printf("No tasks available!\n");
        return;
    }

    printf("\n--- ALL TASKS ---\n");
    while (fread(&t, sizeof(t), 1, fp)) {
        printf("\nID: %d", t.id);
        printf("\nTitle: %s", t.title);
        printf("\nDescription: %s", t.description);
        printf("\nStatus: %s\n", t.status ? "Completed" : "Pending");
    }
    fclose(fp);
}

void searchTask() {
    FILE *fp = fopen("tasks.dat", "rb");
    struct Task t;
    int id, found = 0;

    printf("Enter Task ID to search: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp)) {
        if (t.id == id) {
            printf("\n--- TASK FOUND ---\n");
            printf("ID: %d\nTitle: %s\nDescription: %s\nStatus: %s\n",
                   t.id, t.title, t.description,
                   t.status ? "Completed" : "Pending");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("❌ Task not found!\n");

    fclose(fp);
}

void markCompleted() {
    FILE *fp = fopen("tasks.dat", "rb+");
    struct Task t;
    int id, found = 0;

    printf("Enter Task ID to mark completed: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp)) {
        if (t.id == id) {
            t.status = 1;
            fseek(fp, -sizeof(t), SEEK_CUR);
            fwrite(&t, sizeof(t), 1, fp);
            found = 1;
            printf("✅ Task marked as Completed\n");
            break;
        }
    }

    if (!found)
        printf("❌ Task not found!\n");

    fclose(fp);
}

void deleteTask() {
    FILE *fp = fopen("tasks.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Task t;
    int id, found = 0;

    printf("Enter Task ID to delete: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp)) {
        if (t.id != id)
            fwrite(&t, sizeof(t), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("tasks.dat");
    rename("temp.dat", "tasks.dat");

    if (found)
        printf("❌ Task Deleted Successfully\n");
    else
        printf("Task not found!\n");
}

int main() {
    int choice;

    do {
        printf("\n----- TASK MANAGER -----\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Search Task\n");
        printf("4. Mark Task Completed\n");
        printf("5. Delete Task\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTask(); break;
            case 3: searchTask(); break;
            case 4: markCompleted(); break;
            case 5: deleteTask(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    } while (choice != 6);

    return 0;
}