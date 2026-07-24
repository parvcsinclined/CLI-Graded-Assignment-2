#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define NAME_LEN 30

struct Employee {
    int id;
    char name[NAME_LEN];
    float salary;
};

int main() {
    int fd;
    struct Employee emp;

    fd = open("employees.dat", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Error creating file");
        exit(1);
    }

    emp.id = 1;
    strcpy(emp.name, "Alice");
    emp.salary = 50000.00;
    write(fd, &emp, sizeof(struct Employee));

    emp.id = 2;
    strcpy(emp.name, "Bob");
    emp.salary = 55000.00;
    write(fd, &emp, sizeof(struct Employee));

    emp.id = 3;
    strcpy(emp.name, "Charlie");
    emp.salary = 60000.00;
    write(fd, &emp, sizeof(struct Employee));

    close(fd);
    printf("3 employee records written successfully.\n");

    fd = open("employees.dat", O_RDWR);
    if (fd < 0) {
        perror("Error reopening file");
        exit(1);
    }

    int target_record = 1; // record index 1 = the 2nd record (Bob), since indexing starts at 0
    lseek(fd, target_record * sizeof(struct Employee), SEEK_SET);
    read(fd, &emp, sizeof(struct Employee));
    printf("Record %d before update -> ID: %d, Name: %s, Salary: %.2f\n",
            target_record, emp.id, emp.name, emp.salary);

    emp.salary = 65000.00;

    lseek(fd, target_record * sizeof(struct Employee), SEEK_SET);
    write(fd, &emp, sizeof(struct Employee));

    printf("Record %d updated -> ID: %d, Name: %s, New Salary: %.2f\n",
            target_record, emp.id, emp.name, emp.salary);

    close(fd);

    fd = open("employees.dat", O_RDONLY);
    if (fd < 0) {
        perror("Error opening file for verification");
        exit(1);
    }

    printf("\n--- Final Employee Records ---\n");
    for (int i = 0; i < 3; i++) {
        lseek(fd, i * sizeof(struct Employee), SEEK_SET);
        read(fd, &emp, sizeof(struct Employee));
        printf("Record %d -> ID: %d, Name: %s, Salary: %.2f\n",
                i, emp.id, emp.name, emp.salary);
    }

    close(fd);
    return 0;
}
