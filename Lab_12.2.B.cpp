// Лабораторна робота № 12.2. Послідовний пошук у бінарному файлі
// Рівень В. Варіант 18
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

// спеціальність - перелік
enum Speciality
{
    COMPUTER_SCIENCE,           // Комп'ютерні науки
    INFORMATICS,                // Інформатика
    MATH_ECONOMICS,             // Математика та економіка
    PHYSICS_INFORMATICS,        // Фізика та інформатика
    LABOR_TRAINING              // Трудове навчання
};

// третя оцінка - об'єднання: у кожного студента заповнене лише одне поле
union ThirdMark
{
    int programming;            // програмування (Комп'ютерні науки)
    int numericalMethods;       // чисельні методи (Інформатика)
    int pedagogy;               // педагогіка (інші спеціальності)
};

// інформація про студента
struct Student
{
    char surname[32];           // прізвище
    int course;                 // курс
    Speciality speciality;      // спеціальність
    int physics;                // оцінка з фізики
    int math;                   // оцінка з математики
    ThirdMark third;            // третя оцінка (залежить від спеціальності)
};

// кількість оцінок "добре" з кожного предмета
struct GoodCounts
{
    int physics;
    int math;
    int programming;
    int numericalMethods;
    int pedagogy;
};

const char* SpecialityName(Speciality s)
{
    switch (s)
    {
    case COMPUTER_SCIENCE:      return "Computer Science";
    case INFORMATICS:           return "Informatics";
    case MATH_ECONOMICS:        return "Math and Economics";
    case PHYSICS_INFORMATICS:   return "Physics and Inform.";
    case LABOR_TRAINING:        return "Labor Training";
    }
    return "?";
}

// значення третьої оцінки студента (з потрібного поля об'єднання)
int ThirdMarkOf(const Student& s)
{
    switch (s.speciality)
    {
    case COMPUTER_SCIENCE:  return s.third.programming;
    case INFORMATICS:       return s.third.numericalMethods;
    default:                return s.third.pedagogy;
    }
}

// середній бал одного студента (з трьох оцінок)
double StudentAverage(const Student& s)
{
    return (s.physics + s.math + ThirdMarkOf(s)) / 3.0;
}

// введення цілого числа в межах [lo; hi] з повторним запитом при помилці
int InputInt(const char* prompt, int lo, int hi)
{
    int x;
    while (true)
    {
        cout << prompt;
        if (cin >> x && x >= lo && x <= hi)
            return x;
        cin.clear();                                        // скинули стан помилки
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очистили буфер
        cout << "wrong value, enter number from " << lo << " to " << hi << endl;
    }
}

// введення спеціальності з переліку
Speciality InputSpeciality()
{
    for (int k = COMPUTER_SCIENCE; k <= LABOR_TRAINING; k++)
        cout << "  " << k << " - " << SpecialityName((Speciality)k) << endl;
    return (Speciality)InputInt("speciality: ", COMPUTER_SCIENCE, LABOR_TRAINING);
}

// введення даних одного студента
Student InputStudent()
{
    Student s = {};
    cout << "surname: ";
    cin >> setw(sizeof(s.surname)) >> s.surname;
    s.course = InputInt("course (1-6): ", 1, 6);
    s.speciality = InputSpeciality();
    s.physics = InputInt("physics grade (1-5): ", 1, 5);
    s.math = InputInt("math grade (1-5): ", 1, 5);

    // третя оцінка залежить від спеціальності
    switch (s.speciality)
    {
    case COMPUTER_SCIENCE:
        s.third.programming = InputInt("programming grade (1-5): ", 1, 5);
        break;
    case INFORMATICS:
        s.third.numericalMethods = InputInt("numerical methods grade (1-5): ", 1, 5);
        break;
    default:
        s.third.pedagogy = InputInt("pedagogy grade (1-5): ", 1, 5);
    }
    return s;
}

// створення файлу структур зі студентами, введеними з клавіатури
void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary);          // відкрили файл для запису
    if (!fout)
    {
        cout << "Cannot open file " << fname << endl;
        return;
    }

    char ch;                                    // відповідь користувача - чи продовжувати введення
    do
    {
        Student s = InputStudent();             // ввели дані студента
        fout.write((char*)&s, sizeof(s));       // записали структуру у файл
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

// горизонтальна лінія таблиці
void PrintTableLine()
{
    const int widths[9] = { 3, 14, 6, 20, 7, 7, 11, 9, 8 };    // ширини клітинок
    cout << "+";
    for (int k = 0; k < 9; k++)
        cout << string(widths[k] + 2, '-') << "+";
    cout << endl;
}

// заголовок і шапка таблиці
void PrintTableHeader()
{
    cout << "Table of students" << endl;
    PrintTableLine();
    cout << "| " << right << setw(3) << "No"
        << " | " << left << setw(14) << "Surname"
        << " | " << right << setw(6) << "Course"
        << " | " << left << setw(20) << "Speciality"
        << " | " << right << setw(7) << "Physics"
        << " | " << setw(7) << "Math"
        << " | " << setw(11) << "Programming"
        << " | " << setw(9) << "Num.Meth."
        << " | " << setw(8) << "Pedagogy"
        << " |" << endl;
    PrintTableLine();
}

// клітинка з оцінкою: якщо оцінки немає (filled == false) - порожня клітинка
void PrintMarkCell(bool filled, int mark, int width)
{
    cout << " | " << right;
    if (filled)
        cout << setw(width) << mark;
    else
        cout << setw(width) << "";
}

// один рядок таблиці: number - порядковий номер студента
void PrintTableRow(const Student& s, int number)
{
    cout << "| " << right << setw(3) << number
        << " | " << left << setw(14) << s.surname
        << " | " << right << setw(6) << s.course
        << " | " << left << setw(20) << SpecialityName(s.speciality)
        << " | " << right << setw(7) << s.physics
        << " | " << setw(7) << s.math;

    // заповнена лише одна з трьох клітинок - залежно від спеціальності
    bool cs = (s.speciality == COMPUTER_SCIENCE);
    bool inf = (s.speciality == INFORMATICS);
    PrintMarkCell(cs, ThirdMarkOf(s), 11);
    PrintMarkCell(inf, ThirdMarkOf(s), 9);
    PrintMarkCell(!cs && !inf, ThirdMarkOf(s), 8);
    cout << " |" << endl;
}

// виведення файлу на екран у вигляді таблиці
void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary);           // відкрили файл для зчитування
    if (!fin)
    {
        cout << "Cannot open file " << fname << endl;
        return;
    }

    PrintTableHeader();
    Student s;                                  // прочитана структура
    int number = 0;                             // порядковий номер студента
    while (fin.read((char*)&s, sizeof(s)))      // поки можна прочитати структуру
        PrintTableRow(s, ++number);
    PrintTableLine();
    cout << endl;
}


// результат - у minAvg; повертає false, якщо файл не відкрито або порожній
bool FindMinAverageBIN(char* fname, double& minAvg)
{
    ifstream f(fname, ios::binary);             // відкрили файл для зчитування
    if (!f)
        return false;

    Student s;                                  // прочитана структура
    bool found = false;                         // чи прочитано вже хоч одного студента
    while (f.read((char*)&s, sizeof(s)))        // поки можна прочитати структуру
    {
        double avg = StudentAverage(s);         // середній бал цього студента
        if (!found || avg < minAvg)            
        {
            minAvg = avg;
            found = true;
        }
    }
    return found;
}

// підрахунок оцінок "добре" (4) з кожного предмета;
bool CountGoodBIN(char* fname, GoodCounts& counts)
{
    ifstream f(fname, ios::binary);             // відкрили файл для зчитування
    if (!f)
        return false;

    counts = GoodCounts();                      // обнулили всі лічильники
    Student s;                                  // прочитана структура
    while (f.read((char*)&s, sizeof(s)))        // поки можна прочитати структуру
    {
        if (s.physics == 4)
            counts.physics++;
        if (s.math == 4)
            counts.math++;

        if (ThirdMarkOf(s) == 4)                // третя оцінка - з предмета, залежного від спеціальності
        {
            switch (s.speciality)
            {
            case COMPUTER_SCIENCE:  counts.programming++;       break;
            case INFORMATICS:       counts.numericalMethods++;  break;
            default:                counts.pedagogy++;
            }
        }
    }
    return true;
}

int main()
{
    char fname[100];                            // ім'я файлу
    cout << "enter file name: "; cin >> fname;

    CreateBIN(fname);                           // ввели студентів з клавіатури
    PrintBIN(fname);                            // вивели вміст файлу у вигляді таблиці

    double minAvg;
    if (FindMinAverageBIN(fname, minAvg))
        cout << "lowest average mark: " << fixed << setprecision(2) << minAvg << endl;
    else
        cout << "no data to calculate average mark" << endl;

    GoodCounts counts;
    if (CountGoodBIN(fname, counts))
    {
        cout << "number of marks 'good' (4):" << endl;
        cout << "  physics:           " << counts.physics << endl;
        cout << "  math:              " << counts.math << endl;
        cout << "  programming:       " << counts.programming << endl;
        cout << "  numerical methods: " << counts.numericalMethods << endl;
        cout << "  pedagogy:          " << counts.pedagogy << endl;
    }

    return 0;
}
