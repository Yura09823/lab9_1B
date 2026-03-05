#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;
enum Spec { KN, INF, ME, FI, TN };

struct Student {
    string prizv;
    unsigned kurs;
    Spec spec;
    unsigned mark_fiz;
    unsigned mark_mat;
    union {
        unsigned mark_prog;   
        unsigned mark_chis_met;  
        unsigned mark_ped;       
    };
};

void Create(Student* p, const int N);
void Print(Student* p, const int N);
int CountGoodStudents(Student* p, const int N);
double PercentLowAvg(Student* p, const int N);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів: ";
    cin >> N;

    Student* p = new Student[N];

    int menuItem;
    do {
        cout << endl << "Виберіть дію:" << endl;
        cout << " [1] - введення даних з клавіатури" << endl;
        cout << " [2] - вивід даних на екран" << endl;
        cout << " [3] - кількість студентів без трійок (на відмінно і добре)" << endl;
        cout << " [4] - процент студентів, у яких середній бал менший 4" << endl;
        cout << " [0] - вихід" << endl;
        cout << "Введіть значення: ";
        cin >> menuItem;

        switch (menuItem) {
        case 1:
            Create(p, N);
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            cout << "Кількість студентів, які вчаться без трійок: "
                << CountGoodStudents(p, N) << endl;
            break;
        case 4:
            cout << "Процент студентів із середнім балом < 4: "
                << setprecision(2) << fixed << PercentLowAvg(p, N) << "%" << endl;
            break;
        case 0:
            break;
        default:
            cout << "Помилкове значення!" << endl;
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}

void Create(Student* p, const int N) {
    int ispec;
    for (int i = 0; i < N; i++) {
        cout << endl << "Студент № " << i + 1 << ":" << endl;
        cin.get();
        cin.sync();

        cout << "  Прізвище: "; getline(cin, p[i].prizv);
        cout << "  Курс: "; cin >> p[i].kurs;
        cout << "  Спеціальність (0-КН, 1-ІНФ, 2-МЕ, 3-ФІ, 4-ТН): "; cin >> ispec;
        p[i].spec = (Spec)ispec;

        cout << "  Оцінка з фізики: "; cin >> p[i].mark_fiz;
        cout << "  Оцінка з математики: "; cin >> p[i].mark_mat;

        switch (p[i].spec) {
        case KN:
            cout << "  Оцінка з програмування: "; cin >> p[i].mark_prog;
            break;
        case INF:
            cout << "  Оцінка з чисельних методів: "; cin >> p[i].mark_chis_met;
            break;
        case ME:
        case FI:
        case TN:
            cout << "  Оцінка з педагогіки: "; cin >> p[i].mark_ped;
            break;
        }
    }
}

void Print(Student* p, const int N) {
    string specStr[] = { "КН", "ІНФ", "МЕ", "ФІ", "ТН" };
    cout << "=====================================================================================================" << endl;
    cout << "| № | Прізвище       | Курс | Спец. | Фізика | Матем. | Програм. | Чис.метод. | Педагогіка |" << endl;
    cout << "-----------------------------------------------------------------------------------------------------" << endl;
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << right << i + 1 << " ";
        cout << "| " << setw(14) << left << p[i].prizv;
        cout << "| " << setw(4) << right << p[i].kurs << " ";
        cout << "| " << setw(5) << left << specStr[p[i].spec] << " ";
        cout << "| " << setw(6) << right << p[i].mark_fiz << " ";
        cout << "| " << setw(6) << right << p[i].mark_mat << " ";

        switch (p[i].spec) {
        case KN:
            cout << "| " << setw(8) << right << p[i].mark_prog << " | " << setw(10) << " " << " | " << setw(10) << " " << " |" << endl;
            break;
        case INF:
            cout << "| " << setw(8) << " " << " | " << setw(10) << right << p[i].mark_chis_met << " | " << setw(10) << " " << " |" << endl;
            break;
        case ME:
        case FI:
        case TN:
            cout << "| " << setw(8) << " " << " | " << setw(10) << " " << " | " << setw(10) << right << p[i].mark_ped << " |" << endl;
            break;
        }
    }
    cout << "=====================================================================================================" << endl;
}

int CountGoodStudents(Student* p, const int N) {
    int count = 0;
    for (int i = 0; i < N; i++) {
        unsigned third_mark = 0;
        switch (p[i].spec) {
        case KN: third_mark = p[i].mark_prog; break;
        case INF: third_mark = p[i].mark_chis_met; break;
        case ME:
        case FI:
        case TN: third_mark = p[i].mark_ped; break;
        }

        if ((p[i].mark_fiz == 4 || p[i].mark_fiz == 5) &&
            (p[i].mark_mat == 4 || p[i].mark_mat == 5) &&
            (third_mark == 4 || third_mark == 5)) {
            count++;
        }
    }
    return count;
}

double PercentLowAvg(Student* p, const int N) {
    if (N == 0) return 0.0;
    int count = 0;
    for (int i = 0; i < N; i++) {
        unsigned third_mark = 0;
        switch (p[i].spec) {
        case KN: third_mark = p[i].mark_prog; break;
        case INF: third_mark = p[i].mark_chis_met; break;
        case ME:
        case FI:
        case TN: third_mark = p[i].mark_ped; break;
        }

        double avg = (p[i].mark_fiz + p[i].mark_mat + third_mark) / 3.0;
        if (avg < 4.0) {
            count++;
        }
    }
    return 100.0 * count / N;
}