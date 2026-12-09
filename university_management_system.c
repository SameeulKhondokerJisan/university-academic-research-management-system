#include <stdio.h>
#include <limits.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>


/* ===================== INPUT HELPERS ===================== */
/* Every read takes one whole line, so a wrong entry cannot leave text behind for the next prompt.
   A line longer than the field is refused and asked for again, never cut short and saved.
   Windows line endings (\r\n) are accepted. At the end of input (Ctrl+D, or a closed pipe)
   the program exits instead of looping. */

static void read_line(char *buf, size_t size) {
    for (;;) {
        if (!fgets(buf, (int)size, stdin)) {
            printf("\n");
            exit(EXIT_SUCCESS);
        }
        size_t len = strcspn(buf, "\n");
        int too_long = 0;
        if (buf[len] == '\n') {
            buf[len] = '\0';
        } else {
            /* The buffer filled up: the line fits only if its end comes next. */
            int c = getchar();
            if (c == '\r') {
                c = getchar();
            }
            if (c != '\n' && c != EOF) {
                too_long = 1;
                while ((c = getchar()) != '\n' && c != EOF) {
                }
            }
        }
        len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
        if (!too_long) {
            return;
        }
        printf("Too long (at most %lu characters). Try again: ", (unsigned long)(size - 1));
    }
}

static void read_int(int *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        long v = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0 && v >= INT_MIN && v <= INT_MAX) {
            *out = (int)v;
            return;
        }
        printf("Please enter a whole number: ");
    }
}

static void read_float(float *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        float v = strtof(buf, &end);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0) {
            *out = v;
            return;
        }
        printf("Please enter a number: ");
    }
}

/* =========================================================
   UNIVERSITY ACADEMIC & RESEARCH MANAGEMENT SYSTEM
   ========================================================= */

/* ===================== STRUCTURES ===================== */

typedef struct {
    int id;
    char username[30];
    unsigned long password_hash;
} User;

typedef struct {
    int id;
    char name[50];
    char department[50];
    float cgpa;
} Student;

typedef struct {
    int id;
    char name[50];
    char department[50];
    float salary;
} Faculty;

typedef struct {
    int id;
    char course_name[50];
    int credit;
} Course;

typedef struct {
    int student_id;
    int course_id;
    float grade;
} Enrollment;

typedef struct {
    int id;
    char title[100];
    char researcher[50];
    char domain[50];
} Research;

/* ===================== UTILITIES ===================== */

unsigned long hashPassword(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

void logActivity(const char *msg) {
    FILE *fp = fopen("university_logs.txt", "a");
    if (!fp) return;
    time_t now = time(NULL);
    fprintf(fp, "%s - %s\n", ctime(&now), msg);
    fprintf(fp, "--------------------------------\n");
    fclose(fp);
}

/* ===================== AUTH ===================== */

void initializeAdmin(void) {
    FILE *fp = fopen("university_users.dat", "rb");
    if (fp) { fclose(fp); return; }

    fp = fopen("university_users.dat", "wb");

    if (!fp) {

        perror("Cannot create university_users.dat");

        exit(EXIT_FAILURE);

    }
    User admin = {1, "admin", hashPassword("admin123")};
    fwrite(&admin, sizeof(User), 1, fp);
    fclose(fp);
}

int login(void) {
    char username[30], password[30];
    unsigned long hash;
    User u;

    printf("Username: ");
    read_line(username, sizeof(username));
    printf("Password: ");
    read_line(password, sizeof(password));

    hash = hashPassword(password);

    FILE *fp = fopen("university_users.dat", "rb");
    if (!fp) return 0;

    while (fread(&u, sizeof(User), 1, fp)) {
        if (strcmp(u.username, username) == 0 && u.password_hash == hash) {
            fclose(fp);
            logActivity("Admin login successful.");
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid credentials.\n");
    return 0;
}

/* ===================== STUDENT ===================== */

void addStudent(void) {
    FILE *fp = fopen("students.dat", "ab");
    if (!fp) return;

    Student s;
    printf("Student ID: "); read_int(&s.id);
    printf("Name: "); read_line(s.name, sizeof(s.name));
    printf("Department: "); read_line(s.department, sizeof(s.department));
    printf("CGPA: "); read_float(&s.cgpa);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    logActivity("Student added.");
}

void viewStudents(void) {
    FILE *fp = fopen("students.dat", "rb");
    if (!fp) return;

    Student s;
    printf("\n--- Student Records ---\n");
    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("ID:%d | %s | Dept:%s | CGPA:%.2f\n",
               s.id, s.name, s.department, s.cgpa);
    }
    fclose(fp);
}

/* ===================== FACULTY ===================== */

void addFaculty(void) {
    FILE *fp = fopen("faculty.dat", "ab");
    if (!fp) return;

    Faculty f;
    printf("Faculty ID: "); read_int(&f.id);
    printf("Name: "); read_line(f.name, sizeof(f.name));
    printf("Department: "); read_line(f.department, sizeof(f.department));
    printf("Salary: "); read_float(&f.salary);

    fwrite(&f, sizeof(Faculty), 1, fp);
    fclose(fp);
    logActivity("Faculty added.");
}

void viewFaculty(void) {
    FILE *fp = fopen("faculty.dat", "rb");
    if (!fp) return;

    Faculty f;
    printf("\n--- Faculty Records ---\n");
    while (fread(&f, sizeof(Faculty), 1, fp)) {
        printf("ID:%d | %s | Dept:%s | Salary:%.2f\n",
               f.id, f.name, f.department, f.salary);
    }
    fclose(fp);
}

/* ===================== COURSE ===================== */

void addCourse(void) {
    FILE *fp = fopen("courses.dat", "ab");
    if (!fp) return;

    Course c;
    printf("Course ID: "); read_int(&c.id);
    printf("Course Name: "); read_line(c.course_name, sizeof(c.course_name));
    printf("Credit: "); read_int(&c.credit);

    fwrite(&c, sizeof(Course), 1, fp);
    fclose(fp);
    logActivity("Course added.");
}

void viewCourses(void) {
    FILE *fp = fopen("courses.dat", "rb");
    if (!fp) return;

    Course c;
    printf("\n--- Course Records ---\n");
    while (fread(&c, sizeof(Course), 1, fp)) {
        printf("ID:%d | %s | Credit:%d\n",
               c.id, c.course_name, c.credit);
    }
    fclose(fp);
}

/* ===================== ENROLLMENT ===================== */

void enrollStudent(void) {
    FILE *fp = fopen("enrollments.dat", "ab");
    if (!fp) return;

    Enrollment e;
    printf("Student ID: "); read_int(&e.student_id);
    printf("Course ID: "); read_int(&e.course_id);
    printf("Grade: "); read_float(&e.grade);

    fwrite(&e, sizeof(Enrollment), 1, fp);
    fclose(fp);
    logActivity("Student enrolled in course.");
}

/* ===================== RESEARCH ===================== */

void addResearch(void) {
    FILE *fp = fopen("research.dat", "ab");
    if (!fp) return;

    Research r;
    printf("Research ID: "); read_int(&r.id);
    printf("Title: "); read_line(r.title, sizeof(r.title));
    printf("Researcher: "); read_line(r.researcher, sizeof(r.researcher));
    printf("Domain: "); read_line(r.domain, sizeof(r.domain));

    fwrite(&r, sizeof(Research), 1, fp);
    fclose(fp);
    logActivity("Research record added.");
}

/* ===================== ANALYTICS ===================== */

void gradeAnalytics(void) {
    FILE *fp = fopen("enrollments.dat", "rb");
    if (!fp) return;

    Enrollment e;
    float arr[500];
    int n = 0;

    while (fread(&e, sizeof(Enrollment), 1, fp) && n < 500) {
        arr[n++] = e.grade;
    }
    fclose(fp);

    if (n == 0) {
        printf("No enrollment data.\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i];
    float mean = sum / n;

    float variance = 0;
    for (int i = 0; i < n; i++)
        variance += pow(arr[i] - mean, 2);
    variance /= n;

    float std = sqrt(variance);

    printf("\n--- Grade Analytics ---\n");
    printf("Total Grades: %d\n", n);
    printf("Average Grade: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std);

    logActivity("Grade analytics generated.");
}

/* ===================== MAIN ===================== */

int main(void) {
    initializeAdmin();

    printf("=== UNIVERSITY MANAGEMENT SYSTEM ===\n");

    if (!login()) return 0;

    int choice;

    while (1) {
        printf("\n1.Add Student\n");
        printf("2.View Students\n");
        printf("3.Add Faculty\n");
        printf("4.View Faculty\n");
        printf("5.Add Course\n");
        printf("6.View Courses\n");
        printf("7.Enroll Student\n");
        printf("8.Add Research\n");
        printf("9.Grade Analytics\n");
        printf("10.Exit\n");
        printf("Choice: ");
        read_int(&choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: addFaculty(); break;
            case 4: viewFaculty(); break;
            case 5: addCourse(); break;
            case 6: viewCourses(); break;
            case 7: enrollStudent(); break;
            case 8: addResearch(); break;
            case 9: gradeAnalytics(); break;
            case 10:
                logActivity("System exited.");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
