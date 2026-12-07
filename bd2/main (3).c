#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50
#define MAX_COURSES 8
#define DATA_FILE "data/students.txt"

typedef struct {
    int id;
    char name[30];
    int n_courses;              /* hicheeliin too */
    int score[MAX_COURSES];
    int credit[MAX_COURSES];
    double gpa;
} Student;

void read_line(char line[]);
int read_int(char msg[], int lo, int hi);
void read_name(char name[]);
int grade_point(int score);
char grade_letter(int score);
int total_credits(int credit[], int n);
int weighted_sum(int score[], int credit[], int n);
double calc_gpa(Student s);
int find_student(Student a[], int n, int id);
void add_student(Student a[], int *n);
void sort_students(Student a[], int n, int by_name);
void print_list(Student a[], int n);
void print_transcript(Student s);
void print_rank(double gpa);
int load_data(Student a[]);
void save_data(Student a[], int n);

int main(void) {
    Student db[MAX_STUDENTS] = {0};
    int n, choice, k;
    n = load_data(db);
    printf("OYUTNY DUNGIIN SISTEM (%d oyutan achaalagdlaa)\n", n);
    do {
        printf("\n1.Nemeh 2.Jagsaalt 3.ID-aar haih 4.GPA-gaar erembeleh 5.Neriin useg erembeleh 0.Garah\n");
        choice = read_int("Songolt", 0, 5);
        switch (choice) {
        case 1: add_student(db, &n); save_data(db, n); break;
        case 2: print_list(db, n); break;
        case 3:
            k = find_student(db, n, read_int("ID", 1, 999999));
            if (k < 0) printf("Oldsongui.\n");
            else print_transcript(db[k]);
            break;
        case 4: sort_students(db, n, 0); print_list(db, n); save_data(db, n); break;
        case 5: sort_students(db, n, 1); print_list(db, n); save_data(db, n); break;
        }
    } while (choice != 0);
    save_data(db, n);
    return 0;
}

/* Neg mur unshina. Oroltiin tugsgul (Ctrl+D) bol programm duusna. */
void read_line(char line[]) {
    if (fgets(line, 100, stdin) == NULL) exit(0);
}

/* lo..hi hoorondoh butn too avna. Buruu bol dahin asuuna (do-while). */
int read_int(char msg[], int lo, int hi) {
    char line[100];
    int x = 0, ok;
    do {
        printf("%s (%d-%d): ", msg, lo, hi);
        read_line(line);
        ok = (sscanf(line, "%d", &x) == 1 && x >= lo && x <= hi);
        if (!ok) printf("Aldaa: %d-%d hoorond butn too oruulna uu.\n", lo, hi);
    } while (!ok);
    return x;
}

/* Zaigui, 1 ug, 29 useg hurtel ner avna. */
void read_name(char name[]) {
    char line[100], word[100];
    int ok;
    do {
        printf("Ner (zaigui, 1 ug, 29 useg hurtel): ");
        read_line(line);
        ok = (sscanf(line, "%99s", word) == 1 && strlen(word) < 30);
        if (!ok) printf("Aldaa: ner hooson esvel heteruu urt.\n");
    } while (!ok);
    strcpy(name, word);
}

int grade_point(int score) {
    if (score >= 90) return 4;
    if (score >= 80) return 3;
    if (score >= 70) return 2;
    if (score >= 60) return 1;
    return 0;
}

char grade_letter(int score) {
    if (score >= 90) return 'A';
    if (score >= 80) return 'B';
    if (score >= 70) return 'C';
    if (score >= 60) return 'D';
    return 'F';
}

/* Rekurs: umnuh n hicheeliin kreditiin niilber. Base: n == 0 */
int total_credits(int credit[], int n) {
    if (n == 0) return 0;
    return credit[n - 1] + total_credits(credit, n - 1);
}

/* Rekurs: umnuh n hicheeliin (grade point * kredit)-iin niilber */
int weighted_sum(int score[], int credit[], int n) {
    if (n == 0) return 0;
    return grade_point(score[n - 1]) * credit[n - 1] + weighted_sum(score, credit, n - 1);
}

double calc_gpa(Student s) {
    int credits = total_credits(s.credit, s.n_courses);
    if (credits == 0) return 0;                   /* 0-d huvaahaas sergiilne */
    return (double)weighted_sum(s.score, s.credit, s.n_courses) / credits;
}

/* Linear search: index butsaana, oldoogui bol -1 */
int find_student(Student a[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (a[i].id == id) return i;
    return -1;
}

/* n-g zaagchaar (int *n) damjuulna: funkts n-g oorchilno, a[] massiv oorchlogdono */
void add_student(Student a[], int *n) {
    Student s;
    if (*n >= MAX_STUDENTS) {
        printf("Aldaa: jagsaalt duursen.\n");
        return;
    }
    s.id = read_int("Oyutnii ID", 1, 999999);
    if (find_student(a, *n, s.id) >= 0) {
        printf("Aldaa: ene ID burtgeltei baina.\n");
        return;
    }
    read_name(s.name);
    s.n_courses = read_int("Hicheeliin too", 1, MAX_COURSES);
    for (int i = 0; i < s.n_courses; i++) {
        printf("%d-r hicheel:\n", i + 1);
        s.score[i] = read_int("  Onoo", 0, 100);
        s.credit[i] = read_int("  Kredit", 1, 6);
    }
    s.gpa = calc_gpa(s);
    a[*n] = s;
    *n = *n + 1;
    printf("Burtgegdlee. GPA = %.2f\n", s.gpa);
}

/* Bubble sort. by_name == 1: neriin usgeer (strcmp), 0: GPA-gaar buurah */
void sort_students(Student a[], int n, int by_name) {
    for (int p = 0; p < n - 1; p++)
        for (int i = 0; i < n - 1 - p; i++) {
            int swap_needed;
            if (by_name) swap_needed = strcmp(a[i].name, a[i + 1].name) > 0;
            else swap_needed = a[i].gpa < a[i + 1].gpa;
            if (swap_needed) {
                Student t = a[i];
                a[i] = a[i + 1];
                a[i + 1] = t;
            }
        }
}

void print_list(Student a[], int n) {
    if (n == 0) {
        printf("Jagsaalt hooson baina.\n");
        return;
    }
    printf("\n%-8s | %-15s | %8s | %6s\n", "ID", "Ner", "Hicheel", "GPA");
    printf("---------------------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-8d | %-15s | %8d | %6.2f\n", a[i].id, a[i].name, a[i].n_courses, a[i].gpa);
}

void print_transcript(Student s) {
    printf("\nDUNGIIN HUUDAS: %s (ID %d)\n", s.name, s.id);
    printf("%-3s | %6s | %-4s | %6s | %5s\n", "No", "Onoo", "Useg", "Kredit", "Point");
    for (int i = 0; i < s.n_courses; i++)
        printf("%-3d | %6d | %-4c | %6d | %5d\n", i + 1, s.score[i], grade_letter(s.score[i]),
               s.credit[i], grade_point(s.score[i]));
    printf("Niit kredit: %d\n", total_credits(s.credit, s.n_courses));
    printf("GPA: %.2f (", s.gpa);
    print_rank(s.gpa);
    printf(")\n");
}

void print_rank(double gpa) {
    if (gpa >= 3.5) printf("Mash sain");
    else if (gpa >= 3.0) printf("Sain");
    else if (gpa >= 2.0) printf("Dund");
    else printf("Sajruulah shaardlagatai");
}

/* Fail: 1-r mur oyutnii too, daraa ni oyutan bur: id ner n_courses, onoo kredit ... */
int load_data(Student a[]) {
    FILE *f = fopen(DATA_FILE, "r");
    int n = 0;
    if (f == NULL) return 0;                      /* anh udaa ajillahad fail baihgui */
    if (fscanf(f, "%d", &n) != 1 || n < 0 || n > MAX_STUDENTS) n = 0;
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%d %29s %d", &a[i].id, a[i].name, &a[i].n_courses) != 3
            || a[i].n_courses < 1 || a[i].n_courses > MAX_COURSES) {
            n = i;                                /* evdersen fail: uldsenig hayna */
            break;
        }
        for (int j = 0; j < a[i].n_courses; j++)
            fscanf(f, "%d %d", &a[i].score[j], &a[i].credit[j]);
        a[i].gpa = calc_gpa(a[i]);
    }
    fclose(f);
    return n;
}

void save_data(Student a[], int n) {
    FILE *f = fopen(DATA_FILE, "w");
    if (f == NULL) {
        printf("Anhaar: %s ruu hadgalj chadsangui (data/ havtas baigaa yu?)\n", DATA_FILE);
        return;
    }
    fprintf(f, "%d\n", n);                        /* ehnii mur: oyutnii too */
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d %s %d", a[i].id, a[i].name, a[i].n_courses);
        for (int j = 0; j < a[i].n_courses; j++)
            fprintf(f, " %d %d", a[i].score[j], a[i].credit[j]);
        fprintf(f, "\n");
    }
    fclose(f);
}
