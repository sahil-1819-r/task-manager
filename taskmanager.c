#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Task {
    int id;
    char title[50];
    char description[100];
    int status;   // 0 = Pending, 1 = Completed
};

/* Utility: remove newline from fgets */
void trimNewline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

/* Add Task */
void addTask() {
    FILE *fp = fopen("tasks.dat", "ab");
    struct Task t;

    if (fp == NULL) {
        printf("❌ Unable to open file!\n");
        return;
    }

    printf("Enter Task ID: ");
    scanf("%d", &t.id);
    getchar();

    printf("Enter Task Title: ");
    fgets(t.title, sizeof(t.title), stdin);
    trimNewline(t.title);

    printf("Enter Description: ");
    fgets(t.description, sizeof(t.description), stdin);
    trimNewline(t.description);

    t.status = 0;

    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);

    printf("✅ Task Added Successfully\n");
}

/* View Tasks */
void viewTask() {
    FILE *fp = fopen("tasks.dat", "rb");
    struct Task t;

    if (fp == NULL) {
        printf("No tasks available!\n");
        return;
    }

    printf("\n--- ALL TASKS ---\n");
    while (fread(&t, sizeof(t), 1, fp) == 1) {
        printf("\nID: %d", t.id);
        printf("\nTitle: %s", t.title);
        printf("\nDescription: %s", t.description);
        printf("\nStatus: %s\n", t.status ? "Completed" : "Pending");
    }

    fclose(fp);
}

/* Search Task */
void searchTask() {
    FILE *fp = fopen("tasks.dat", "rb");
    struct Task t;
    int id, found = 0;

    if (fp == NULL) {
        printf("No tasks available!\n");
        return;
    }

    printf("Enter Task ID to search: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp) == 1) {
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

/* Mark Task Completed */
void markCompleted() {
    FILE *fp = fopen("tasks.dat", "rb+");
    struct Task t;
    int id, found = 0;

    if (fp == NULL) {
        printf("No tasks available!\n");
        return;
    }

    printf("Enter Task ID to mark completed: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp) == 1) {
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

/* Update Task */
void updateTask() {
    FILE *fp = fopen("tasks.dat", "rb+");
    struct Task t;
    int id, found = 0;

    if (fp == NULL) {
        printf("No tasks available!\n");
        return;
    }

    printf("Enter Task ID to update: ");
    scanf("%d", &id);
    getchar();

    while (fread(&t, sizeof(t), 1, fp) == 1) {
        if (t.id == id) {
            printf("Enter New Title: ");
            fgets(t.title, sizeof(t.title), stdin);
            trimNewline(t.title);

            printf("Enter New Description: ");
            fgets(t.description, sizeof(t.description), stdin);
            trimNewline(t.description);

            fseek(fp, -sizeof(t), SEEK_CUR);
            fwrite(&t, sizeof(t), 1, fp);

            found = 1;
            printf("✅ Task Updated Successfully\n");
            break;
        }
    }

    if (!found)
        printf("❌ Task not found!\n");

    fclose(fp);
}

/* Delete Task */
void deleteTask() {
    FILE *fp = fopen("tasks.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Task t;
    int id, found = 0;

    if (fp == NULL || temp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Task ID to delete: ");
    scanf("%d", &id);

    while (fread(&t, sizeof(t), 1, fp) == 1) {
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
        printf("✅ Task Deleted Successfully\n");
    else
        printf("❌ Task not found!\n");
}

/* Main */
int main() {
    int choice;

    do {
        printf("\n----- TASK MANAGER -----\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Search Task\n");
        printf("4. Mark Task Completed\n");
        printf("5. Update Task\n");
        printf("6. Delete Task\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTask(); break;
            case 3: searchTask(); break;
            case 4: markCompleted(); break;
            case 5: updateTask(); break;
            case 6: deleteTask(); break;
            case 7: exit(0);
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);
    return 0;
}